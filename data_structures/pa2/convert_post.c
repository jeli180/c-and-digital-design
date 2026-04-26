#include "convert_post.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

static void destroy_s(cut_item ** cut_stack, int stack_idx);

static void destroy(Node_t * head);

static int push_cut(int side, cut_item **cut_stack, char cut, int stack_idx);

static int expand(cut_item ***cut_stack, int new_size);

static void pop_cut(cut_item **cut_stack, Node_t * cur, int idx);

Node_t * file_to_post(char *filename, int * num_nodes, Node_t ** tail) {
  * num_nodes = 0;
  * tail = NULL;

  FILE * fp = fopen(filename, "r");
  if (!fp) return NULL;

  Node_t * head = malloc(sizeof(Node_t));
  if (!head) {
    fclose(fp);
    return NULL;
  }
  head->next = NULL;
  head->prev = NULL;
  Node_t * cur = head;
  Node_t * prev = NULL;

  //create stack for cut items
  int stack_size = 10;
  int stack_idx = 0; //keeps track of where in stack, if greater than stack_size - 1, then realloc cut_stack to stack_size * 2
  cut_item ** cut_stack = malloc(stack_size * sizeof(*cut_stack));
  if (!cut_stack) {
    free(head);
    fclose(fp);
    return NULL;
  }

  //== create postfix loop
  char line[64]; //stores line
  int side = 1; //1 is left, 2 is right


  while (fgets(line, sizeof(line), fp)) {
    if (line[0] == 'H' || line[0] == 'V') {
      //push to stack
      //check if mem allocated correctly
      if (!(push_cut(side, cut_stack, line[0], stack_idx))) {
        destroy(head);
        destroy_s(cut_stack, stack_idx);
        fclose(fp);
        return NULL;
      }
      //push successful
      stack_idx++;

      //check if cut_stack full
      if (stack_idx >= stack_size) {
        if (!expand(&cut_stack, stack_size * 2)) {
          destroy(head);
          destroy_s(cut_stack, stack_idx);
          fclose(fp);
          return NULL;
        }
        stack_size = stack_size * 2;
      }
      //set side to 1
      side = 1;
    } else {
      //special case for first node, since head already allocated
      if (*num_nodes == 0) {
        sscanf(line, "%d(%d,%d)", &cur->id, &cur->width, &cur->height);
        cur->is_num = true;
        cur->side = side;
        (*num_nodes)++;
        //don't need to check for side = 2 since first node will always be on the left
        side = 2;
      } else {
        //create next node
        cur->next = malloc(sizeof(Node_t));
        if (!cur->next) {
          destroy(head);
          destroy_s(cut_stack, stack_idx);
          fclose(fp);
          return NULL;
        }
        prev = cur;
        cur = cur->next;
        cur->prev = prev;
        cur->next = NULL;
        //add to postfix
        sscanf(line, "%d(%d,%d)", &cur->id, &cur->width, &cur->height);
        cur->is_num = true;
        cur->side = side;
        (*num_nodes)++;

        //check if need to add cut node
        if (side == 1) {
          side = 2;
        } else { //side = 2, so pop from cut_stack (could chain )
          while (stack_idx > 0 && cut_stack[stack_idx - 1]->side == 2) {
            //create next node
            cur->next = malloc(sizeof(Node_t));
            if (!cur->next) {
              destroy(head);
              destroy_s(cut_stack, stack_idx);
              fclose(fp);
              return NULL;
            }
            prev = cur;
            cur = cur->next;
            cur->prev = prev;
            cur->next = NULL;
            pop_cut(cut_stack, cur, stack_idx - 1);
            (*num_nodes)++;
            stack_idx--;
          }
          
          //shouldn't happen but guard against illegal indexing
          if (stack_idx == 0) {
            destroy(head);
            destroy_s(cut_stack, stack_idx);
            fclose(fp);
            return NULL;
          }

          //there has to be a left side (side = 1) cut node 
          //create next node
          cur->next = malloc(sizeof(Node_t));
          if (!cur->next) {
            destroy(head);
            destroy_s(cut_stack, stack_idx);
            fclose(fp);
            return NULL;
          }
          prev = cur;
          cur = cur->next;
          cur->prev = prev;
          cur->next = NULL;
          //copy info over
          pop_cut(cut_stack, cur, stack_idx - 1);
          (*num_nodes)++;
          stack_idx--;
          //leave side equal to 2
        }
      }
    }
  }

  //===== file loop done
  cur->next = NULL;
  * tail = cur;
  //all elements of cut_stack should be freed
  destroy_s(cut_stack, stack_idx);
  fclose(fp);
  return head;
}

int post_to_file(char *filename, Node_t * list) {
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
      fprintf(fp, "%c\n", cur->cut);
    }
    cur = cur->next;
  }

  fclose(fp);
  return 1;
}

//==== helpers

static void destroy_s(cut_item ** cut_stack, int stack_idx) {
  for (int i = 0; i < stack_idx; i++) {
    free(cut_stack[i]);
  }
  free(cut_stack);
  return;
}

static void destroy(Node_t * head) {
  Node_t * cur = head;
  Node_t * temp;
  while (cur) {
    temp = cur->next;
    free(cur);
    cur = temp;
  }
  return;
}

static int push_cut(int side, cut_item **cut_stack, char cut, int stack_idx) {
  cut_stack[stack_idx] = malloc(sizeof(cut_item));
  if (!cut_stack[stack_idx]) return 0;
  cut_stack[stack_idx]->cut = cut;
  cut_stack[stack_idx]->side = side;
  return 1;
}

static int expand(cut_item ***cut_stack, int new_size) {
  cut_item ** temp = realloc(*cut_stack, new_size * sizeof(**cut_stack));
  if (!temp) return 0;
  *cut_stack = temp;
  return 1;
}

static void pop_cut(cut_item **cut_stack, Node_t * cur, int idx) {
  //transfer information from cut_stack element pointed to by idx to cur
  cur->is_num = false;
  cur->cut = cut_stack[idx]->cut;
  cur->side = cut_stack[idx]->side;

  //free the cut_stack element
  free(cut_stack[idx]);
  return;
}

