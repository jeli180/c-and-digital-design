#include <stdio.h>
#include <stdlib.h>
#include "output.h"
#include <limits.h>

void output1(char * file1, Bar ** v, int num_bar) {
  if (!file1|| !v) return;

  FILE * fp = fopen(file1, "w");

  if (!fp) {
    return;
  }

  Bar * temp = NULL;
  int min_cost = INT_MAX;

  //find min cost end
  //then store path as array of vertices
  //read the array backwards for printing
  for (int i = 0; i < num_bar; i++) {
    if (v[i]->type == end && v[i]->cost < min_cost) {
      temp = v[i];
      min_cost = v[i]->cost;
    }
  }

  //now temp is the correct end 
  //trace pred and store in array
  int pos_count = 0;
  Bar ** path = malloc(sizeof(*path) * num_bar);
  if (!path) {
    fclose(fp);
    return;
  }
  while (1) {
    if (temp == NULL) break;
    path[pos_count] = temp;
    pos_count++;
    temp = temp->pred;
  }

  //path is now from indices pos_count - 1 to 0
  pos_count--;
  while (pos_count >= 0) {
    fprintf(fp, "(%d,%d)(%d,%d)\n", path[pos_count]->p1.r, path[pos_count]->p1.c, path[pos_count]->p2.r, path[pos_count]->p2.c);
    pos_count--;
  }

  free(path);
  return;
}
