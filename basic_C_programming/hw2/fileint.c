/* PLEASE EDIT THIS FILE */

#include "fileint.h"

#include <stdbool.h>
#include <stdio.h>

bool addFile(char *filename, int *sum) {
  FILE *fp;
  fp = fopen(filename, "r");

  if (fp == NULL) {
    return false;
  }

  *sum = 0;
  int val;
  while ((fscanf(fp, "%d", &val)) == 1) {
    *sum += val;
  }
  
  fclose(fp);
  return true;
}

bool writeSum(char *filename, int sum) {
  FILE *fp;
  fp = fopen(filename, "w");

  if (fp == NULL) {
    return false;
  }

  fprintf(fp, "%d\n", sum);

  fclose(fp);
  return true;
}
