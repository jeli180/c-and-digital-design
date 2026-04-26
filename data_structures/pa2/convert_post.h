#ifndef __CONVERT_POST_H__
#define __CONVERT_POST_H__
#include <stdbool.h>

typedef struct Node{
  bool is_num;
  int side;
  char cut; //can only be V, H
  int id;
  int width; //double as width of cut box
  int height; //double as height of cut box
  int coordx;
  int coordy;
  struct Node *next;
  struct Node *prev;
} Node_t;

typedef struct {
  char cut;
  int side;  
} cut_item;

Node_t * file_to_post(char *filename, int * num_nodes, Node_t ** tail);

int post_to_file(char *filename, Node_t * list);

#endif