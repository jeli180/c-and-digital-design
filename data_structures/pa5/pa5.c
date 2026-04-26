#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#include "setup.h"
#include "output.h"
#include "dfs.h"

static void destroy_vertices (Bar ** v, int num_bar);

int main(int argc, char * argv[]) {
  if (argc != 4) return EXIT_FAILURE;

  int row = 0;
  int col = 0;
  int num_bar = 0;

  Bar ** v = make_vertices(argv[1], &row, &col, &num_bar);

  if (!v) return EXIT_FAILURE;

  add_adjacency_list(v, row, col, num_bar);

  //run djikstras for every start position, store mincost in array
  int * mincosts = malloc(sizeof(int) * row);
  if (!mincosts) {
    destroy_vertices(v, num_bar);
    return EXIT_FAILURE;
  }
  for (int i = 0; i < row; i++) {
    v = init_djikstra(v, num_bar, i);
    v = djikstra(v, num_bar);
    mincosts[i] = get_cost(v, num_bar);
  }

  //get min path
  int min_row = 0;
  for (int i = 0; i < row; i++) {
    if (mincosts[i] < mincosts[min_row]) min_row = i;
  }

  //min_row is now the row (0 -> row - 1) that has shortest path

  //run djikstras for that row
  v = init_djikstra(v, num_bar, min_row);
  v = djikstra(v, num_bar);

  output1(argv[2], v, num_bar);

  //print output2 from mincosts
  FILE * fp = fopen(argv[3], "w");
  if (!fp) {
    free(mincosts);
    destroy_vertices(v, num_bar);
    return EXIT_FAILURE;
  }
  for (int i = 0; i < row; i++) {
    fprintf(fp, "%d\n", mincosts[i]);
  }

  fclose(fp);

  destroy_vertices(v, num_bar);

  free(mincosts);
  return EXIT_SUCCESS;
}

//iterate through v, destroy each element's adjacency list then the element
//itself
static void destroy_vertices (Bar ** v, int num_bar) {
  for (int i = 0; i < num_bar; i++) {
    free(v[i]->adj_list);
    free(v[i]);
  }
  free(v);
}