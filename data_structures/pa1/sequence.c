#include "sequence.h"
#include <stdio.h>
#include <stdlib.h>

long *Generate_2p3q_Seq(int n, int *seq_size) {
  *seq_size = 0;
  int targ2 = 0;
  int targ3 = 0;

  if (n == 0 || n == 1) {
    return malloc(0);
  }

  long * seq = malloc(n * sizeof(long)); //approx allocate
  if (!seq) {
    return NULL;
  }

  (*seq_size)++;
  seq[0] = 1;

  while (2 * seq[targ2] < n || 3 * seq[targ3] < n) {
    if (2 * seq[targ2] < 3 * seq[targ3]) {
      seq[*seq_size] = 2 * seq[targ2];
      targ2++;
      (*seq_size)++;
    } else if (2 * seq[targ2] > 3 * seq[targ3]) {
      seq[*seq_size] = 3 * seq[targ3];
      targ3++;
      (*seq_size)++;
    } else { //they are equal
      seq[*seq_size] = 2 * seq[targ2];
      targ2++;
      targ3++;
      (*seq_size)++;
    }
  } 

  long *shrunk = realloc(seq, (*seq_size) * sizeof(long));
  if (shrunk) seq = shrunk;

  return seq;
}