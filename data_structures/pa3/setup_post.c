#include "setup_post.h"
#include <stdio.h>
#include <stdlib.h>

//modified pa2 to create postorder ll with cut dim, side, width, height

static int push(int width, int height, dim ** stack, int idx);

static int expand_dim(dim *** stack, int new_size);

static void destroy_stack(dim ** stack, int idx);

static void destroy_list(Node_t * head);

//returns post order linked list that can be used to generate dimensions
Node_t * file_to_post(char * filename, int * num_leaf, int * num_node) {
  *num_leaf = 0;
  *num_node = 0;

  FILE * fp = fopen(filename, "r");
  if (!fp) return NULL;

  int stack_size = 10;
  int stack_idx = 0;
  Node_t ** stack = malloc(stack_size * sizeof(*stack));
  if (!stack) {
    fclose(fp);
    return NULL;
  }

  char line[64];
  Node_t * cur;
  Node_t ** realloc_temp;
  Node_t * head;

  //handle head
  //create first link, guaranteed to be leaf
  if (fgets(line, sizeof(line), fp)) {
    //create head, push stack, incr stack_idx
    head = malloc(sizeof(*head));
    if (!head) {
      fclose(fp);
      free(stack);
      return NULL;
    }

    sscanf(line, "%d(%d,%d)", &head->id, &head->width, &head->height);
    head->is_leaf = 1;
    
    stack[stack_idx] = head;
    stack_idx++;

    cur = head;

    (*num_leaf)++;
    (*num_node)++;
  } else { //line wasn't read correctly
    fclose(fp);
    free(stack);
    return NULL;
  }

  //loop through rest of the lines in file
  while (fgets(line, sizeof(line), fp)) {
    //allocate next node
    cur->right = malloc(sizeof(*cur));
    cur = cur->right;
    if (!cur) {
      fclose(fp);
      destroy_list(head);
      free(stack);
      return NULL;
    }

    if (line[0] == 'H' || line[0] == 'V') { //line is a cut
      //add to list
      //assign side val to top 2 stack nodes
      //pop 2 and push itself
      //decrement stack_idx
      cur->is_leaf = 0;
      cur->cut = line[0];
      stack[stack_idx - 1]->side = 2;
      stack[stack_idx - 2]->side = 1;
      
      stack_idx -= 2;
      stack[stack_idx] = cur;
      stack_idx++;

      (*num_node)++;
    } else {
      //add to list
      //push itself
      //increment stack_idx
      //expand if stack_idx == stack_size to stack_size * 2
      cur->is_leaf = 1;
      sscanf(line, "%d(%d,%d)", &cur->id, &cur->width, &cur->height);

      stack[stack_idx] = cur;
      stack_idx++;
      if (stack_idx == stack_size) {
        stack_size *= 2;
        realloc_temp = realloc(stack, stack_size * sizeof(*stack));
        if (!realloc_temp) {
          destroy_list(head);
          free(stack);
          fclose(fp);
          return NULL;
        } 
        stack = realloc_temp;
      }

      (*num_node)++;
      (*num_leaf)++;
    }
  }

  cur->side = 1;
  cur->right = NULL;
  free(stack);
  fclose(fp);
  return head;
}

//adds dim to postorder linked list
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
    if (cur->is_leaf) {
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
    cur = cur->right;
  }

  //should be no elements in either stack (idx = 0)
  destroy_stack(left_stack, left_idx);
  destroy_stack(right_stack, right_idx);
  return list;
}

//destroy list helper for file to post
static void destroy_list(Node_t * head) {
  if (!head) return;

  Node_t * cur = head;
  
  while(cur) {
    Node_t * next = cur->right;
    free(cur);
    cur = next;
  }
}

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

//destroy stack helper, also destroys the current tree