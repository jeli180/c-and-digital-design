#ifndef __CONVERT_TREE_H__
#define __CONVERT_TREE_H__
#include "setup_post.h"

Node_t * post_to_tree(Node_t * post_head); //create binary tree with post order linked list

Node_t * reroot(Node_t * root, int dir); //recursive to return max depth rerooted binary tree

int print_pre(Node_t * root, char * filename, int print_root); //return 1 if success, 0 if fail

#endif