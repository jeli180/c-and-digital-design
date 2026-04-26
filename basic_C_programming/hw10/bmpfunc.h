#ifndef _BMPFUNC_H
#define _BMPFUNC_H
#include "bmpfunc.h"
#include "bmpheader.h"
#include "bmpimage.h"

// Given functions
BMP_Image *BMP_open(const char *filename);

// Functions for you to implement
int checkHeader(BMP_Header *hdr);
void BMP_destroy(BMP_Image *image);
void decode(BMP_Image *img);

#endif
