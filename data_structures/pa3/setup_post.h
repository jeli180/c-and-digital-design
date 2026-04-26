#ifndef __SETUP_POST_H__
#define __SETUP_POST_H__

typedef struct _Node_t {
  int is_leaf;
  int side;
  int id;
  char cut;
  int height;
  int width;
  int root_height;
  int root_width;
  int root_valid;
  struct _Node_t * left; //prev
  struct _Node_t * right; //next
} Node_t;

Node_t * file_to_post(char * filename, int * num_leaf, int * num_node); //returns post order linked list and adds side

Node_t * add_dim(Node_t * list);

typedef struct {
  int width;
  int height;
} dim;

#endif
