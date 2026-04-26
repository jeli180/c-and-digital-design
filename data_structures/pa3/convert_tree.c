#include <stdio.h>
#include <stdlib.h>
#include "convert_tree.h"

static void destroy_tree_stack(Node_t ** stack, int idx);
static void destroy_subtree(Node_t * root);

Node_t * post_to_tree(Node_t * post_head) {

  if (!post_head) return NULL;

  int stack_size = 10;
  int stack_idx = 0;
  Node_t ** stack = malloc(stack_size * sizeof(*stack));
  if (!stack) return NULL;

  Node_t * cur_list = post_head;
  Node_t * cur_tree;
  Node_t ** realloc_temp;
  Node_t * root;

  while (cur_list) {
    //create node
    cur_tree = malloc(sizeof(*cur_tree));
    if (!cur_tree) {
      destroy_tree_stack(stack, stack_idx);
      return NULL;
    }

    if (cur_list->is_leaf) {
      //cur is a leaf
      //create node and push
      //increment stack_idx and check if it equals stack_size (if yes expand stack)
      cur_tree->is_leaf = 1;
      cur_tree->side = cur_list->side;
      cur_tree->id = cur_list->id;
      cur_tree->height = cur_list->height;
      cur_tree->width = cur_list->width;
      cur_tree->left = NULL;
      cur_tree->right = NULL;

      stack[stack_idx] = cur_tree;
      stack_idx++;

      if (stack_idx == stack_size) {
        stack_size *= 2;
        realloc_temp = realloc(stack, stack_size * sizeof(*realloc_temp));
        if (!realloc_temp) {
          destroy_tree_stack(stack, stack_idx);
          return NULL;
        }
        stack = realloc_temp;
      }
    } else {
      //cur is a cut
      //need to create a tree node for the cut, set left and right to top 2 stack, pop twice, push
      //decrement stack_idx

      cur_tree->is_leaf = 0;
      cur_tree->cut = cur_list->cut;
      cur_tree->side = cur_list->side;
      cur_tree->height = cur_list->height;
      cur_tree->width = cur_list->width;
      cur_tree->left = stack[stack_idx - 2];
      cur_tree->right = stack[stack_idx - 1];

      stack_idx -= 2;
      stack[stack_idx] = cur_tree;
      stack_idx++;
    }
    cur_list = cur_list->right;
  }

  //last cut node will be in stack[0] (or stack[stack_idx - 1])
  root = stack[0];
  free(stack);
  return(root);
}

Node_t * reroot(Node_t * root, int dir) {
  //dir = 1 is left, dir = 2 is right

  if (!root) return NULL;

  //check if at max depth (with zigzag)
  if (dir == 1 && root->left->is_leaf) return root;
  if (dir == 2 && root->right->is_leaf) return root;

  Node_t * new_root;

  if (dir == 1) { //first move left
    new_root = root->left;
    root->left = new_root->left;
    new_root->left = root;
    new_root = reroot(new_root, 2);
  } else {
    new_root = root->right;
    root->right = new_root->right;
    new_root->right = root;
    new_root = reroot(new_root, 1);
  }

  return new_root;
}

int print_pre(Node_t * root, char * filename, int print_root) {
  if (!root) return 0;

  FILE * fp = fopen(filename, "w");
  if (!fp) return 0;

  int stack_size = 10;
  int stack_idx = 0;
  Node_t ** stack = malloc(stack_size * sizeof(*stack));
  if (!stack) {
    fclose(fp);
    return 0;
  }

  Node_t * cur = root;
  Node_t ** realloc_temp;

  //loop keeps going left
  while (1) {
    //print cur
    //setup next cur
    if (cur->is_leaf) {
      //when hit a left leaf, print right leaf using top stack, pop stack
      //continue until stack right term is not leaf then loop continues
      if (print_root && cur->root_valid) fprintf(fp, "%d(%d,%d)\n", cur->id, cur->root_width, cur->root_height);
      else if (print_root && !cur->root_valid) fprintf(fp, "%d\n", cur->id);
      else fprintf(fp, "%d(%d,%d)\n", cur->id, cur->width, cur->height);
      
      while (stack_idx > 0 && stack[stack_idx - 1]->right->is_leaf) {
        if (print_root && stack[stack_idx - 1]->right->root_valid) fprintf(fp, "%d(%d,%d)\n", stack[stack_idx - 1]->right->id, stack[stack_idx - 1]->right->root_width, stack[stack_idx - 1]->right->root_height);
        else if (print_root && !stack[stack_idx - 1]->right->root_valid) fprintf(fp, "%d\n", stack[stack_idx - 1]->right->id);
        else fprintf(fp, "%d(%d,%d)\n", stack[stack_idx - 1]->right->id, stack[stack_idx - 1]->right->width, stack[stack_idx - 1]->right->height);
        stack_idx--;
      }

      //situations: if nothing in stack, all nodes have been printed
      if (stack_idx == 0) break; //stop condition
      //if there are still elements in stack, top stack item has right node that is not leaf
      //set cur equal to the right node to be handled in next iteration, pop stack
      else {
        cur = stack[stack_idx - 1]->right;
        stack_idx--;
      }
    
    } else {
      //cur is a cut
      //print the cut, push to stack, check for realloc
      //set cur to cur->left
      if (print_root && cur->root_valid) fprintf(fp, "%c(%d,%d)\n", cur->cut, cur->root_width, cur->root_height);
      else fprintf(fp, "%c\n", cur->cut);
      stack[stack_idx] = cur;
      stack_idx++;

      //realloc maybe
      if (stack_idx == stack_size) {
        stack_size *= 2;
        realloc_temp = realloc(stack, stack_size * sizeof(*stack));
        if (!realloc_temp) {
          free(stack);
          fclose(fp);
          return 0;
        }
        stack = realloc_temp;
      }
      cur = cur->left;
    }
  }

  //all nodes printed successfully, no data in stack
  free(stack);
  fclose(fp);
  return 1;
}

//======== helpers

//destroy_tree_stack is tricky, since each element of the stack could be a tree, need to implement recursively
static void destroy_tree_stack(Node_t ** stack, int idx) {
  //idx points to first empty entry, need to free entries 0->idx-1
  for (int i = 0; i < idx; i++) {
    destroy_subtree(stack[i]);
  }
  free(stack);
}

//recursive destroy
static void destroy_subtree(Node_t * root) {
  if (!root) return;

  destroy_subtree(root->left);
  destroy_subtree(root->right);
  free(root);
}

