#include <stdio.h>
#include <stdlib.h>
#include "dfs.h"
#include <limits.h>

static Bar ** init_minheap(Bar ** v, int num_bar);
static Bar * get_min(Bar ** minheap, int * size);
static void down_heapify(Bar ** minheap, int size);
static void up_heapify(Bar ** minheap, int idx);

Bar ** init_djikstra(Bar ** v, int num_bar, int start_row) {
  if (!v) return NULL;

  //set reset the vertices for new djikstra, set source as start_row start bar
  for (int i = 0; i < num_bar; i++) {
    v[i]->status = unvisited;
    v[i]->pred = NULL;
    if (v[i]->type == start && v[i]->p1.r == start_row) v[i]->cost = 0;
    else v[i]->cost = INT_MAX;
  }

  return v;
}

int get_cost(Bar ** v, int num_bar) {
  if (!v) return 0;

  int min_cost = INT_MAX;

  for (int i = 0; i < num_bar; i++) {
    if (v[i]->type == end && v[i]->cost < min_cost) min_cost = v[i]->cost;
  }

  return min_cost;
}

Bar ** djikstra(Bar ** v, int num_bar) {
  int heap_size = num_bar;

  Bar ** minheap = init_minheap(v, num_bar);
  if (!minheap) return NULL;

  while (heap_size > 0) {
    Bar * u = get_min(minheap, &heap_size);

    if (!u) break;
    if (u->cost == INT_MAX) break;

    u->status = processed;

    for (int i = 0; i < u->num_edge; i++) {
      Bar * temp = u->adj_list[i].dest;
      int edge_cost = u->adj_list[i].edge_cost;

      if (temp->status == processed) continue;

      int new_cost = u->cost + edge_cost;

      if (new_cost < temp->cost) {
        temp->cost = new_cost;
        temp->pred = u;
        up_heapify(minheap, temp->heap_idx);
      }
    }
  }

  free(minheap);
  return v;
}

//iterate through v using num_bar
//allocate minheap of num_bar Bar* elements
//use 2 idx to add elements
static Bar ** init_minheap(Bar ** v, int num_bar) {
  if (!v) return NULL;

  Bar ** minheap = malloc(sizeof(*minheap) * num_bar);
  if (!minheap) return NULL;

  int low_idx = 0;
  int high_idx = num_bar - 1;

  for (int i = 0; i < num_bar; i++) {
    if (v[i]->cost) { //inf vertice
      minheap[high_idx] = v[i];
      v[i]->heap_idx = high_idx;
      high_idx--;
    } else {
      minheap[low_idx] = v[i];
      v[i]->heap_idx = low_idx;
      low_idx++;
    }
  }

  return minheap;
}

//return element 0
//down_heapify
//decrement size
static Bar * get_min(Bar ** minheap, int * size) {
  if (!minheap || !size || *size == 0) return NULL;

  Bar * temp = minheap[0];
  temp->heap_idx = -1;

  (*size)--;

  if (*size > 0) {
    minheap[0] = minheap[*size];
    minheap[0]->heap_idx = 0;
    down_heapify(minheap, *size);
  }

  return temp;
}

static void down_heapify(Bar ** minheap, int size) {
  int idx = 0;

  while (1) {
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;
    int smallest = idx;

    if (left < size && minheap[left]->cost < minheap[smallest]->cost) {
        smallest = left;
    }
    if (right < size && minheap[right]->cost < minheap[smallest]->cost) {
        smallest = right;
    }

    if (smallest == idx) {
        break;
    }
    
    //vertice at idx has higher cost than vertice at smallest
    //swap and update heap_idx of both elements
    minheap[idx]->heap_idx = smallest;
    minheap[smallest]->heap_idx = idx;

    Bar * temp = minheap[idx];
    minheap[idx] = minheap[smallest];
    minheap[smallest] = temp;
    
    idx = smallest;
  }
}

static void up_heapify(Bar ** minheap, int idx) {
  while (idx > 0) {
    int parent = (idx - 1) / 2;

    if (minheap[parent]->cost <= minheap[idx]->cost) {
        break;
    }

    minheap[idx]->heap_idx = parent;
    minheap[parent]->heap_idx = idx;

    Bar *temp = minheap[idx];
    minheap[idx] = minheap[parent];
    minheap[parent] = temp;

    idx = parent;
  }
}