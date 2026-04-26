#ifndef __TILING_H__
#define __TILING_H__

#include <stdbool.h>

typedef struct {
  int row, col;
} Coords;

typedef struct {
  int floor_len;   // power of two
  Coords four_loc; // (valid) coordinates of the 1x1 tile
  char **floor_config;
} TilingSolution;

// provided functions
char **allocate_2d_array(int n);
bool save_tiling_solution(char *filename, TilingSolution *ts);

// functions you have to write
void generate_tiling_sol(TilingSolution *ts);
void free_grid(char **array, int len);

#endif
