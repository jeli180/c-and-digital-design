#include <stdio.h>
#include <stdlib.h>
#include "build.h"

//static void prep_rotate(Tnode ** parent_edge);

static void rotate(Tnode ** parent_edge);

static void write_node(Tnode * node, FILE * fp);

int build_bst (char * filename, Tnode ** root) {
  
  FILE * fp = fopen(filename, "rb");
  if (!fp) return -1;

  char op;
  int key;

  Tnode * cur;
  Tnode ** realloc_temp;

  int path_size = 10;
  int path_idx = 0;
  int delete_idx;
  Tnode ** path = malloc(path_size * sizeof(*path));
  if (!path) {
    fclose(fp);
    return 0;
  }

  while (1) {
    if (!fread(&key, sizeof(int), 1, fp)) break;

    if (!fread(&op, sizeof(char), 1, fp)) {
      free(path);
      fclose(fp);
      return 0;
    }

    cur = *root;
    path_idx = 0;

    //tree empty case
    if (!cur && op == 'i') { //first op shouldn't be delete
      cur = malloc(sizeof(Tnode));
      if (!cur) {
        free(path);
        fclose(fp);
        return 0;
      }
      cur->key = key;
      cur->balance = 0;
      cur->left = NULL;
      cur->right = NULL;

      *root = cur;
    } else if (op == 'i') { //insert case, assume first node valid
      while(cur) {
        path[path_idx] = cur;
        path_idx++;

        if (path_idx == path_size) { //indexed out of bounds, need to realloc
          path_size *= 2;
          realloc_temp = realloc(path, path_size * sizeof(*path));
          if (!realloc_temp) {
            free(path);
            fclose(fp);
            return 0;
          }
          path = realloc_temp;
        }

        if (key <= cur->key) cur = cur->left; //assignment says dup go left
        else cur = cur->right;
      }

      //now cur is on the NULL node that we insert to
      cur = malloc(sizeof(Tnode));
      if (!cur) {
        free(path);
        fclose(fp);
        return 0;
      }
      cur->key = key;
      cur->balance = 0;
      cur->left = NULL;
      cur->right = NULL;

      //attach new node to parent
      if (key <= path[path_idx - 1]->key) path[path_idx - 1]->left = cur;
      else path[path_idx - 1]->right = cur;

      //if cur is its parent's first child, this affects balances
      //parent is in path[path_idx - 1]
      if (!(path[path_idx - 1]->left && path[path_idx - 1]->right)) { //true if new level
        for (int i = path_idx - 1; i >= 0; i--) { //path_idx at least 1
          //change balance of every path[i] until done or balance = 2/-2
          
          //check if coming from left or right
          if (i == path_idx - 1) {
            if (key <= path[i]->key) path[i]->balance++;
            else path[i]->balance--;
          } else {
            if (path[i + 1] == path[i]->left) path[i]->balance++;
            else path[i]->balance--;
          }

          if (path[i]->balance == 0) break; //NEW CHANGES

          //check if this creates invalid balance
          if (path[i]->balance <= -2 || path[i]->balance >= 2) {
            
            if (i == 0) rotate(root);
            else {
              if (path[i - 1]->left == path[i]) rotate(&path[i - 1]->left);
              else rotate(&path[i - 1]->right);
            }
            break;
          }
        }
      }
    } else if (op == 'd') { //delete case, assume first node valid
      while(cur) {
        path[path_idx] = cur;
        path_idx++;

        if (path_idx == path_size) { //indexed out of bounds, need to realloc
          path_size *= 2;
          realloc_temp = realloc(path, path_size * sizeof(*path));
          if (!realloc_temp) {
            free(path);
            fclose(fp);
            return 0;
          }
          path = realloc_temp;
        }

        //key to be deleted found, do all operations then break
        if (key == cur->key) {
          //either cur has 0, 1, or 2 children
          if (cur->left && cur->right) { 
            //2 children, replace with immed pred
            //traversing to immed pred adds to path
            //store path_idx to be deleted
            delete_idx = path_idx - 1;
            
            //go left first
            cur = cur->left;
            path[path_idx] = cur;
            path_idx++;
            if (path_idx == path_size) { //indexed out of bounds, need to realloc
              path_size *= 2;
              realloc_temp = realloc(path, path_size * sizeof(*path));
              if (!realloc_temp) {
                free(path);
                fclose(fp);
                return 0;
              }
              path = realloc_temp;
            }
            
            //then go right until NULL
            while (cur->right) {
              cur = cur->right;
              path[path_idx] = cur;
              path_idx++;
              if (path_idx == path_size) { //indexed out of bounds, need to realloc
                path_size *= 2;
                realloc_temp = realloc(path, path_size * sizeof(*path));
                if (!realloc_temp) {
                  free(path);
                  fclose(fp);
                  return 0;
                }
                path = realloc_temp;
              }
            }

            //cur is now immediate pred
            //2 cases: cur has no children, cur has left child
            //first replace node to be deleted
            path[delete_idx]->key = cur->key;

            //if imm pred is node directly to the left of delete node
            //then handling is difference

            //not immediately to the left
            if (path_idx - 2 > delete_idx) {
              //no children case, delete imm pred
              if (!cur->left) {
                free(cur);
                path[path_idx - 2]->right = NULL; //imm pred parent node
              //left child case
              } else {
                path[path_idx - 2]->right = cur->left;
                free(cur);
              }

              //add 1 to parent balance since deleting a right level
              path[path_idx - 2]->balance++;
            } else { 
              if (!cur->left) {
                free(cur);
                path[path_idx - 2]->left = NULL;
              } else {
                path[path_idx - 2]->left = cur->left;
                free(cur);
              }

              //subtract 1 to parent balance since deleting a left level
              path[path_idx - 2]->balance--;
            }

            //if new path[path_idx - 2]->balance == 0, got rid of a level, change
            //balances in path accordingly
            //if new path[path_idx - 2]->balance == -2 or 2, need to rotate about 
            //path_idx - 2 then change balances in path since still deleted a level
            if (path[path_idx - 2]->balance == 0 || path[path_idx - 2]->balance == -2 || path[path_idx - 2]->balance == 2) {
              
              if (path[path_idx - 2]->balance != 0) { //either 2 or -2
                if (path_idx == 2) rotate(root); //if -2, 2 need to rotate first
                else if (path[path_idx - 3]->left == path[path_idx - 2]) rotate(&path[path_idx - 3]->left);
                else rotate(&path[path_idx - 3]->right);
              }

              //start at path_idx - 3
              for (int i = path_idx - 3; i >= 0; i--) { //path_idx at least 2
                //change balance of every path[i] until done or balance = 2/-2
                
                //check if coming from left or right
                if (path[i + 1] == path[i]->left) path[i]->balance--;
                else path[i]->balance++;

                if (path[i]->balance == 1 || path[i]->balance == -1) break; //NEW CHANGES

                //check if this creates invalid balance
                if (path[i]->balance <= -2 || path[i]->balance >= 2) {
                  if (i == 0) rotate(root);
                  else if (path[i - 1]->left == path[i]) rotate(&path[i - 1]->left);
                  else rotate(&path[i - 1]->right);
                  //after rotate, path[i] balance and everything below is correct
                  //1 level from path[i] is removed, need to update parent balances root hasn't been reached

                  //ONLY CONT IF SUBTREE DECREAASED IN HEIGHT (balance == 0)
                  if (path[i]->balance != 0) break; //NEW
                }
              }
            }
            //tree fully processed for double child case
          } else if (path_idx > 1) { 
            //path_idx - 1 = cur
            if (!cur->right && !cur->left) { //no children case
              //update parent balance here before deleting
              if (path[path_idx - 1] == path[path_idx - 2]->left) {
                path[path_idx - 2]->balance--;
                path[path_idx - 2]->left = NULL;
              } else {
                path[path_idx - 2]->balance++;
                path[path_idx - 2]->right = NULL;
              }
              free(cur);
            } else if (cur->right) { //single right child
              if (path[path_idx - 1] == path[path_idx - 2]->left) {
                path[path_idx - 2]->balance--;
                path[path_idx - 2]->left = cur->right;
              } else {
                path[path_idx - 2]->balance++;
                path[path_idx - 2]->right = cur->right;
              }
              free(cur);
            } else if (cur->left) { //single left child
              if (path[path_idx - 1] == path[path_idx - 2]->left) {
                path[path_idx - 2]->balance--;
                path[path_idx - 2]->left = cur->left;
              } else {
                path[path_idx - 2]->balance++;
                path[path_idx - 2]->right = cur->left;
              }
              free(cur);
            }


            for (int i = path_idx - 2; i >= 0; i--) { //path_idx at least 1
              //change balance of every path[i] until done or balance = 2/-2
              
              //check if coming from left or right, path_idx - 2 already done
              if (i != path_idx - 2) {
                if (path[i + 1] == path[i]->left) path[i]->balance--;
                else path[i]->balance++;
              }

              if (path[i]->balance == 1 || path[i]->balance == -1) break; //NEW CHANGES

              //check if this creates invalid balance
              if (path[i]->balance <= -2 || path[i]->balance >= 2) {
                if (i == 0) rotate(root);
                else if (path[i - 1]->left == path[i]) rotate(&path[i - 1]->left);
                else rotate(&path[i - 1]->right);
                //after rotate, path[i] balance and everything below is correct
                //1 level from path[i] is removed, need to update parent balances root hasn't been reached
                
                //ONLY CONT IF SUBTREE DECREAASED IN HEIGHT (balance == 0)
                if (path[i]->balance != 0) break; //NEW
              }
            }
          } else { //edge case where delete node is root and has 1 or 0 children
            if (!cur->right && !cur->left) { //no children case
              *root = NULL;
              free(cur);
            } else if (cur->right) { //single right child
              *root = cur->right;
              free(cur);
            } else if (cur->left) { //single left child
              *root = cur->left;
              free(cur);
            }
          }
          break;
        }
        //need to walk if cur isn't the node to be deleted
        if (key < cur->key) cur = cur->left;
        else cur = cur->right;
      }
    } else {
      free(path);
      fclose(fp);
      return 0;
    }
  }

  free(path);
  fclose(fp);
  return 1;
}

