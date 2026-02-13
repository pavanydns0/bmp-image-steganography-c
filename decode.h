#ifndef DECODE_H
#define DECODE_H
#include <stdio.h>

#include "types.h" // Contains user defined types

/*
 * Structure to store information required for
 * Info about output and intermediate data is
 * also stored
 */

typedef struct _DecodeInfo
{
    /*input/stego file info*/
    char* src_image_fname;  // To store the src image name
    FILE* fptr_src_image;   // To store the address of the src image

    /*output file info*/
    int size_dest_file_extn;    //to store destination file extension
    long size_dest_file;        //to store size destination file

    char extn_secret_file[10];
    char dest_fname[20];        //to store destination file name
    FILE* fptr_dest_file;       //to store address of destination file

} DecodeInfo;

/* Decoding function prototype */

/* Read and validate Decode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform the Decoding */
Status do_decoding(DecodeInfo *decInfo);

/* Skip header */
Status skip_bmp_header(FILE*);

/* Get File pointers for i/p and o/p files */
Status open_decode_files(DecodeInfo *decInfo);

/* Store Magic String */
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo);

/*Decode extension size*/
Status decode_secret_file_extn_size(int *size, DecodeInfo *decInfo);

/* Decode secret file extenstion */
Status decode_secret_file_extn(int size, DecodeInfo *decInfo);

/* Decode secret file size */
Status decode_secret_file_size(long *file_size, DecodeInfo *decInfo);

/* Decode secret file data*/
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Decode a byte into LSB of image data array */
Status decode_byte_from_lsb(char *data, char *image_buffer);

// Decode a size to lsb
Status decode_size_from_lsb(int *size, char *image_buffer);

#endif