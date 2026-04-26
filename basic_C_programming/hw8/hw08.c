#include "tiling.h"
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool inline is_power_of_2(int n) {
  return (n > 0 && (n & (n - 1)) == 0);
}

int main(int argc, char **argv) {
  if (argc != 5) {
    return EXIT_FAILURE;
  }

  int length = atoi(argv[1]), row = atoi(argv[2]), col = atoi(argv[3]);
  char *filename = argv[4];

  assert(is_power_of_2(length) && (row > 0) && (col > 0) && (row < length) &&
         (col < length));

  TilingSolution ts = {
      .floor_len = length, .four_loc.row = row, .four_loc.col = col};

  generate_tiling_sol(&ts);

  if (ts.floor_config == NULL) {
    return EXIT_FAILURE;
  }

  if (save_tiling_solution(filename, &ts) != true) {
    free_grid(ts.floor_config, ts.floor_len);
    return EXIT_FAILURE;
  }

  free_grid(ts.floor_config, ts.floor_len);
  return EXIT_SUCCESS;
}
