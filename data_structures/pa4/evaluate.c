#include <stdio.h>
#include <stdlib.h>
#include "evaluate.h"

int read_file(char * filename, Tnode ** root) {
  FILE * fp = fopen(filename, "rb");

  if (!fp) return -1;

  char ct;
  int key;
  Tnode * cur = NULL;
  Tnode * parent = NULL;
  int side; //0 means left, 1 means right
  Tnode ** realloc_temp;
  
  int stack_size = 10;
  int idx = 0;
  int done = 0;

  Tnode ** stack = malloc(stack_size * sizeof(*stack));
  if (!stack) {
    fclose(fp);
    return 0;
  }

  //put root node in stack
  if (!fread(&key, sizeof(int), 1, fp)) {
    free(stack);
    fclose(fp);
    return 0;
  }

  if (!fread(&ct, sizeof(char), 1, fp)) {
    free(stack);
    fclose(fp);
    return 0;
  }

  cur = malloc(sizeof(Tnode));
  if (!cur) {
    free(stack);
    fclose(fp);
    return 0;
  }
  cur->key = key;
  cur->left = NULL;
  cur->right = NULL;
  *root = cur;
  if (ct == 3) {
    stack[idx] = cur;
    idx++;
    parent = cur;
    side = 0;
  } else if (ct == 2) {
    parent = cur;
    side = 0;
  } else if (ct == 1) {
    parent = cur;
    side = 1;
  } else if (ct == 0) {
    free(stack);
    if (fread(&key, sizeof(int), 1, fp)) {
      fclose (fp);
      return 0;
    } else {
      fclose(fp);
      return 1;
    }
  } else {
    free(stack);
    fclose(fp);
    return 0;
  }

  while (1) {
    if (done) {
      if (fread(&key, sizeof(int), 1, fp)) {
        free(stack);
        fclose(fp);
        return 0;
      }
      break;
    }

    if (!fread(&key, sizeof(int), 1, fp)) break;

    if (!fread(&ct, sizeof(char), 1, fp)) {
      fclose(fp);
      free(stack);
      return 0;
    }

    cur = malloc(sizeof(Tnode));
    if (!cur) {
      free(stack);
      fclose(fp);
      return 0;
    }
    cur->key = key;
    cur->left = NULL;
    cur->right = NULL;

    //connect to correct parent
    if (side) parent->right = cur;
    else parent->left = cur;

    if (ct == 3) {
      if (idx >= stack_size) {
        stack_size *= 2;
        realloc_temp = realloc(stack, stack_size * sizeof(*stack));
        if (!realloc_temp) {
          free(stack);
          fclose(fp);
          return 0;
        }
        stack = realloc_temp;
      }
      stack[idx] = cur;
      idx++;

      parent = cur;
      side = 0;
    } else if (ct == 2) {
      parent = cur;
      side = 0;
    } else if (ct == 1) {
      parent = cur;
      side = 1;
    } else if (ct == 0) {
      if (idx > 0) {
        parent = stack[idx - 1];
        idx--;
        side = 1;
      } else {
        done = 1;
      }
    } else {
      free(stack);
      fclose(fp);
      return 0;
    }
  }

  free(stack);
  fclose(fp);
  return 1;
}

int is_bst(Tnode * root, int min, int max) {
  //traverse the tree recursively, check if greater and less than a passed value
  //return 1 if valid, 0 if not
  //min is not inclusive max is inclusive

  if (!root) {
    return 1;
  }

  int valid = 1;

  if (!(root->key >= min && root->key <= max)) valid = 0;
  if (!is_bst(root->left, min, root->key)) valid = 0;
  if (!is_bst(root->right, root->key, max)) valid = 0;

  return valid;
}

int is_balanced(Tnode * root, int *valid) {
  //return heights
  if (!root) return 0;

  int left_height;
  int right_height;
  int diff;

  left_height = is_balanced(root->left, valid);
  right_height = is_balanced(root->right, valid);

  diff = left_height - right_height;
  if (diff <= -2 || diff >= 2) *valid = 0;

  if (left_height > right_height) return left_height + 1;
  else return right_height + 1;
  
}