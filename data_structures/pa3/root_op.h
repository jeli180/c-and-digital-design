#ifndef __ROOT_OP_H__
#define __ROOT_OP_H__
#include "setup_post.h"

int add_reroot_dim(Node_t * root); //modify the tree to have reroot min dim 

int * find_path(Node_t * root, int min_idx); //get the path to the min_idx reroot node 

Node_t * path_reroot(Node_t * root, int * path, int idx);

#endif