int print_preorder_bst(char * filename, Tnode * root) {
  FILE * fp = fopen(filename, "wb");
  if (!fp) return 0;

  if (!root) {
    fclose(fp);
    return 0;
  }

  int temp_key = root->key;
  fwrite(&temp_key, sizeof(int), 1, fp);

  char children = 0;
  if (root->left && root->right) children = 3;
  else if (root->left) children = 2;
  else if (root->right) children = 1;
  fwrite(&children, sizeof(char), 1, fp);

  write_node(root->left, fp);
  write_node(root->right, fp);

  fclose(fp);
  return 1;
}

static void write_node(Tnode * node, FILE * fp) {
  if (!fp || !node) return;

  int temp_key = node->key;
  fwrite(&temp_key, sizeof(int), 1, fp);

  char children = 0;
  if (node->left && node->right) children = 3;
  else if (node->left) children = 2;
  else if (node->right) children = 1;
  fwrite(&children, sizeof(char), 1, fp);

  write_node(node->left, fp);
  write_node(node->right, fp);

}

static void rotate(Tnode **edge) {
    if (!edge || !*edge) return;

    Tnode *a = *edge;

    // left heavy
    if (a->balance == 2) {
        Tnode *b = a->left;
        if (!b) return;

        // LL case, or deletion case where child balance is 0
        if (b->balance >= 0) {
            a->left = b->right;
            b->right = a;

            if (b->balance == 0) {
                // deletion-only case
                a->balance = 1;
                b->balance = -1;
            } else {
                // b->balance == 1
                a->balance = 0;
                b->balance = 0;
            }

            *edge = b;
            return;
        }

        // LR case
        Tnode *c = b->right;
        if (!c) return;

        int cb = c->balance;

        b->right = c->left;
        a->left  = c->right;
        c->left  = b;
        c->right = a;

        if (cb == 1) {
            a->balance = -1;
            b->balance = 0;
        } else if (cb == 0) {
            a->balance = 0;
            b->balance = 0;
        } else { // cb == -1
            a->balance = 0;
            b->balance = 1;
        }

        c->balance = 0;
        *edge = c;
        return;
    }

    // right heavy
    if (a->balance == -2) {
        Tnode *b = a->right;
        if (!b) return;

        // RR case, or deletion case where child balance is 0
        if (b->balance <= 0) {
            a->right = b->left;
            b->left = a;

            if (b->balance == 0) {
                // deletion-only case
                a->balance = -1;
                b->balance = 1;
            } else {
                // b->balance == -1
                a->balance = 0;
                b->balance = 0;
            }

            *edge = b;
            return;
        }

        // RL case
        Tnode *c = b->left;
        if (!c) return;

        int cb = c->balance;

        b->left  = c->right;
        a->right = c->left;
        c->right = b;
        c->left  = a;

        if (cb == 1) {
            a->balance = 0;
            b->balance = -1;
        } else if (cb == 0) {
            a->balance = 0;
            b->balance = 0;
        } else { // cb == -1
            a->balance = 1;
            b->balance = 0;
        }

        c->balance = 0;
        *edge = c;
        return;
    }
}

