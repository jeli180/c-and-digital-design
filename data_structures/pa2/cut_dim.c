#include <stdio.h>
#include <stdlib.h>
#include "cut_dim.h"

static int push(int width, int height, dim ** stack, int idx);

static int expand_dim(dim *** stack, int new_size);

static void destroy_stack(dim ** stack, int idx);

Node_t * add_dim(Node_t * list) {
  if (!list) return NULL;

  Node_t * cur = list;

  //allocate left and right stacks
  int left_size = 10;
  int right_size = 10;

  dim ** left_stack = malloc(left_size * sizeof(*left_stack));
  if (!left_stack) return NULL;

  dim ** right_stack = malloc(right_size * sizeof(*right_stack));
  if (!right_stack) {
    free(left_stack);
    return NULL;
  }

  //variables
  int left_idx = 0;
  int right_idx = 0;
  int w1;
  int w2;
  int h1;
  int h2;
  int wf;
  int hf;

  while (cur) {
    if (cur->is_num) {
      if (cur->side == 1) { //left node
        //check if left stack full, if so realloc
        if (left_idx == left_size) {
          if (!expand_dim(&left_stack, left_size * 2)) {
            //free everything and return NULL
            destroy_stack(left_stack, left_idx);
            destroy_stack(right_stack, right_idx);
            return NULL;
          }
          left_size = left_size * 2;
        }
        if (!push(cur->width, cur->height, left_stack, left_idx)) {
          destroy_stack(left_stack, left_idx);
          destroy_stack(right_stack, right_idx);
          return NULL;
        }
        left_idx++;
      } else { //right node
        //check if right stack full, if so realloc
        if (right_idx == right_size) {
          if (!expand_dim(&right_stack, right_size * 2)) {
            //free everything and return NULL
            destroy_stack(left_stack, left_idx);
            destroy_stack(right_stack, right_idx);
            return NULL;
          }
          right_size = right_size * 2;
        }
        if (!push(cur->width, cur->height, right_stack, right_idx)) {
          destroy_stack(left_stack, left_idx);
          destroy_stack(right_stack, right_idx);
          return NULL;
        }
        right_idx++;
      }
    } else {
      //should never be taken, guard against underindex
      if (left_idx == 0 || right_idx == 0) {
        destroy_stack(left_stack, left_idx);
        destroy_stack(right_stack, right_idx);
        return NULL;
      }
      //get widths and heights from top stack elements
      w1 = left_stack[left_idx - 1]->width;
      h1 = left_stack[left_idx - 1]->height;
      w2 = right_stack[right_idx - 1]->width;
      h2 = right_stack[right_idx - 1]->height;
      //pop both stacks
      free(left_stack[left_idx - 1]);
      left_idx--;
      free(right_stack[right_idx - 1]);
      right_idx--;
      //push calculated width, height onto correct stack and update cur
      if (cur->cut == 'V') {
        wf = w1 + w2;
        hf = h1 > h2 ? h1 : h2;
      } else {
        hf = h1 + h2;
        wf = w1 > w2 ? w1 : w2;
      }

      if (cur->side == 1) {
        if (!push(wf, hf, left_stack, left_idx)) {
          destroy_stack(left_stack, left_idx);
          destroy_stack(right_stack, right_idx);
          return NULL;
        }
        left_idx++;
      } else {
        if (!push(wf, hf, right_stack, right_idx)) {
          destroy_stack(left_stack, left_idx);
          destroy_stack(right_stack, right_idx);
          return NULL;
        }
        right_idx++;
      }

      cur->width = wf;
      cur->height = hf;
    }
    cur = cur->next;
  }

  //should be no elements in either stack (idx = 0)
  destroy_stack(left_stack, left_idx);
  destroy_stack(right_stack, right_idx);
  return list;
}

int dim_to_file(char *filename, Node_t * list) {
  FILE * fp = fopen(filename, "w");
  if (!fp) return 0;

  if (!list) {
    fclose(fp);
    return 1;
  }

  Node_t * cur = list;

  while (cur) {
    if (cur->is_num) {
      fprintf(fp, "%d(%d,%d)\n", cur->id, cur->width, cur->height);
    } else {
      fprintf(fp, "%c(%d,%d)\n", cur->cut, cur->width, cur->height);
    }
    cur = cur->next;
  }

  fclose(fp);
  return 1;
}

//helpers

//push to either right or left
static int push(int width, int height, dim ** stack, int idx) {
  if (!stack) return 0;
  stack[idx] = malloc(sizeof(**stack));
  if (!stack[idx]) return 0;
  stack[idx]->width = width;
  stack[idx]->height = height;
  return 1;
}

//realloc stack, should work with right and left
static int expand_dim(dim *** stack, int new_size) {
  dim ** temp = realloc(*stack, new_size * sizeof(*temp));
  if (!temp) return 0;
  *stack = temp;
  return 1;
}

//free all pointers in stack as well as the stack allocation itself
static void destroy_stack(dim ** stack, int idx) {
  for (int i = 0; i < idx; i++) {
    free(stack[i]);
  }
  free(stack);
  return;
}