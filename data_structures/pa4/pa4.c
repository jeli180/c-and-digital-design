#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "build.h"
#include "evaluate.h"

static void destroy_tree(Tnode * root);

int main(int argc, char *argv[]) {
  if (argc == 4) {
    if (strcmp(argv[1], "-b") != 0) return EXIT_FAILURE;
    Tnode * bst = NULL;
    int status;
    status = build_bst(argv[2], &bst);
    printf("%d\n", status);
    if (status == -1) {
      return EXIT_FAILURE;
    } else if (status == 0) {
      print_preorder_bst(argv[3], bst);
      destroy_tree(bst);
      return EXIT_FAILURE;
    } else {
      if (!print_preorder_bst(argv[3], bst)) {
        destroy_tree(bst);
        return EXIT_FAILURE;
      }
      destroy_tree(bst);
      return EXIT_SUCCESS;
    }
  } else if (argc == 3) {
    if (strcmp(argv[1], "-e") != 0) return EXIT_FAILURE;
    Tnode * bst = NULL;
    int status;
    int bst_valid = 0;
    int balance_valid = 1;
    status = read_file(argv[2], &bst);

    if (status == -1) {
      printf("%d,%d,%d\n", status, 0, 0);
      return EXIT_FAILURE;
    }

    if (status == 0) {
      printf("%d,%d,%d\n", status, 0, 0);
      destroy_tree(bst);
      return EXIT_FAILURE;
    }

    bst_valid = is_bst(bst, HBT_MIN, HBT_MAX);

    is_balanced(bst, &balance_valid);

    if (status == 1) {
      printf("%d,%d,%d\n", status, bst_valid, balance_valid);
      destroy_tree(bst);
      return EXIT_SUCCESS;
    }
    return EXIT_FAILURE;
  } else {
    return EXIT_FAILURE;
  }
}

static void destroy_tree(Tnode * root) {
  if (!root) return;

  destroy_tree(root->left);
  destroy_tree(root->right);
  free(root);
}

