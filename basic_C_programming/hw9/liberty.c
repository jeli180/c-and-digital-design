#include "liberty.h"
#include <stdlib.h>
#include <stdio.h>

void libHelper(GoGame*, int, int, int, int*);

GoGame * readBoard(const char * filename){
    //fill this function to read from the given file and create a GoGame structure
    //both the GoGame struct and it's internal array should be created on the heap
    FILE * fp;
    fp = fopen(filename, "r");
    if (fp == NULL) {return NULL;}
    GoGame * game = malloc(sizeof(GoGame));

    fscanf(fp, "%d", &game -> size);
    fgetc(fp);

    game -> board = malloc(sizeof(char*) * game->size);
    for (int i = 0; i < game->size; i++) {
        game->board[i] = malloc(sizeof(char) * game->size);
        for (int j = 0; j < game->size; j++) {
            game->board[i][j] = fgetc(fp);
        }
        fgetc(fp);
    }

    fclose(fp);

    return game;
}


int getLiberty(GoGame * game, int x, int y) {
    //Fill in this function to take in a GoGame and find the liberty of the piece at intersection (x,y)
    //Assume (x,y) is always a valid intersection with a piece 
    int col = game->board[y][x];
    int lib = 0;
    libHelper(game, x, y, col, &lib);
    return lib;
}

void libHelper(GoGame * game, int x, int y, int col, int * lib) {
     
    //check left
    if (x > 0) {
        if (game->board[y][x - 1] == '*') {
        (*lib)++;
        game->board[y][x - 1] = 'm';
        } else if (game->board[y][x - 1] == col) {
        game->board[y][x] = 'm';
        libHelper(game, x - 1, y, col, lib);
        }
    }

    //check top
    if (y > 0) {
        if (game->board[y - 1][x] == '*') {
        (*lib)++;
        game->board[y - 1][x] = 'm';
        } else if (game->board[y - 1][x] == col) {
        game->board[y][x] = 'm';
        libHelper(game, x, y - 1, col, lib);
        }
    }
   

    //check right
    if (x < game->size - 1) {
        if (game->board[y][x + 1] == '*') {
        (*lib)++;
        game->board[y][x + 1] = 'm';
        } else if (game->board[y][x + 1] == col) {
        game->board[y][x] = 'm';
        libHelper(game, x + 1, y, col, lib);
        }
    }

    //check bot
    if (y < game->size - 1) {
        if (game->board[y + 1][x] == '*') {
        (*lib)++;
        game->board[y + 1][x] = 'm';
        } else if (game->board[y + 1][x] == col) {
        game->board[y][x] = 'm';
        libHelper(game, x, y + 1, col, lib);
        }
    }
}

void freeBoard(GoGame * game){
    //Fill this function to free your GoGame structure from the heap
    for (int i = 0; i < game->size; i++) {
        free(game->board[i]);
    }
    free(game->board);
    free(game);
}