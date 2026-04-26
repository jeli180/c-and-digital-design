#ifndef __SETUP_H__
#define __SETUP_H__

typedef enum {
  unvisited,
  processed
} status_t;

typedef enum {
  start,
  end,
  normal,
} board_t;

typedef struct _Edge {
  struct _Bar * dest;
  int edge_cost; 
} Edge;

typedef struct _Pole {
  int r;
  int c;
} Pole;

typedef struct _Bar {
  status_t status;
  board_t type;
  struct _Bar * pred;
  int cost;
  int preplaced; //0 if not preplaced, 1 if preplaced
  Pole p1;
  Pole p2;
  
  Edge * adj_list;
  int num_edge;

  int heap_idx;
} Bar;

Bar ** make_vertices(char * filename, int * row, int * col, int * num_bar); //adjacency lists are NULL
void add_adjacency_list(Bar ** v, int row, int col, int num_bar);

#endif