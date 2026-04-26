#ifndef __EVALUATE_H__
#define __EVALUATE_H__
#include "hbt.h"

//return -1 if file invalid, 0 if wrong format, 1 if no error
int read_file(char * filename, Tnode ** root);

//return 1 if valid, 0 if not
int is_bst(Tnode * root, int min, int max);

//return height, change valid if something isn't valid
int is_balanced(Tnode * root, int * valid);

#endif