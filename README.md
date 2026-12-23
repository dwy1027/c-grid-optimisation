# c-grid-optimisation

C program that updates a square grid, builds a histogram, computes a prefix sum, and remaps cell values with binary search.

## English summary

`P1o.c` generates a `D x D` grid of pseudo-random values, repeatedly replaces each interior cell from its four orthogonal neighbours, then remaps every cell by histogram rank. Command-line arguments set the grid size and the number of iterations. Chinese comments in the source describe local changes: traversal order, a compare network instead of a small sort, and buffer swapping.

## What it does

1. `GenerateBOARD` fills the grid with values in `[0, MAX)`.
2. For each of `N` outer rounds:
   - `UpdateBOARD` writes interior cells of the output buffer. For each cell it takes the left, right, up, and down neighbours, sums the two middle values, and reduces the sum modulo `MAX`.
   - `CopyBoundary` copies the original boundary into the output buffer.
   - The two buffers are swapped.
   - After `Iter` updates, `FillHistogram`, `PrefixSum`, and `UpdateReversed` remap cell values by rank.
3. `PrintCHECK` prints three rows of the first 20 columns, so `D` must be at least 20.

## Tech

- Language: C
- Build: GCC or another C compiler

## Build and run

```
gcc -O2 -Wall P1o.c -o grid
./grid 32 1 1
```

Arguments: `./grid [D] [N] [Iter]`

- `D`: grid dimension (default 4002; must be at least 20 for the check print)
- `N`: outer iterations (default 10)
- `Iter`: inner grid updates per outer iteration (default 50)

## Status

Coursework snapshot. The program compiles and runs with GCC. This repository does not include measured timings, so no performance numbers are claimed. There is no automated test suite.

This is academic coursework. Redistribution of course-provided material may require permission from the course staff.
