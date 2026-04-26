#include <stdio.h>
#include <stdlib.h>

#include "convert_post.h"
#include "cut_dim.h"
#include "calc_coords.h"

static void destroy(Node_t * head);

int main(int argc, char *argv[]) {
  if (argc != 5) exit(EXIT_FAILURE);

  Node_t * tail;
  Node_t * temp;
  int num_nodes;

  Node_t * head = file_to_post(argv[1], &num_nodes, &tail);
  if (!head) return EXIT_FAILURE;

  if (!(post_to_file(argv[2], head))) {
    destroy(head);
    return EXIT_FAILURE;
  }

  temp = add_dim(head);
  if (!temp) {
    destroy(head);
    return EXIT_FAILURE;
  }
  head = temp;

  if (!(dim_to_file(argv[3], head))) {
    destroy(head);
    return EXIT_FAILURE;
  }

  if (!(add_coords(tail, num_nodes))) {
    destroy(head);
    return EXIT_FAILURE;
  }

  if (!(coords_print(argv[4], head))) {
    destroy(head);
    return EXIT_FAILURE;
  }

  destroy(head);

  return EXIT_SUCCESS;
}

static void destroy(Node_t * head) {
  Node_t * cur = head;
  Node_t * temp = NULL;
  while (cur) {
    temp = cur->next;
    free(cur);
    cur = temp;
  }
  return;
}