// static void prep_rotate(Tnode ** parent_edge) {
//   //given node is guaranteed to have 1 or -1 balance
//   //need to flip it without causing invalid balance

//   if (!parent_edge || !*parent_edge) return;

//   Tnode * axis = *parent_edge;
//   Tnode * new_axis;

//   if (axis->balance == -1) { //need to rotate left
//     new_axis = axis->right;
//     //check recursion case
//     if (axis->right->balance == 1) {
//       axis->right = new_axis->left;
//       new_axis->left = axis;

//       new_axis->balance = 2;
//       axis->balance = 0;
//     } else if (axis->right->balance == 0) {
//       axis->right = new_axis->left;
//       new_axis->left = axis;

//       //update balance

//       new_axis->balance = 1;
//       axis->balance = 0;
//     } else if (axis->right->balance == -1) {
//       axis->right = new_axis->left;
//       new_axis->left = axis;

//       //update balance

//       new_axis->balance = 1;
//       axis->balance = 1;
//     }
//   } else if (axis->balance == 1) { //rotate right
//     new_axis = axis->left;

//     if (axis->left->balance == -1) {
//       axis->left = new_axis->right;
//       new_axis->right = axis;

//       new_axis->balance = -2;
//       axis->balance = 0;
//     } else if (axis->left->balance == 0) {
//       axis->left = new_axis->right;
//       new_axis->right = axis;

