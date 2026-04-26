#ifndef __CALC_COORDS_H__
#define __CALC_COORDS_H__
#include "convert_post.h"

int add_coords(Node_t * tail, int num_nodes); //return NULL on fail or head of the list on success

int coords_print(char * filename, Node_t * head);

#endif