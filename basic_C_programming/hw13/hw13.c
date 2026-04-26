#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hw13.h"

// Optional helper: used only if main.c calls it
void print_maze(char** maze, int num_row, int num_col)
{
    for (int i = 0; i < num_row; i++) {
        for (int j = 0; j < num_col; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

// ================== maze_input ==================

char** maze_input(char* filename, int* num_row, int* num_col)
{
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    // first line: "rows,cols" (no spaces)
    if (fscanf(fp, "%d,%d", num_row, num_col) != 2) {
        fclose(fp);
        return NULL;
    }

    // allocate 2D char array: maze[num_row][num_col]
    char **grid = malloc(sizeof(*grid) * (*num_row));
    if (grid == NULL) {
        fclose(fp);
        return NULL;
    }

    for (int i = 0; i < *num_row; i++) {
        grid[i] = malloc(sizeof(char) * (*num_col));
        if (grid[i] == NULL) {
            for (int k = 0; k < i; k++) {
                free(grid[k]);
            }
            free(grid);
            fclose(fp);
            return NULL;
        }
    }

    // read exactly num_row * num_col characters,
    // skipping whitespace: '\n', '\r', ' ', '\t'
    int ch;
    for (int row = 0; row < *num_row; row++) {
        for (int col = 0; col < *num_col; col++) {
            do {
                ch = fgetc(fp);
                if (ch == EOF) {
                    // unexpected EOF; cleanup and fail
                    for (int r = 0; r < *num_row; r++) {
                        free(grid[r]);
                    }
                    free(grid);
                    fclose(fp);
                    return NULL;
                }
            } while (ch == '\n' || ch == '\r' || ch == ' ' || ch == '\t');

            grid[row][col] = (char)ch;
        }
    }

    fclose(fp);
    return grid;
}

// ================== Queue helpers (BFS) ==================
// linkedList in hw13.h has only a head pointer.

static node* construct_node(coordinate c, int step)
{
    node *rtn_node = malloc(sizeof(node));
    if (rtn_node == NULL) {
        // For this homework, if malloc fails we just exit.
        exit(1);
    }
    rtn_node->step = step;
    rtn_node->value = c;
    rtn_node->next = NULL;
    return rtn_node;
}

// Enqueue at tail by walking from head (since only head exists)
static void enqueue(linkedList *list, coordinate c, int step)
{
    node *new_node = construct_node(c, step);

    if (list->head == NULL) {
        list->head = new_node;
    } else {
        node *cur = list->head;
        while (cur->next != NULL) {
            cur = cur->next;
        }
        cur->next = new_node;
    }
}

// Dequeue from head, returning a copy by value
static node dequeue(linkedList *list)
{
    node result;
    result.step = 0;
    result.value.x = -1;
    result.value.y = -1;
    result.next = NULL;

    if (list->head == NULL) {
        return result; // caller shouldn't dequeue empty queue
    }

    node *first = list->head;
    result = *first;           // copy contents out
    list->head = first->next;  // move head
    free(first);               // free old head

    return result;
}

static void clear_queue(linkedList *list)
{
    while (list->head != NULL) {
        node *tmp = list->head;
        list->head = list->head->next;
        free(tmp);
    }
}

// ================== maze_output (BFS shortest path) ==================

void maze_output(char** maze, int num_row, int num_col)
{
    coordinate start, end;
    int found_start = 0;
    int found_end = 0;

    // Find S and E
    for (int y = 0; y < num_row; y++) {
        for (int x = 0; x < num_col; x++) {
            if (maze[y][x] == 'S') {
                start.x = x;
                start.y = y;
                found_start = 1;
            } else if (maze[y][x] == 'E') {
                end.x = x;
                end.y = y;
                found_end = 1;
            }
        }
    }

    if (!found_start || !found_end) {
        printf("No Solution\n");
        return;
    }

    // Allocate visited[y][x]
    int **visited = malloc(num_row * sizeof(*visited));
    if (visited == NULL) {
        printf("No Solution\n");
        return;
    }
    for (int y = 0; y < num_row; y++) {
        visited[y] = calloc(num_col, sizeof(**visited)); // zero-initialized
        if (visited[y] == NULL) {
            for (int k = 0; k < y; k++) {
                free(visited[k]);
            }
            free(visited);
            printf("No Solution\n");
            return;
        }
    }

    // Allocate parent[y][x]
    coordinate **parent = malloc(num_row * sizeof(*parent));
    if (parent == NULL) {
        for (int y = 0; y < num_row; y++) {
            free(visited[y]);
        }
        free(visited);
        printf("No Solution\n");
        return;
    }
    for (int y = 0; y < num_row; y++) {
        parent[y] = malloc(num_col * sizeof(**parent));
        if (parent[y] == NULL) {
            for (int k = 0; k < y; k++) {
                free(parent[k]);
            }
            free(parent);
            for (int k = 0; k < num_row; k++) {
                free(visited[k]);
            }
            free(visited);
            printf("No Solution\n");
            return;
        }
        for (int x = 0; x < num_col; x++) {
            parent[y][x].x = -1;
            parent[y][x].y = -1;
        }
    }

    // BFS queue
    linkedList q;
    q.head = NULL;

    visited[start.y][start.x] = 1;
    parent[start.y][start.x].x = -1;
    parent[start.y][start.x].y = -1;

    enqueue(&q, start, 0); // step = 0 at start

    int found = 0;
    int shortest_len = -1;

    // BFS loop
    while (q.head != NULL) {
        node cur = dequeue(&q);
        int x = cur.value.x;
        int y = cur.value.y;
        int step = cur.step;

        if (x == end.x && y == end.y) {
            found = 1;
            shortest_len = step;
            break;
        }

        // neighbors: up, down, left, right
        const int dx[4] = { 0,  0, -1, 1 };
        const int dy[4] = { -1, 1,  0, 0 };

        for (int k = 0; k < 4; k++) {
            int nx = x + dx[k];
            int ny = y + dy[k];

            // bounds
            if (nx < 0 || nx >= num_col || ny < 0 || ny >= num_row) {
                continue;
            }

            // walls
            if (maze[ny][nx] == '#') {
                continue;
            }

            // already visited
            if (visited[ny][nx]) {
                continue;
            }

            visited[ny][nx] = 1;
            parent[ny][nx].x = x;
            parent[ny][nx].y = y;

            coordinate next_c;
            next_c.x = nx;
            next_c.y = ny;
            enqueue(&q, next_c, step + 1);
        }
    }

    clear_queue(&q);

    if (!found) {
        printf("No Solution\n");
        for (int y = 0; y < num_row; y++) {
            free(parent[y]);
            free(visited[y]);
        }
        free(parent);
        free(visited);
        return;
    }

    // Reconstruct path from end back to start
    coordinate *path = malloc((shortest_len + 1) * sizeof(*path));
    if (path == NULL) {
        for (int y = 0; y < num_row; y++) {
            free(parent[y]);
            free(visited[y]);
        }
        free(parent);
        free(visited);
        printf("No Solution\n");
        return;
    }

    int idx = shortest_len;
    coordinate cur;
    cur.x = end.x;
    cur.y = end.y;

    while (idx >= 0 && cur.x != -1 && cur.y != -1) {
        path[idx] = cur;
        coordinate p = parent[cur.y][cur.x];
        cur = p;
        idx--;
    }

    // Output: steps, then coordinates from S to E inclusive
    printf("%d\n", shortest_len);
    for (int i = 0; i <= shortest_len; i++) {
        printf("%d,%d\n", path[i].x, path[i].y);
    }

    // free allocations
    free(path);
    for (int y = 0; y < num_row; y++) {
        free(parent[y]);
        free(visited[y]);
    }
    free(parent);
    free(visited);
}

// ================== free_maze ==================

void free_maze(char** maze, int num_row, int num_col)
{
    (void)num_col; // avoid unused-parameter warning
    for (int i = 0; i < num_row; i++) {
        free(maze[i]);
    }
    free(maze);
}
