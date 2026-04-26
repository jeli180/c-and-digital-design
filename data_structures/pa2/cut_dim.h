#ifndef __CUT_DIM_H__
#define __CUT_DIM_H__
#include "convert_post.h"

typedef struct {
  int width;
  int height;
} dim;

Node_t * add_dim(Node_t * list);

int dim_to_file(char *filename, Node_t * list);

#endif