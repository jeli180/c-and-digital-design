#include "tiling.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// provided functions
char **allocate_2d_array(int n);
bool save_tiling_solution(char *filename, TilingSolution *ts);

// functions you have to write
void generate_tiling_sol(TilingSolution *ts);
void free_grid(char **array, int len);

// recommended helper functions
void set_quad(char **array, int key, int quad, int row, int col);
int find4(int row, int col, int four_row, int four_col);
int find_row(int quad, int len, int row);
int find_col(int quad, int len, int row);

// what other parameters do you need? How do you track coordinates?
void generate_tiling_sol_helper(TilingSolution *ts, int len, int detect4, int origin_row, int origin_col, int keyIDX, int key[], int quad);

char **allocate_2d_array(int n) {
  char **to_return = calloc(n, sizeof(char *));
  if (to_return == NULL) {
    return NULL;
  }

  for (int i = 0; i < n; i++) {
    to_return[i] =
        calloc(n + 1, sizeof(char)); // extra location for null character

    if (to_return[i] == NULL) {
      free_grid(to_return, i);
    }
  }

  return to_return;
}

bool save_tiling_solution(char *filename, TilingSolution *ts) {
  FILE *output = fopen(filename, "w");
  if (output == NULL) {
    return false;
  }

  fprintf(output, "%d\n%d,%d\n", ts->floor_len, ts->four_loc.row,
          ts->four_loc.col);
  for (int i = 0; i < ts->floor_len; i++) {
    fprintf(output, "%s\n", ts->floor_config[i]);
  }

  fclose(output);
  return true;
}

void generate_tiling_sol(TilingSolution *ts) {
  ts->floor_config = allocate_2d_array(ts->floor_len);
  if (ts->floor_config == NULL) {
    return;
  }
  if (ts -> four_loc.row < 0 || ts -> four_loc.row >= ts -> floor_len || ts -> four_loc.col < 0 || ts -> four_loc.col >= ts -> floor_len) {
    return;
  }


  //find k
  int k = 0;
  int x = ts -> floor_len;
  while (x > 1) {
    x = x / 2;
    k++;
  }

  ts -> floor_config[ts -> four_loc.row][ts -> four_loc.col] = '4';
  int * key = calloc(k - 1, sizeof(int));
  for (int i = 0; i < k - 1; i++){
    key[i] = 0;
  }

  //pass origin
  generate_tiling_sol_helper(ts, ts -> floor_len, 1, ts -> floor_len / 2, ts -> floor_len / 2, -1, key, 4); // add your other arguments to this call
  free(key);
}

void generate_tiling_sol_helper(TilingSolution *ts, int len, int detect4, int origin_row, int origin_col, int keyIDX, int * key, int quad) {
  if (len == 1) {return;}
  //fill in 4 square
  if (len == 2 && detect4) {
    if (ts -> four_loc.row == origin_row) {
      if (ts -> four_loc.col == origin_col) { //on origin
        ts -> floor_config[origin_row][origin_col - 1] = '3';
        ts -> floor_config[origin_row - 1][origin_col] = '3';
        ts -> floor_config[origin_row - 1][origin_col - 1] = '3';
      } else { // one to the left
        ts -> floor_config[origin_row][origin_col] = '2';
        ts -> floor_config[origin_row - 1][origin_col] = '2';
        ts -> floor_config[origin_row - 1][origin_col - 1] = '2';
      } 
    } else {
      if (ts -> four_loc.col == origin_col) { //above
        ts -> floor_config[origin_row - 1][origin_col - 1] = '1';
        ts -> floor_config[origin_row][origin_col] = '1';
        ts -> floor_config[origin_row][origin_col - 1] = '1';
      } else { //diag
        ts -> floor_config[origin_row - 1][origin_col] = '0';
        ts -> floor_config[origin_row][origin_col] = '0';
        ts -> floor_config[origin_row][origin_col - 1] = '0';
      }
    }
    return;
  } else if (len == 2) {
    set_quad(ts -> floor_config, key[keyIDX], quad, origin_row, origin_col);
    return;
  }

  //if 4
  if (detect4) {
    int loc4 = find4(origin_row, origin_col, ts -> four_loc.row, ts -> four_loc.col);
    int surr;
    switch (loc4) {
      case 0: surr = 3;
              break;
      case 1: surr = 2;
              break;
      case 2: surr = 1;
              break;
      case 3: surr = 0;
              break;
    }
    key[keyIDX + 1] = surr; 
    for (int i = 0; i < 4; i++) {
      if (i == loc4) {
        generate_tiling_sol_helper(ts, len / 2, 1, find_row(i, len, origin_row), find_col(i, len, origin_col), keyIDX, key, 4);
        key[keyIDX + 1] = surr; 
      } else { 
        generate_tiling_sol_helper(ts, len / 2, 0, find_row(i, len, origin_row), find_col(i, len, origin_col), keyIDX + 1, key, i);
      }
    } 
  } else {
    int diag;
    switch (quad) {
      case 0: diag = 3;
              break;
      case 1: diag = 2;
              break;
      case 2: diag = 1;
              break;
      case 3: diag = 0;
              break;
    }
    key[keyIDX + 1] = quad;
    for (int i = 0; i < 4; i++) {
      if (diag == i) {
        generate_tiling_sol_helper(ts, len / 2, 0, find_row(i, len, origin_row), find_col(i, len, origin_col), keyIDX, key, quad);
        key[keyIDX + 1] = quad;
      } else {
        generate_tiling_sol_helper(ts, len / 2, 0, find_row(i, len, origin_row), find_col(i, len, origin_col), keyIDX + 1, key, i);
      }
    }
  }
  return;

}

void set_quad(char **array, int key, int quad, int row, int col) {
  //fill in 4 blocks
  switch (quad) {
    case 0: array[row][col] = '0';
            array[row][col - 1] = '0';
            array[row - 1][col - 1] = '0' + key;
            array[row - 1][col] = '0';
            break;
    case 1: array[row][col] = '1';
            array[row][col - 1] = '1';
            array[row - 1][col - 1] = '1';
            array[row - 1][col] = '0' + key;
            break;
    case 2: array[row][col] = '2';
            array[row][col - 1] = '0' + key;
            array[row - 1][col - 1] = '2';
            array[row - 1][col] = '2';
            break;
    case 3: array[row][col] = '0' + key;
            array[row][col - 1] = '3';
            array[row - 1][col - 1] = '3';
            array[row - 1][col] = '3';
            break;
  }
}


int find4(int row, int col, int four_row, int four_col) {
  //return quadrant of 4
  if (four_row < row) {
    if (four_col < col) { return 3; } 
    else { return 2; }
  } else {
    if (four_col < col) { return 1; }
    else { return 0; }
  }
}

int find_row(int quad, int len, int row) {
  if (quad == 3 || quad == 2) { return row - len / 4;}
  else { return row + len / 4;}
}

int find_col(int quad, int len, int col){
  if (quad == 3 || quad == 1) { return col - len / 4;}
  else { return col + len / 4;}
}

void free_grid(char **array, int len) {
  // go through each position in the array and free it
  // don't forget to free the entire array at the end!
  for (int i = 0; i < len; i++) {
    free(array[i]);
  }
  free(array);
}
