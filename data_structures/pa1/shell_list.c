#include "sequence.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "shell_list.h"

Node *List_Load_From_File(char *filename, int *status) {
  //return head address
  //return empty list (NULL) if cant open file or cant allocate mem, status = -1
  //status = 0 if function valid
  //init status to 0
  //if cant allocate mid linked list, call destroy function to free everything before

  *status = 0;
  FILE * fp = fopen(filename, "rb");
  if (!fp) {
    *status = -1;
    return NULL;
  }

  //create head
  Node * head = malloc(sizeof(Node));
  if (!head) {
    *status = -1;
    fclose(fp);
    return NULL;
  }
  head->next = NULL;

  long temp;
  Node * cur;

  if (fread(&temp, sizeof(long), 1, fp)) {
    head->value = temp;
    cur = head;
  } else {
    free(head);
    fclose(fp);
    return NULL;
  }


  while(fread(&temp, sizeof(long), 1, fp)) {
    cur->next = malloc(sizeof(Node));
    if (!cur->next) {
      *status = -1;
      fclose(fp);
      return NULL;
    }
    cur = cur->next;
    cur->value = temp;
  }

  //finish list
  cur->next = NULL;

  fclose(fp);
  return(head);
}

int List_Save_To_File(char *filename, Node *list) {
  //return num integers successfully written to file
  //if output file cant be opened, return -1
  //dont free list

  FILE * fp = fopen(filename, "wb");
  if (!fp) {return -1;}

  Node * cur = list;
  int num_stored = 0;

  while (cur) {
    if (fwrite(&cur->value, sizeof(long), 1, fp)) {
      num_stored++;
      cur = cur->next;
    } else {
      break;
    }
  }

  fclose(fp);
  return (num_stored);
}

Node *List_Shellsort(Node *list, long *n_comp) {
  //if gen sequence returns NULL, use normal insertion/bubble sort
  //init n_comp
  *n_comp = 0;
  if (!list) {return NULL;}
  Node * head = list;

  //find length to call seq gen
  int length = 0;
  Node * cur1 = head;
  Node * cur2;
  while (cur1) {
    length++;
    cur1 = cur1->next;
  }
  cur1 = head;
  if (length > 1) {
    cur2 = cur1->next;
  } else {
    return (head);
  }

  int seq_length;
  long * seq = Generate_2p3q_Seq(length, &seq_length);
  Node * prev1;
  Node * prev2;
  bool sorted = false;

  if (seq) {
    for (int seq_idx = seq_length - 1; seq_idx >= 0; seq_idx--) { //loop backwards through seq
      for (int pass_num = 1; pass_num <= (length / seq[seq_idx] - 1 + (length % seq[seq_idx] != 0)); pass_num++) {
        //set pointers to start of list when pass starts
        sorted = true;
        cur1 = head;
        cur2 = head;

        //set cur2
        for (int i = 0; i < seq[seq_idx] - 1; i++) { 
          //loop to the Node before actual cur2
          if (cur2->next) {
            cur2 = cur2->next;
          } else {
            break;
          }
        }
        prev2 = cur2;
        cur2 = cur2->next; //now cur2 is at right position

        //initial comp
        (*n_comp)++;
        if (cur1->value > cur2->value) {
          sorted = false;
          //swaps
          prev2->next = cur1;
          prev1 = cur1->next; //store
          cur1->next = cur2->next;
          cur2->next = prev1;

          //setup
          head = cur2;
          prev1 = cur2;
          prev2 = cur1;
          cur2 = cur1->next;
          cur1 = prev1->next;
        } else {
          prev1 = cur1;
          cur1 = cur1->next;
          prev2 = cur2;
          cur2 = cur2->next;
        }

        for (int shift_num = 0; shift_num < length - pass_num * seq[seq_idx] - 1; shift_num++) {
          //compare
          (*n_comp)++;
          if (cur1->value > cur2->value) {
            sorted = false;
            prev2->next = cur1;
            prev1->next = cur2;
            prev2 = cur1->next; //store
            cur1->next = cur2->next;
            cur2->next = prev2;

            //setup
            prev1 = cur2;
            prev2 = cur1;
            cur1 = cur2->next;
            cur2 = prev2->next;
          } else {
            prev1 = cur1;
            cur1 = cur1->next;
            prev2 = cur2;
            cur2 = cur2->next;
          }
        }
        if (sorted) {break;}
      }
    }
  } else { //use normal bubble sort
    for (int pass_num = 0; pass_num < length - 1; pass_num++) {
      sorted = true;
      cur1 = head;
      cur2 = cur1->next;
      
      //do first comp
      (*n_comp)++;
      if (cur1->value > cur2->value) { //cur2 now behind cur1
        sorted = false;
        cur1->next = cur2->next;
        cur2->next = cur1;
        //set correct prev and set up for loop
        head = cur2; //update head
        prev1 = cur2;
        cur2 = cur1->next;
        //cur1 already in correct position
      } else {
        prev1 = cur1;
        cur1 = cur2;
        cur2 = cur2->next;
      } 

      for (int swap_num = 0; swap_num < length - pass_num - 2; swap_num++) {
        (*n_comp)++;
        if (cur1->value > cur2->value) { //swap nexts
          sorted = false;
          //swaps
          prev1->next = cur2;
          cur1->next = cur2->next;
          cur2->next = cur1;
          //set next curs
          prev1 = cur2;
          cur2 = cur1->next;
          //cur1 already in correct position
        } else {
          prev1 = cur1;
          cur1 = cur2;
          cur2 = cur2->next;
        }
      }
      if (sorted) {break;}
    }
  }
  free(seq);
  return head;
}