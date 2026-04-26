#include "calc_coords.h"
#include <stdio.h>
#include <stdlib.h>

int add_coords(Node_t * tail, int num_nodes) {
  if (!tail) return 0;
  Node_t * cur = tail;

  Node_t ** stack = malloc(num_nodes * sizeof(*stack));
  if (!stack) return 0;

  int idx = 0;

  //tail goes in stack automatically
  cur->coordx = 0;
  cur->coordy = 0;
  stack[idx] = cur;
  idx++;
  //advance cur (backwards)
  cur = cur->prev;

  while (cur) {
    //=== right node behavior
    if (cur->side == 2) {
      //=== right split node
      //need to calc and fill coord fields, then add to stack
      //=== right num node
      //calc and fill coord fields, don't push to stack
      if (stack[idx - 1]->cut == 'H') { //coords are same
        cur->coordx = stack[idx - 1]->coordx;
        cur->coordy = stack[idx - 1]->coordy;
      } else {
        cur->coordx = stack[idx - 1]->coordx + stack[idx - 1]->width - cur->width;
        cur->coordy = stack[idx - 1]->coordy;
      }
      if (!cur->is_num) {
        stack[idx] = cur;
        idx++;
      }
      cur = cur->prev; 
    } else {
      //=== left node 
      //calc and fill coord fields
      //pop then push if its a letter
      if (stack[idx - 1]->cut == 'H') { //coords are same
        cur->coordx = stack[idx - 1]->coordx;
        cur->coordy = stack[idx - 1]->coordy + stack[idx - 1]->height - cur->height;
      } else {
        cur->coordx = stack[idx - 1]->coordx;
        cur->coordy = stack[idx - 1]->coordy;
      }
      idx--; //pop
      if (!cur->is_num) {
        stack[idx] = cur;
        idx++;
      }
      cur = cur->prev;
    }
  }
  free(stack);
  return 1;
}

int coords_print(char * filename, Node_t * head) {
  if (!head) return 0;
  FILE * fp = fopen(filename, "w");
  if (!fp) return 0;

  Node_t * cur = head;

  while (cur) {
    if (cur->is_num) {
      fprintf(fp, "%d((%d,%d)(%d,%d))\n", cur->id, cur->width, cur->height, cur->coordx, cur->coordy);
    }
    cur = cur->next;
  }

  fclose(fp);
  return 1;
}