#include <stdio.h>
#include <stdlib.h>
#include "setup.h"
#include <limits.h>

//take input file, return the vertice array, height/width of poles, and number of bars(vertices)
//main will initialize all passed values to NULL/0
//return NULL if any error

//row coords start at 0
//col coords start at -1 for start bar p1, end at input file passed col for end bar p2
//p1 will be the top/left pole
Bar ** make_vertices(char * filename, int * row, int * col, int * num_bar) {
  FILE * fp = fopen(filename, "r");
  if (!fp) return NULL;

  int r;
  int c;
  int v_idx = 0;

  fscanf(fp, "%d %d", &r, &c);
  *num_bar = r * c * 2 + r - c;
  *row = r;
  *col = c;

  Bar ** v = malloc(sizeof(*v) * *num_bar);
  if (!v) {
    fclose(fp);
    return NULL;
  }

  char *buf = malloc((c + 1) * sizeof(char));
  if (!buf) {
      fclose(fp);
      free(v);
      return NULL;
  }

  Bar * temp = NULL;
  //read loop
  for (int i = 0; i < r - 1; i++) { //step through rows
    fscanf(fp, "%s", buf);

    //add start bar
    temp = malloc(sizeof(Bar));
    temp->status = unvisited;
    temp->type = start;
    temp->pred = NULL;
    temp->cost = INT_MAX;
    temp->preplaced = 0;
    temp->p1.r = i;
    temp->p1.c = -1;
    temp->p2.r = i;
    temp->p2.c = 0;
    temp->adj_list = NULL;
    temp->num_edge = 0;
    temp->heap_idx = 0;

    v[v_idx] = temp;
    v_idx++;

    //step through columns
    for (int j = 0; j < c; j++) {
      //add vertical bar
      temp = malloc(sizeof(Bar));
      temp->status = unvisited;
      temp->type = normal;
      temp->pred = NULL;
      temp->cost = INT_MAX;
      temp->preplaced = buf[j] == '1' ? 1 : 0; //consider preplaced
      temp->p1.r = i;
      temp->p1.c = j;
      temp->p2.r = i + 1;
      temp->p2.c = j;
      temp->adj_list = NULL;
      temp->num_edge = 0;
      temp->heap_idx = 0;

      v[v_idx] = temp;
      v_idx++;

      //add horizontal bar
      temp = malloc(sizeof(Bar));
      temp->status = unvisited;
      temp->type = j == c - 1 ? end : normal;
      temp->pred = NULL;
      temp->cost = j == c - 1 ? 0 : INT_MAX;
      temp->preplaced = 0; 
      temp->p1.r = i;
      temp->p1.c = j;
      temp->p2.r = i;
      temp->p2.c = j + 1;
      temp->adj_list = NULL;
      temp->num_edge = 0;
      temp->heap_idx = 0;

      v[v_idx] = temp;
      v_idx++;
    }
  }

  //TODO add bottom row to end of v
  //start bar
  temp = malloc(sizeof(Bar));
  temp->status = unvisited;
  temp->type = start;
  temp->pred = NULL;
  temp->cost = INT_MAX;
  temp->preplaced = 0; 
  temp->p1.r = r - 1;
  temp->p1.c = -1;
  temp->p2.r = r - 1;
  temp->p2.c = 0;
  temp->adj_list = NULL;
  temp->num_edge = 0;
  temp->heap_idx = 0;

  v[v_idx] = temp;
  v_idx++;

  //step through columns, r = row - 1
  for (int i = 0; i < c; i++) {
    temp = malloc(sizeof(Bar));
    temp->status = unvisited;
    temp->type = i == c - 1 ? end : normal;
    temp->pred = NULL;
    temp->cost = i == c - 1 ? 0 : INT_MAX;
    temp->preplaced = 0; 
    temp->p1.r = r - 1;
    temp->p1.c = i;
    temp->p2.r = r - 1;
    temp->p2.c = i + 1;
    temp->adj_list = NULL;
    temp->num_edge = 0;
    temp->heap_idx = 0;

    v[v_idx] = temp;
    v_idx++;
  }

  fclose(fp);
  free(buf);
  return v;
}

