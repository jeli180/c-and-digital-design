#include <stdio.h>
#include <stdlib.h>

#include"shell_array.h"
#include "sequence.h"

long *Array_Load_From_File(char *filename, int *size) {
  //assign size to num ints in array
  //return the array of ints
  //if file empty array of size 0 returned
  //and size = 0
  //return NULL only if malloc or fopen fails

  //====
  *size = 0;

  FILE * fp = fopen(filename, "rb");
  if (!fp) return NULL;

  long * array = malloc(4 * sizeof(long)); //arbitrary starting size
  if (!array) {
    fclose(fp);
    return NULL;
  }

  int arr_cap = 4;
  long *tmp;

  while (fread(&array[*size], sizeof(long), 1, fp)) {
    (*size)++;
    if (*size == arr_cap) {
      arr_cap = arr_cap * 2;
      tmp = realloc(array, sizeof(long) * arr_cap);
      if (!tmp) {
        free(array); 
        fclose(fp);
        return NULL;
      }
      array = tmp;
    }
  }

  fclose(fp);

  if (*size) { //file not empty
    tmp = realloc(array, sizeof(long) * (*size));
    if (!tmp) {
      free(array); 
      return NULL;
    }

    array = tmp;

    return array;

  } else { //file empty
    free(array);
    return malloc(0);
  }
}

int Array_Save_To_File(char *filename, long *array, int size) {
  //return val is num integers successfully saved to file
  //if array NULL or file cant be opened, return -1

  if (!array) {return -1;}

  FILE * fp = fopen(filename, "wb");
  if (!fp) {return -1;}

  int idx = 0;

  while ((idx < size) && fwrite(&array[idx], sizeof(long), 1, fp)) {
    idx++;
  }

  fclose(fp);
  return idx;
}

void Array_Shellsort(long *array, int size, long *n_comp) {
  int seq_size;
  long * seq = Generate_2p3q_Seq(size, &seq_size); //get sequence of sort numbers
  int comp_idx;
  long temp;
  long gap;

  *n_comp = 0;

  //seq returns NULL -> do normal insertion sort          
  if (!seq) {
    //normal insertion sort
    for (int i = 1; i < size; i++) {
      comp_idx = i;
      while (comp_idx != 0) {
        (*n_comp)++; 
        if (array[comp_idx] < array[comp_idx - 1]) {
            temp = array[comp_idx];
            array[comp_idx] = array[comp_idx - 1];
            array[comp_idx - 1] = temp;
            comp_idx--;
        } else {
            break;
        }
      }
    }
  } else {
    //ksort loop until 1 pass
    for (int seq_idx = seq_size - 1; seq_idx >= 0; seq_idx--) {
      gap = seq[seq_idx];
      for (int i = gap; i < size; i++) {
        comp_idx = i;
        while (comp_idx >= gap) {
          (*n_comp)++; 
          if (array[comp_idx] < array[comp_idx - gap]) {
              temp = array[comp_idx];
              array[comp_idx] = array[comp_idx - gap];
              array[comp_idx - gap] = temp;
              comp_idx -= gap;
          } else {
              break;
          }
        }
      }
    }
  }
  free(seq);
}