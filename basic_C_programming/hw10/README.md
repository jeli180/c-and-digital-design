[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/OgWbL351)
# HW10 - BMP Image Processing

In this homework, you will implement C functions to decode a hidden message inside a BMP file. 

## The BMP file format

A BMP file has the following format: 

Header: 54 bytes<br>Palette (optional): 0 bytes (in a 24-bit RGB format)<br>Image Data: FILE_SIZE - 54 bytes (in a 24-bit RGB format)

The header structure can be found in `bmpheader.h`.

Note: `#pragma pack(1)` tells the compiler to store the whole struct in a continuous block of memory, without padding. This allows us to `fread(...)` the first 54 bytes of the file directly into a struct.

The image structure can be found in `bmpimage.h`. This combines the BMPHeader struct and the image data, which is stored as a character array. This works because we are working with 24-bit BMP files. The representation is: 8 bits for RED, 8 bits for GREEN, and 8 bits for BLUE.
- Therefore, data[0] is the RED value of the first pixel, data[1] is the GREEN value of the first pixel, and data[2] is the BLUE value of the first pixel, and so on. 

## Padding in a BMP File
A BMP file adds padding so that it can represent a row by multiples of 4 bytes of data. For example, if there is only one pixel in each row, we need an additional byte to pad a row. If there are two pixels per row, 2 additional bytes. If there are three pixels per row, 3 additional bytes. If there are four pixels per row, we don't have too perform padding. The padding is done with the value 0. 

For your convenience, we provide the formula for calculating the number of bytes of padding in a bmp file: `(4 - ((img->width) * 3) % 4) % 4`. 

You MUST account for padding so that you don't misinterpret padding as actual image data. 

Here is a graphic representation of an image file for reference. 
![alt text](readme_images/padding_image.jpg)

## Examining a BMP file
You can analyze a BMP file with a hex dump.

Run `xxd [/path/to/image]` to view the dump in your terminal. (Note: this only works on Linux environments like eceprog or WSL)

![alt text](readme_images/bmp_6x6_24bit_xxd_vim_raw.png)

This dump can be broken down using the BMP header specification

![alt text](readme_images/bmp_6x6_24bit_xxd_vim_annotated.png)

The BMP format uses little-endian notation. For example, the hex number 0x12345678 would be stored as 0x78 0x56 0x34 0x12.

## The Assignment
For this assignment, you will implement three functions to familiarize yourself with the BMP image file format. The functions to implement can be found in the `hw10.c` folder. 

`int checkHeader(BMP_Header *hdr)`
- This takes a BMP_Header struct as a input and checks that the file is a valid 24-bit RGB image file with the format.
- This returns 1 if the header is valid, and 0 if the header is not valid 
- A header is valid when the following are true: 
    - The magic value of the header is 0x4d42. 
    - The number of bits per pixel is 24
    - The number of color planes is 1
    - There is no compression (hdr->compression == 0)
<br>

`void BMP_destroy(BMP_Image *image)`
- Free all memory allocated for image <br>

`void decode(BMP_Image *img)`
- This function decodes a hidden message in the data of an image and prints it out
- Each bit of a string is encoded into the LSB (Least Significant Bit) of the green value for each pixel. 
    - So, for the string "Hello, World!", the character 'H' has binary `01001000`. Starting from the first pixel in the image data, the LSB of the green value will be 0, then 1, then 0, then 0, 1, 0, 0, 0. Then, the binary for 'e', 'l', 'l', and the rest of the letters will be encoded in the same way. 
    - The message will have a maximum length of 150 characters.
    - Additionally, the last encoded character in each message will be '\0', the null-terminator for a string. 
    - You will need to use the bit shifter operations << (shift left) and >> (shift right), as well as bitwise AND and OR (& and |). 

### Other Functions
The `BMP_open` and `cleanUp` functions have been given to you. The `BMP_open` function simply takes a bmp file and loads it into a BMP_Header and BMP_Image struct. The `cleanUp` function is a helper for the `BMP_open` function. You will not need to use these functions in the assignment. 

## Bitwise Operations
Here is a short overview of bit-shifting. The value 1 will have binary 00000001 in a 8-bit char. If `char x = 1`, `x << 1` is 00000010 and `x >> 1` is `00000000`. 

Additionally, the bitwise OR and AND functions simply take two values and OR or AND each bit. So, `11110010 & 11000000 = 11000000`, and `11001100 | 00110011 = 11111111`. 

## Submission
Submit your `hw10.c` file to gradescope 