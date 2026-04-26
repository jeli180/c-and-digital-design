#include <stdio.h>
#include <stdlib.h>

#include "setup_post.h"
#include "convert_tree.h"
#include "root_op.h"

static Node_t * clone_tree(Node_t * root); //return cloned tree root
static void destroy_list(Node_t * head);
static void destroy_tree(Node_t * root);

int main(int argc, char *argv[]) {
  if (argc != 6) return EXIT_FAILURE;

  //structure:
  //create post order list with sides
  int num_leaf;
  int num_node;
  Node_t * post_list = file_to_post(argv[1], &num_leaf, &num_node);
  if (!post_list) return EXIT_FAILURE;

  //add dim to list
  Node_t * temp;
  temp = add_dim(post_list);
  if (!temp) {
    destroy_list(post_list);
    return EXIT_FAILURE;
  }
  post_list = temp; //should already be true

  //create binary tree with list
  Node_t * tree = post_to_tree(post_list);
  if (!tree) {
    destroy_list(post_list);
    return EXIT_FAILURE;
  }

  //output 1: 
  //reroot starting with left
  //print the rerooted tree
  Node_t * tree1 = clone_tree(tree);
  if (!tree1) {
    destroy_list(post_list);
    destroy_tree(tree);
    return EXIT_FAILURE;
  }
  temp = reroot(tree1, 1);
  if (!temp) {
    destroy_tree(tree1);
    destroy_tree(tree);
    destroy_list(post_list);
    return EXIT_FAILURE;
  }
  tree1 = temp;
  if (!print_pre(tree1, argv[2], 0)) {
    destroy_tree(tree1);
    destroy_tree(tree);
    destroy_list(post_list);
    return EXIT_FAILURE;
  }

  destroy_tree(tree1);

  //output 2:
  //reroot starting with right
  //print the rerooted tree
  tree1 = clone_tree(tree);
  if (!tree1) {
    destroy_list(post_list);
    destroy_tree(tree);
    return EXIT_FAILURE;
  }
  temp = reroot(tree1, 2);
  if (!temp) {
    destroy_tree(tree1);
    destroy_tree(tree);
    destroy_list(post_list);
    return EXIT_FAILURE;
  }
  tree1 = temp;
  if (!print_pre(tree1, argv[3], 0)) {
    destroy_tree(tree1);
    destroy_tree(tree);
    destroy_list(post_list);
    return EXIT_FAILURE;
  }

  destroy_tree(tree1);

  //output 3:
  //use original tree to add reroot dims | also returns min idx 
  //print the original tree in reroot mode
  int min_idx = add_reroot_dim(tree);
  if (!print_pre(tree, argv[4], 1)) {
    destroy_tree(tree);
    destroy_list(post_list);
    return EXIT_FAILURE;
  }

  //output 4:
  //use min idx to get path to that node
  //use path to get rerooted tree
  //print rerooted tree

  //if min idx = 0 print original tree
  if (min_idx) {
    int * path = find_path(tree, min_idx);
    if (!path) {
      destroy_tree(tree);
      destroy_list(post_list);
      return EXIT_FAILURE;
    }
    temp = path_reroot(tree, path, 0);
    if (!temp) {
      destroy_tree(tree);
      destroy_list(post_list);
      free(path);
      return EXIT_FAILURE;
    }
    tree = temp;
    if (!print_pre(tree, argv[5], 0)) {
      destroy_tree(tree);
      destroy_list(post_list);
      free(path);
      return EXIT_FAILURE;
    }
    free(path);
  } else {
    if (!print_pre(tree, argv[5], 0)) {
      destroy_tree(tree);
      destroy_list(post_list);
      return EXIT_FAILURE;
    }
  }

  destroy_tree(tree);
  destroy_list(post_list);
  return EXIT_SUCCESS;
}

static Node_t * clone_tree(Node_t * cur) {
  if (!cur) return NULL;

  Node_t * cpy = malloc(sizeof(*cpy));
  if (!cpy) return NULL;

  *cpy = *cur;

  cpy->left = clone_tree(cur->left);
  cpy->right = clone_tree(cur->right);

  return cpy;
}

static void destroy_list(Node_t * head) {
  Node_t * cur = head;
  Node_t * temp = NULL;
  while (cur) {
    temp = cur->right;
    free(cur);
    cur = temp;
  }
  return;
}

static void destroy_tree(Node_t * root) {
  if (!root) return;

  destroy_tree(root->left);
  destroy_tree(root->right);
  free(root);
}