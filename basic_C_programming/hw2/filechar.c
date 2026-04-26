/* PLEASE EDIT THIS FILE */

#include "filechar.h"

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>

/* BEGIN STUDENT ANSWER HELPER FUNCTIONS */

static inline int char_to_index(char character) {
  // turn both [a-z] and [A-Z] into the index used to increment their spots in
  // the array.
  int lower = tolower((unsigned char)character);
  return (lower - 'a');
}

static inline char index_to_char(int index) {
  // turn the index into [a-z] or ' '
  return (index + 'a');
}

/* END STUDENT ANSWER HELPER FUNCTIONS */

bool countChar(char *filename, int counts[][ALPHABET_SIZE_W_SPACE]) {

  int c;
  int state = 0;
  int idx;
  FILE *fp;
  fp = fopen(filename, "r");

  if (fp == NULL) {
    return false;
  }

  while ((c = fgetc(fp)) != EOF) {
    if (isalpha((unsigned char)c)) {
      if (state) {
        counts[idx][char_to_index(c)] ++;
        state = 0;
      } else {
        idx = char_to_index(c);
        state = 1;
      }
    }
  }

  if (state) {
    counts[idx][26]++;
  }

  fclose(fp);
  return true;
}

void printCounts(int counts[][ALPHABET_SIZE_W_SPACE]) {

  char char1;
  char char2;
  
  for (int idx1 = 0; idx1 < ALPHABET_SIZE; idx1++) {
    for (int idx2 = 0; idx2 < ALPHABET_SIZE_W_SPACE; idx2++){
      if (counts[idx1][idx2]) {
        char1 = index_to_char(idx1);
        char2 = index_to_char(idx2);
        if (idx2 == 26) {
          printf ("%d, %d, %c , %d\n", idx1, idx2, char1, counts[idx1][idx2]);
        } else {
          printf ("%d, %d, %c%c, %d\n", idx1, idx2, char1, char2, counts[idx1][idx2]);
        }
      }
    }
  }
}

