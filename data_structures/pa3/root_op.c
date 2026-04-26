#include <stdio.h>
#include <stdlib.h>
#include "root_op.h"

static void calc_subtree(Node_t * subtree, char type, int op_height, int op_width, int * idx, int * min_idx, long * min_size);

static int path_rec(Node_t * cur, int min_idx, int * idx, int ** path, int path_idx, int * path_size);

int add_reroot_dim (Node_t * root) {
  root->root_valid = 0;
  if (root->left) root->left->root_valid = 0;
  if (root->right) root->right->root_valid = 0;

  //for output 4: pass common tracking variables
  //pass current idx (only counting rerootable nodes)
  //pass min idx
  //pass min size (height * width of rerooted tree)
  int idx = 0;
  int min_idx = 0;
  long min_size = (long)root->height * (long)root->width;

  //process left subtree
  if (!root->left->is_leaf) calc_subtree(root->left, root->cut, root->right->height, root->right->width, &idx, &min_idx, &min_size);
  //process right subtree
  if (!root->right->is_leaf) calc_subtree(root->right, root->cut, root->left->height, root->left->width, &idx, &min_idx, &min_size);

  return min_idx;
}

static void calc_subtree (Node_t * subtree, char type, int op_height, int op_width, int * idx, int * min_idx, long *min_size) {
  int new_width; 
  int new_height;

  //if horizontal, heights added, width max

  //=== left edge is new root case

  //need to calc right dim to use with unchanged left dim to find reroot dim for left node
  if (type == 'H') {
    new_height = op_height + subtree->right->height;
    new_width = op_width > subtree->right->width ? op_width : subtree->right->width;
  } else {
    new_height = op_height > subtree->right->height ? op_height : subtree->right->height;
    new_width = op_width + subtree->right->width;
  }

  //use right dim to calc min dim of tree if rerooted at left edge and write into left node
  if (subtree->cut == 'H') {
    subtree->left->root_height = new_height + subtree->left->height;
    subtree->left->root_width = new_width > subtree->left->width ? new_width : subtree->left->width;
  } else {
    subtree->left->root_height = new_height > subtree->left->height ? new_height : subtree->left->height;
    subtree->left->root_width = new_width + subtree->left->width;
  }

  //min dim calc
  (*idx)++; //val after incr corresponds to subtree->left
  if ((long)subtree->left->root_height * (long)subtree->left->root_width < *min_size) {
    *min_size = (long)subtree->left->root_height * (long)subtree->left->root_width;
    *min_idx = *idx;
  }

  //recursive call to left if it isn't a leaf
  subtree->left->root_valid = 1;
  if (!subtree->left->is_leaf) calc_subtree (subtree->left, subtree->cut, new_height, new_width, idx, min_idx, min_size);

  //=== right edge is new root case
  if (type == 'H') {
    new_height = op_height + subtree->left->height;
    new_width = op_width > subtree->left->width ? op_width : subtree->left->width;
  } else {
    new_height = op_height > subtree->left->height ? op_height : subtree->left->height;
    new_width = op_width + subtree->left->width;
  }

  if (subtree->cut == 'H') {
    subtree->right->root_height = new_height + subtree->right->height;
    subtree->right->root_width = new_width > subtree->right->width ? new_width : subtree->right->width;
  } else {
    subtree->right->root_height = new_height > subtree->right->height ? new_height : subtree->right->height;
    subtree->right->root_width = new_width + subtree->right->width;
  }

  (*idx)++; //val after incr corresponds to subtree->right
  if ((long)subtree->right->root_height * (long)subtree->right->root_width < *min_size) {
    *min_size = (long)subtree->right->root_height * (long)subtree->right->root_width;
    *min_idx = *idx;
  }

  subtree->right->root_valid = 1;
  if (!subtree->right->is_leaf) calc_subtree (subtree->right, subtree->cut, new_height, new_width, idx, min_idx, min_size);
}

int * find_path(Node_t * root, int min_idx) {
  if (!root || min_idx == 0) return NULL;

  //min_idx should never be 0 (original tree is chosen since main checks and skips this function)
  //stop condition of arr is a 0, 1 means go left 2 means go right

  //pass cur node, idx associated with that node, as well as a common path array
  //when min_idx is reached and common array contains correct path, return 1 
  //else return 0
  //also pass path idx (which element of path currently on, should be the next free index)
  
  int * path = calloc(10, sizeof(int));
  int idx = 0;
  int path_size = 10;

  //go left
  path[0] = 1;
  if (path_rec(root->left, min_idx, &idx, &path, 1, &path_size)) {
    if (path[0]) return path;
    else {
      free(path);
      return NULL;
    }
  }

  //go right
  path[0] = 2;

  if (path_rec(root->right, min_idx, &idx, &path, 1, &path_size)) {
    //ADD if path[0] = 0, there was an error
    if (path[0]) return path;
    else {
      free(path);
      return NULL;
    }
  }
  
  free(path);
  return NULL;
}

static int path_rec(Node_t * cur, int min_idx, int * idx, int ** path, int path_idx, int * path_size) {
  if (!cur) {
    (*idx)--;  
    return 0;
  }

  //check if need realloc path
  if (path_idx == *path_size) {
    *path_size *= 2;
    int * temp = realloc(*path, (*path_size) * sizeof(int));
    if (!temp) {
      (*path)[0] = 0;
      return 1;
    }
    *path = temp;
  }

  //check if *idx == min_idx
  //if yes, add stop condition to path and start return 1 chain
  if (*idx == min_idx) {
    (*path)[path_idx] = 0;
    return 1;
  }

  //go left
  (*idx)++;
  (*path)[path_idx] = 1;
  if (path_rec(cur->left, min_idx, idx, path, path_idx + 1, path_size)) return 1;

  //go right
  (*idx)++;
  (*path)[path_idx] = 2;
  if (path_rec(cur->right, min_idx, idx, path, path_idx + 1, path_size)) return 1;

  return 0;
}

Node_t * path_reroot(Node_t * root, int * path, int idx) {
  if (!root || !path) return NULL;

  //idx is path idx to take in current recursion
  if (!path[idx + 1]) return root;

  Node_t * new_root;

  if (path[idx] == 1) {
    new_root = root->left;
    if (path[idx + 1] == 1) {
      root->left = new_root->right;
      new_root->right = root;
    } else {
      root->left = new_root->left;
      new_root->left = root;
    }
  } else {
    new_root = root->right;
    if (path[idx + 1] == 1) {
      root->right = new_root->right;
      new_root->right = root;
    } else {
      root->right = new_root->left;
      new_root->left = root;
    }
  }

  new_root = path_reroot(new_root, path, idx + 1);

  return new_root;
}