//add adjacency list to every vertice object
//include edge cost 
void add_adjacency_list(Bar ** v, int row, int col, int num_bar) {
  if (!v) return;

  Edge * temp = NULL;

  //iterate through v
  for (int i = 0; i < num_bar; i++) {
    if (v[i]->type == start) {
      if (v[i]->p1.r == 0) { //top start bar
        temp = malloc(sizeof(*temp));
        v[i]->num_edge = 1;
        //check if vert bar is preplaced
        if (v[i + 1]->preplaced == 1) {
          temp[0].dest = v[i + 1];
          temp[0].edge_cost = 0;
        } else {
          temp[0].dest = v[i + 1];
          temp[0].edge_cost = 1;
        }
      } else if (v[i]->p1.r == row - 1) { //bottom start bar
        temp = malloc(sizeof(*temp));
        v[i]->num_edge = 1;
        if (v[i - 2 * col]->preplaced == 1) {
          temp[0].dest = v[i - 2 * col];
          temp[0].edge_cost = 0;
        } else {
          temp[0].dest = v[i - 2 * col];
          temp[0].edge_cost = 1;
        }
      } else { //normal start bar
        temp = malloc(sizeof(*temp) * 2);
        v[i]->num_edge = 2;
        temp[0].dest = v[i - 2 * col];
        //temp[1].dest = v[i + 2];
        temp[1].dest = v[i + 1];
        //check both vert for preplace
        if (v[i - 2 * col]->preplaced == 1 && v[i + 1]->preplaced == 1) {
          temp[0].edge_cost = 0;
          //temp[1].edge_cost = 1;
          temp[1].edge_cost = 0;
        } else if (v[i - 2 * col]->preplaced == 1) { //only upper preplaced
          temp[0].edge_cost = 0;
          //temp[1].edge_cost = 1;
          temp[1].edge_cost = 1;
        } else if (v[i + 1]->preplaced == 1) {
          temp[0].edge_cost = 1;
          //temp[1].edge_cost = 1;
          temp[1].edge_cost = 0;
        } else {
          temp[0].edge_cost = 1;
          //temp[1].edge_cost = 2;
          temp[1].edge_cost = 1;
        }
      }
    } else if (v[i]->type == end) { //end bars
      if (v[i]->p1.r == 0) { //top 
        temp = malloc(sizeof(*temp));
        v[i]->num_edge = 1;
        temp[0].dest = v[i - 1];
        //temp[1].dest = v[i - 2];
        //check preplaced
        // if (v[i - 1]->preplaced) {
        //   temp[0].edge_cost = 0;
        //   //temp[1].edge_cost = 1;
        // } else {
        //   temp[0].edge_cost = 1;
        //   //temp[1].edge_cost = 2;
        // }
        temp[0].edge_cost = 1;
      } else if (v[i]->p1.r == row - 1) { //bottom
        temp = malloc(sizeof(*temp));
        v[i]->num_edge = 1;
        //temp[0].dest = v[i - 1];
        temp[0].dest = v[i - col - 2];
        // if (v[i - col - 2]->preplaced) {
        //   //temp[0].edge_cost = 1;
        //   temp[0].edge_cost = 0;
        // } else {
        //   //temp[0].edge_cost = 2;
        //   temp[0].edge_cost = 1;
        // }
        temp[0].edge_cost = 1;
      } else { //normal
        temp = malloc(sizeof(*temp) * 2);
        v[i]->num_edge = 2;
        temp[0].dest = v[i - 1];
        //temp[1].dest = v[i - 2];
        temp[1].dest = v[i - col * 2 - 2];
        // if (v[i - 1]->preplaced && v[i - col * 2 - 2]->preplaced) {
        //   temp[0].edge_cost = 0;
        //   //temp[1].edge_cost = 1;
        //   temp[1].edge_cost = 0;
        // } else if (v[i - 1]->preplaced) {
        //   temp[0].edge_cost = 0;
        //   //temp[1].edge_cost = 1;
        //   temp[1].edge_cost = 1;
        // } else if (v[i - col * 2 - 2]->preplaced) {
        //   temp[0].edge_cost = 1;
        //   //temp[1].edge_cost = 1;
        //   temp[1].edge_cost = 0;
        // } else {
        //   temp[0].edge_cost = 1;
        //   //temp[1].edge_cost = 2;
        //   temp[1].edge_cost = 1;
        // }
        temp[0].edge_cost = 1;
        temp[1].edge_cost = 1;
      }
    } else { //type == normal
      if (v[i]->p1.c == v[i]->p2.c) { //vertical bar
        if (v[i]->p1.r == 0 && v[i]->p2.r == row - 1) { //2 row edge case
          temp = malloc(sizeof(*temp) * 4);
          v[i]->num_edge = 4;
          temp[0].dest = v[i - 1];
          temp[1].dest = v[i + 1];
          temp[2].dest = v[i + (1 + v[i]->p1.c) + 1 + 2 * (col - (1 + v[i]->p1.c))];
          temp[3].dest = v[i + (1 + v[i]->p1.c) + 2 + 2 * (col - (1 + v[i]->p1.c))];

          temp[0].edge_cost = 1;
          temp[1].edge_cost = 1;
          temp[2].edge_cost = 1;
          temp[3].edge_cost = 1;

        } else if (v[i]->p1.r == 0) { //top vert bar
          if (v[i + 1 + 2 * col]->preplaced) {
            temp = malloc(sizeof(*temp) * 5);
            v[i]->num_edge = 5;
            temp[0].dest = v[i - 1];
            temp[1].dest = v[i + 1];
            temp[2].dest = v[i + 1 + 2 * col - 1];
            temp[3].dest = v[i + 1 + 2 * col];
            temp[4].dest = v[i + 1 + 2 * col + 1];
            temp[0].edge_cost = 1;
            temp[1].edge_cost = 1;
            temp[2].edge_cost = 1;
            temp[3].edge_cost = 0;
            temp[4].edge_cost = 1;
          } else {
            temp = malloc(sizeof(*temp) * 4);
            v[i]->num_edge = 4;
            temp[0].dest = v[i - 1];
            temp[1].dest = v[i + 1];
            temp[2].dest = v[i + 1 + 2 * col - 1];
            //temp[3].dest = v[i + 1 + 2 * col];
            temp[3].dest = v[i + 1 + 2 * col + 1];
            temp[0].edge_cost = 1;
            temp[1].edge_cost = 1;
            temp[2].edge_cost = 1;
            //temp[3].edge_cost = 2;
            temp[3].edge_cost = 1;
          }
        } else if (v[i]->p2.r == row - 1) { //bot vert bar
          if (v[i - 1 - 2 * col]->preplaced) {
            temp = malloc(sizeof(*temp) * 5);
            v[i]->num_edge = 5;
            temp[0].dest = v[i - 1]; //
            temp[1].dest = v[i - 1 - 2 * col];
            temp[2].dest = v[i + 1];
            temp[3].dest = v[i + (1 + v[i]->p1.c) + 1 + 2 * (col - (1 + v[i]->p1.c))]; //
            temp[4].dest = v[i + (1 + v[i]->p1.c) + 2 + 2 * (col - (1 + v[i]->p1.c))];
            temp[0].edge_cost = 1;
            temp[1].edge_cost = 0;
            temp[2].edge_cost = 1;
            temp[3].edge_cost = 1;
            temp[4].edge_cost = 1;
          } else {
            temp = malloc(sizeof(*temp) * 4);
            v[i]->num_edge = 4;
            temp[0].dest = v[i - 1]; //
            //temp[1].dest = v[i - 1 - 2 * col];
            temp[1].dest = v[i + 1];
            temp[2].dest = v[i + (1 + v[i]->p1.c) + 1 + 2 * (col - (1 + v[i]->p1.c))]; //
            temp[3].dest = v[i + (1 + v[i]->p1.c) + 2 + 2 * (col - (1 + v[i]->p1.c))];
            temp[0].edge_cost = 1;
            //temp[1].edge_cost = 2;
            temp[1].edge_cost = 1;
            temp[2].edge_cost = 1;
            temp[3].edge_cost = 1;
          }
        } else { //normal vert bar
          if (v[i - 1 - 2 * col]->preplaced && v[i + 1 + 2 * col]->preplaced) {
            temp = malloc(sizeof(*temp) * 6);
            v[i]->num_edge = 6;
            temp[0].dest = v[i - 1]; //
            temp[1].dest = v[i - 1 - 2 * col];
            temp[2].dest = v[i + 1];
            temp[3].dest = v[i + 1 + 2 * col - 1]; //
            temp[4].dest = v[i + 1 + 2 * col];
            temp[5].dest = v[i + 1 + 2 * col + 1];
            temp[0].edge_cost = 1;
            temp[1].edge_cost = 0;
            temp[2].edge_cost = 1;
            temp[3].edge_cost = 1;
            temp[4].edge_cost = 0;
            temp[5].edge_cost = 1;
          } else if (v[i - 1 - 2 * col]->preplaced) { //top preplaced
            temp = malloc(sizeof(*temp) * 5);
            v[i]->num_edge = 5;
            temp[0].dest = v[i - 1];
            temp[1].dest = v[i - 1 - 2 * col];
            temp[2].dest = v[i + 1];
            temp[3].dest = v[i + 1 + 2 * col - 1];
            //temp[4].dest = v[i + 1 + 2 * col];
            temp[4].dest = v[i + 1 + 2 * col + 1];
            temp[0].edge_cost = 1;
            temp[1].edge_cost = 0;
            temp[2].edge_cost = 1;
            temp[3].edge_cost = 1;
            //temp[4].edge_cost = 2;
            temp[4].edge_cost = 1;
          } else if (v[i + 1 + 2 * col]->preplaced) { //bottom preplaced
            temp = malloc(sizeof(*temp) * 5);
            v[i]->num_edge = 5;
            temp[0].dest = v[i - 1];
            //temp[1].dest = v[i - 1 - 2 * col];
            temp[1].dest = v[i + 1];
            temp[2].dest = v[i + 1 + 2 * col - 1];
            temp[3].dest = v[i + 1 + 2 * col];
            temp[4].dest = v[i + 1 + 2 * col + 1];
            temp[0].edge_cost = 1;
            //temp[1].edge_cost = 2;
            temp[1].edge_cost = 1;
            temp[2].edge_cost = 1;
            temp[3].edge_cost = 0;
            temp[4].edge_cost = 1;
          } else {
            temp = malloc(sizeof(*temp) * 4);
            v[i]->num_edge = 4;
            temp[0].dest = v[i - 1];
            //temp[1].dest = v[i - 1 - 2 * col];
            temp[1].dest = v[i + 1];
            temp[2].dest = v[i + 1 + 2 * col - 1];
            //temp[4].dest = v[i + 1 + 2 * col];
            temp[3].dest = v[i + 1 + 2 * col + 1];
            temp[0].edge_cost = 1;
            //temp[1].edge_cost = 2;
            temp[1].edge_cost = 1;
            temp[2].edge_cost = 1;
            //temp[4].edge_cost = 2;
            temp[3].edge_cost = 1;
          }
        }
      } else { //horizontal bar
        if (v[i]->p1.r == 0) { //top horizontal bar
          temp = malloc(sizeof(*temp) * 2);
          v[i]->num_edge = 2;
          temp[0].dest = v[i - 1];
          temp[1].dest = v[i + 1];
          if (v[i - 1]->preplaced) temp[0].edge_cost = 0;
          else temp[0].edge_cost = 1;
          if (v[i + 1]->preplaced) temp[1].edge_cost = 0;
          else temp[1].edge_cost = 1;
        } else if (v[i]->p1.r == row - 1) { //bot horizontal bar
          temp = malloc(sizeof(*temp) * 2);
          v[i]->num_edge = 2;
          temp[0].dest = v[i + v[i]->p2.c - 2 * col - 2];
          temp[1].dest = v[i + v[i]->p2.c - 2 * col];
          if (v[i + v[i]->p2.c - 2 * col - 2]->preplaced) temp[0].edge_cost = 0;
          else temp[0].edge_cost = 1;
          if (v[i + v[i]->p2.c - 2 * col]->preplaced) temp[1].edge_cost = 0;
          else temp[1].edge_cost = 1;
        } else { //normal horizontal bar
          temp = malloc(sizeof(*temp) * 4);
          v[i]->num_edge = 4;
          temp[0].dest = v[i - 1];
          temp[1].dest = v[i + 1];
          temp[2].dest = v[i - 2 * col - 2];
          temp[3].dest = v[i - 2 * col];

          temp[0].edge_cost = v[i - 1]->preplaced ? 0 : 1;
          temp[1].edge_cost = v[i + 1]->preplaced ? 0 : 1;
          temp[2].edge_cost = v[i - 2 * col - 2]->preplaced ? 0 : 1;
          temp[3].edge_cost = v[i - 2 * col]->preplaced ? 0 : 1;
        }
      }
    }

    v[i]->adj_list = temp;
  }
}