//       new_axis->balance = -1;
//       axis->balance = 0;
//     } else if (axis->left->balance == 1) {
//       axis->left = new_axis->right;
//       new_axis->right = axis;

//       new_axis->balance = -1;
//       axis->balance = -1;
//     }
//   } else return;
//   *parent_edge = new_axis;
// }

// static void rotate(Tnode ** parent_edge) {
//   //check if right/left case
//   //call prep func if so
//   //then rotate normally and set new balances to 0

//   if (!parent_edge || !*parent_edge) return;

//   Tnode * axis = *parent_edge;
//   Tnode * new_axis;

//   //be consistent for NULL nodes
//   if (axis->balance == -2) { //need to rotate left
//     new_axis = axis->right;

//     if (axis->right->balance == 1) { //LR case, need to call helper
//       prep_rotate(&axis->right);
//       new_axis = axis->right;
//       //im pretty sure this could only result in axis->right->balance == -1 but will do both cases
//     }

//     if (axis->right->balance == 0) {
//       axis->right = new_axis->left;
//       new_axis->left = axis;

//       //update balance

//       new_axis->balance = 1;
//       axis->balance = -1;
//     } else if (axis->right->balance == -1) {
//       axis->right = new_axis->left;
//       new_axis->left = axis;

//       //update balance

//       new_axis->balance = 0;
//       axis->balance = 0;
//     } else if (axis->right->balance == -2) {
//       axis->right = new_axis->left;
//       new_axis->left = axis;

//       new_axis->balance = 0;
//       axis->balance = 1;
//     }
//   } else if (axis->balance == 2) { //need to rotate right
//     new_axis = axis->left;
//     if (axis->left->balance == -1) { //RL case, need to call helper
//       prep_rotate(&axis->left);
//       new_axis = axis->left;
//     }

//     if (axis->left->balance == 0) {
//       axis->left = new_axis->right;
//       new_axis->right = axis;

//       //update balance

//       new_axis->balance = -1;
//       axis->balance = 1;
//     } else if (axis->left->balance == 1) {
//       axis->left = new_axis->right;
//       new_axis->right = axis;

//       //update balance

//       new_axis->balance = 0;
//       axis->balance = 0;
//     } else if (axis->left->balance == 2) {
//       axis->left = new_axis->right;
//       new_axis->right = axis;

//       new_axis->balance = 0;
//       axis->balance = -1;
//     }
//   } else return;

//   *parent_edge = new_axis;
// }