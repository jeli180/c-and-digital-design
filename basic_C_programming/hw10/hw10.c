#include <stdio.h>
#include <stdlib.h>
#include "bmpfunc.h"
#include "bmpheader.h"
#include "bmpimage.h"

// BMP image properties
#define MAGIC_VALUE 0X4D42
#define BITS_PER_PIXEL 24
#define NUM_PLANE 1
#define COMPRESSION 0

// Defines the number of bits in a byte on the system
#define BITS_PER_BYTE 8

BMP_Image *cleanUp(FILE *fptr, BMP_Image *img)
{
    if (fptr != NULL)
    {
        fclose(fptr);
    }
    if (img != NULL)
    {
        if (img->data != NULL)
        {
            free(img->data);
        }
        free(img);
    }
    return NULL;
}

BMP_Image *BMP_open(const char *filename)
{
    FILE *fptr = NULL;
    BMP_Image *img = NULL;
    fptr = fopen(filename, "r"); // "rb" unnecessary in Linux
    if (fptr == NULL)
    {
        return cleanUp(fptr, img);
    }
    img = malloc(sizeof(BMP_Image));
    if (img == NULL)
    {
        return cleanUp(fptr, img);
    }
    // read the header
    if (fread(&(img->header), sizeof(BMP_Header), 1, fptr) != 1)
    {
        // fread fails
        return cleanUp(fptr, img);
    }
    if (checkHeader(&(img->header)) == 0)
    {
        printf("Header is wrong\n");
        return cleanUp(fptr, img);
    }
    img->data_size = (img->header).size - sizeof(BMP_Header);
    img->width = (img->header).width;
    img->height = (img->header).height;
    img->bytes_per_pixel = (img->header).bits / BITS_PER_BYTE;
    img->data = malloc(sizeof(unsigned char) * (img->data_size));
    if ((img->data) == NULL)
    {
        return cleanUp(fptr, img);
    } // malloc fail
    if (fread(img->data, sizeof(char),
              img->data_size, fptr) != (img->data_size))
    {
        return cleanUp(fptr, img);
    } // fread fails
    char onebyte;
    if (fread(&onebyte, sizeof(char), 1, fptr) != 0)
    {
        // the file still has data, something is wrong
        return cleanUp(fptr, img);
    }
    // everything successful
    fclose(fptr);
    return img;
}

// Check if the image header is a valid BMP image header
// If it is, return 1, else, return 0
int checkHeader(BMP_Header *hdr)
{
    // There are four values from the header that need to match the values defined above, which ones are they?
    if (hdr -> type == MAGIC_VALUE && hdr -> bits == 24 && hdr -> planes == 1 && hdr -> compression == 0) {
        return 1;
    } else {
        return 0;
    }
}

// Free the memory allocated for the image
void BMP_destroy(BMP_Image *image)
{
    // There is a field inside the image struct that needs to be freed separately
    // Check the BMP_open function for a clue
    free (image -> data);
    free (image);
}

// There is a hidden message encoded in each image. See README.md for details
// The message will never be more than 150 characters long
// If you are getting nonsense in the output, make sure you consider the padding in a BMP file, and check your bit shifts
void decode(BMP_Image *img)
{
    char *buf = malloc(151);
    if (!buf) return;

    int out = 0, bp = 0;
    unsigned char ch = 0;
    int stride_pad = (4 - (img->width * 3) % 4) % 4;
    int k = 0;

    for (int y = 0; y < img->height; ++y) {
        for (int x = 0; x < img->width; ++x) {
            if (k + 1 >= img->data_size) { buf[out] = '\0'; printf("%s\n", buf); free(buf); return; }
            unsigned char g = img->data[k + 1];
            ch |= (unsigned char)((g & 1u) << bp);
            ++bp;
            k += 3;
            if (bp == 8) {
                buf[out++] = (char)ch;
                if (ch == '\0') { printf("%s\n", buf); free(buf); return; }
                bp = 0; ch = 0;
            }
        }
        k += stride_pad;
    }

    buf[out] = '\0';
    printf("%s\n", buf);
    free(buf);
}

