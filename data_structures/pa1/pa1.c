#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "sequence.h"
#include "shell_array.h"
#include "shell_list.h"

static void destroy_ll(Node * head);

int main(int argc, char *argv[]) {
  if (argc != 4) {
    exit(EXIT_FAILURE);
  }

  char *mode = argv[1];
  char *in = argv[2];
  char *out = argv[3];

  if (strcmp(mode, "-a") == 0) {
    int size = 0;
    long *arr = Array_Load_From_File(in, &size);
    if (arr == NULL) {
      exit(EXIT_FAILURE);
    }

    /*print inputs
    for (int i = 0; i < size; i++) {
      printf("%ld\n", arr[i]);
    }
    */

    long n_comp = 0;
    Array_Shellsort(arr, size, &n_comp);

    if (Array_Save_To_File(out, arr, size) < 0) {
      free(arr);
      exit(EXIT_FAILURE);
    }
    
    /*check outputs are correct
    printf("OUTPUTS++++++++");
    for (int i = 0; i < size; i++) {
      printf("%ld\n", arr[i]);
    }
    */

    printf("%ld\n", n_comp);
    free(arr);
    return EXIT_SUCCESS;
  }

  if (strcmp(mode, "-l") == 0) {
    int status = 0;
    Node *head = List_Load_From_File(in, &status);
    if (status == -1) {
      if (head) {
        destroy_ll(head);
      }
      exit(EXIT_FAILURE);
    }

    /*test
    Node * start = head;
    while (start) {
      printf("%ld\n", start->value);
      start = start->next;
    }
      */

    long n_comp = 0;
    head = List_Shellsort(head, &n_comp);

    if (List_Save_To_File(out, head) < 0) {
      if (head) {
        destroy_ll(head);
      }
      exit(EXIT_FAILURE);
    }

    /*test
    start = head;
    printf("OUTPUTS++++++++++++++++++\n");
    while (start) {
      printf("%ld\n", start->value);
      start = start->next;
    }
    */

    printf("%ld\n", n_comp);
    if (head) {
      destroy_ll(head);
    }
    return EXIT_SUCCESS;
  }

  // invalid mode
  return EXIT_FAILURE;
}

static void destroy_ll(Node * head) {
  //list is head of the list
  Node * cur = head;
  Node * nextl;

  while (cur) {
    nextl = cur->next;
    free(cur);
    cur = nextl;
  }
}
