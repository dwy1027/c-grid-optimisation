#include <stdio.h>
#include <stdlib.h>

// Variable used to generate pseudo-random numbers
unsigned int seed;

// Function to generate pseudo-random numbers
unsigned int myRandom() {
  seed = (214013*seed+2531011);
  return (seed>>13);
}

void GenerateBOARD ( unsigned BOARD[], int DIM, unsigned  MAX_VAL )
{
  // Set default value as zero
  for (int idx=0; idx<DIM*DIM; idx++)
    BOARD[idx] = 0;

  // Generate random values in random positions
  for (int idx=0; idx<DIM*DIM; idx++)
    BOARD[idx] = myRandom() % MAX_VAL;
}


void CopyBOARD ( unsigned IN[], unsigned OUT[], int D )
{
  for (int y=1; y<D-1; y++)
    for (int x=1; x<D-1; x++)
      OUT[x+D*y] = IN[x+D*y];
}


void __attribute__ ((noinline)) 
  UpdateBOARD ( unsigned IN[], unsigned OUT[], int D, unsigned MAX_VAL )
{
  unsigned V[4];

  //将遍历顺序从 x 外 y 内，改为 y 外 x 内
  for (int y=1; y<D-1; y++) 
    for (int x=1; x<D-1; x++)
    {
      // copy values of neighbour elements to vector V
      V[0]= IN[x+1+D*y];
      V[1]= IN[x-1+D*y];
      V[2]= IN[x+D*(y-1)];
      V[3]= IN[x+D*(y+1)];

      //用比较网替代三段小排序循环
      unsigned a = V[0], b = V[1], c = V[2], d = V[3];
      unsigned max1 = (a > b) ? a : b;
      unsigned min1 = (a > b) ? b : a;
      unsigned max2 = (c > d) ? c : d;
      unsigned min2 = (c > d) ? d : c;
      unsigned mid_low  = (min1 > min2) ? min1 : min2;  // 原 V[1]
      unsigned mid_high = (max1 > max2) ? max2 : max1;  // 原 V[2]

      OUT[x+D*y] = (mid_low + mid_high);
      OUT[x+D*y] = OUT[x+D*y] % MAX_VAL;
    }
}


void PrintBOARD ( unsigned BOARD[], int D )
{
  for (int x=0; x<D; x++) {
    for (int y=0; y<D; y++)
      printf("%4d ",BOARD[x+D*y]);
    printf("\n");
  }
}


void PrintCHECK ( unsigned BOARD[], int D )
{
  // Line x=1:
  for (int y=0; y<20; y++)
    printf("%4d ",BOARD[1+D*y]);
  printf("\n");

  // Line x=2:
  for (int y=0; y<20; y++)
    printf("%4d ",BOARD[2+D*y]);
  printf("\n");

  // Line x=D-2:
  for (int y=0; y<20; y++)
    printf("%4d ",BOARD[D-2+D*y]);
  printf("\n");  
}


void CopyBoundary ( unsigned IN[], unsigned OUT[], int D )
{
  // Up and Down Horizontal Boundaries
  for (int x=0; x<D; x++)
  { // y=0 and y=D-1
    OUT[x] = IN[x];
    OUT[x+D*(D-1)] = IN[x+D*(D-1)];
  }

  // Left and Rigth Vertical Boundaries
  for (int y=1; y<D-1; y++)
  { // x=0 and x=D-1
    OUT[y*D] = IN[y*D];
    OUT[y*D+D-1] = IN[y*D+D-1];
  }
}


void __attribute__ ((noinline)) 
  FillHistogram ( unsigned BOARD[], unsigned Freq[], unsigned LocalId[], int D, int ValMax )
{
  // clear histogram
  for (int i=0; i<ValMax; i++)
    Freq[i] = 0;

  for (int x=0; x<D; x++)
    for (int y=0; y<D; y++)
    {
      unsigned V    = BOARD[x+D*y];
      unsigned Id   = Freq[V];
      Freq[V]       = Id+1;
      LocalId[x+y*D]= Id;
    }
}

void PrefixSum ( unsigned Freq[], int ValMax )
{
  unsigned V = Freq[0], Sum = 0;
  Freq[0] = Sum;
  for (int i=1; i<ValMax; i++)
  {
    Sum = Sum + V;
    V   = Freq[i]; 
    Freq[i] = Sum;
  }
}


void PrintPrefix ( unsigned Freq[], int ValMax )
{
  for (int i=0; i<ValMax; i++)
    printf("%4d:%5d ", i, Freq[i]);
  printf("\n");
}


unsigned BinSearch( unsigned Vector[], int N, unsigned target )
{
  unsigned M, L= 0, R= N;
  M = (R - L)/2;
  do {
     M = M + L; 
     unsigned value = Vector[M];
     if (value < target)  L=M;  else  R=M;
     M = (R - L)/2;      
  } while (M);    
  return R;
}


void __attribute__ ((noinline)) 
  UpdateReversed ( unsigned BOARD[], unsigned Freq[], unsigned LocalId[], int D, int ValMax )
{
  for (int xy=0; xy<D*D; xy++)
  {
    unsigned V   = BOARD[xy];
    unsigned pos = Freq[V]+LocalId[xy];
    BOARD[xy]    = BinSearch( Freq, ValMax, D*D-pos)-1;
  }
}


int main (int argc, char **argv)
{
  int N=10, D=4002, Iter=50, MAX= 9999;
  seed = 12345;

  // obtain parameters at run time
  if (argc>1) { D   = atoi(argv[1]); }
  if (argc>2) { N   = atoi(argv[2]); }
  if (argc>3) { Iter= atoi(argv[3]); }

  printf("DIM= %d, N= %d, Iter= %d\n", D, N, Iter);

  unsigned *BOARD, *TMP;
  unsigned *Freq, *LocID;

  BOARD= (unsigned *) malloc( D*D* sizeof(unsigned) );
  TMP  = (unsigned *) malloc( D*D* sizeof(unsigned) );
  Freq = (unsigned *) malloc( MAX* sizeof(unsigned) );
  LocID= (unsigned *) malloc( D*D* sizeof(unsigned) );

  if (BOARD == NULL || TMP == NULL || Freq == NULL || LocID == NULL) {
    fprintf(stderr, "malloc failed\n");
    free(BOARD);
    free(TMP);
    free(Freq);
    free(LocID);
    return 1;
  }

  GenerateBOARD ( BOARD, D, MAX );

  for (int i=0; i<N; i++)
  {
    for (int r=0; r<Iter; r++)
    {
      UpdateBOARD  ( BOARD, TMP, D, MAX );

      //不再拷贝内区；仅复制边界到 TMP，并交换
      CopyBoundary ( BOARD, TMP, D );      // 复制边界
      unsigned *t = BOARD; BOARD = TMP; TMP = t;  // 交换缓冲区，避免大块内区拷贝
    }

    FillHistogram  ( BOARD, Freq, LocID, D, MAX );
    PrefixSum      ( Freq, MAX );
    UpdateReversed ( BOARD, Freq, LocID, D, MAX );
  }

  PrintCHECK ( BOARD, D );

  free(BOARD);
  free(TMP);
  free(Freq);
  free(LocID);

  return 0;
}
