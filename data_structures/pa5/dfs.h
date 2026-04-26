#ifndef __DFS_H__
#define __DFS_H__
#include "setup.h"

Bar ** init_djikstra(Bar ** v, int num_bar, int start_row);

int get_cost(Bar ** v, int num_bar);

//run djikstras given vertices with adjacency lists
Bar ** djikstra(Bar ** v, int num_bar); 

#endif

