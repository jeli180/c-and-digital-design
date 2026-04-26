// CH26:main.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bmpimage.h"
#include "bmpfunc.h"
// #include "bmpfunc.h"c
#define THRESHOLD 140
int main(int argc, char **argv)
{
    // Check arguments
    if (argc < 2)
    {
        printf("Usage: ./decode <input>\n");
        return EXIT_FAILURE;
    }

    // open the input file
    BMP_Image *img = BMP_open(argv[1]);
    if (img == NULL)
    {
        printf("Invalid image file\n");
        return EXIT_FAILURE;
    }
    decode(img);
    BMP_destroy(img);
    return EXIT_SUCCESS;
}
