/******************************************************************************
 * File Name    : decode.c
 * Description  : BMP Image Steganography - Decoding Module
 * Author       : Pavan
 *
 * This file contains all decoding logic:
 *  - Argument validation
 *  - File handling
 *  - Magic string verification
 *  - File extension extraction
 *  - Secret file size extraction
 *  - Secret data recovery
 *
 ******************************************************************************/

#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "types.h"
#include "common.h"

/* -------------------------------------------------------------------------- */
/*                    READ & VALIDATE DECODE ARGUMENTS                        */
/* -------------------------------------------------------------------------- */

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    printf("Validating decode arguments...\n");

    if (argv[2] == NULL)
    {
        printf("ERROR: Stego image not provided\n");
        return e_failure;
    }

    int len = strlen(argv[2]);

    if (len < 4 || strcmp(&argv[2][len - 4], ".bmp") != 0)
    {
        printf("ERROR: Stego image must be .bmp format\n");
        return e_failure;
    }

    decInfo->src_image_fname = argv[2];

    if (argv[3] != NULL)
    {
        strcpy(decInfo->dest_fname, argv[3]);
        strtok(decInfo->dest_fname, ".");
    }
    else
    {
        strcpy(decInfo->dest_fname, "decoded_output");
    }

    printf("Argument validation successful\n");
    return e_success;
}

/* -------------------------------------------------------------------------- */
/*                           FILE OPERATIONS                                  */
/* -------------------------------------------------------------------------- */

Status open_decode_files(DecodeInfo *decInfo)
{
    printf("Opening stego image...\n");

    decInfo->fptr_src_image =
        fopen(decInfo->src_image_fname, "rb");

    if (decInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        return e_failure;
    }

    printf("File opened successfully\n");
    return e_success;
}

/* Skip 54-byte BMP header */
Status skip_bmp_header(FILE *fptr)
{
    printf("Skipping BMP header (54 bytes)...\n");

    fseek(fptr, 54, SEEK_SET);

    if (ftell(fptr) != 54)
    {
        printf("ERROR: Unable to skip header\n");
        return e_failure;
    }

    printf("Header skipped successfully\n");
    return e_success;
}

/* -------------------------------------------------------------------------- */
/*                          LSB DECODING CORE                                 */
/* -------------------------------------------------------------------------- */

Status decode_byte_from_lsb(char *data, char *buffer)
{
    *data = 0;

    for (int i = 0; i < 8; i++)
    {
        *data <<= 1;
        *data |= (buffer[i] & 1);
    }

    return e_success;
}

Status decode_size_from_lsb(int *size, char *buffer)
{
    *size = 0;

    for (int i = 0; i < 32; i++)
    {
        *size <<= 1;
        *size |= (buffer[i] & 1);
    }

    return e_success;
}

/* -------------------------------------------------------------------------- */
/*                         DECODING STEPS                                     */
/* -------------------------------------------------------------------------- */

Status decode_magic_string(const char *magic_string,
                           DecodeInfo *decInfo)
{
    printf("Decoding magic string...\n");

    char buffer[8];
    char ch;

    for (int i = 0; magic_string[i] != '\0'; i++)
    {
        fread(buffer, 1, 8, decInfo->fptr_src_image);
        decode_byte_from_lsb(&ch, buffer);

        if (ch != magic_string[i])
        {
            printf("ERROR: Magic string mismatch\n");
            return e_failure;
        }
    }

    printf("Magic string verified successfully\n");
    return e_success;
}

Status decode_secret_file_extn_size(int *size,
                                    DecodeInfo *decInfo)
{
    printf("Decoding extension size...\n");

    char buffer[32];

    fread(buffer, 1, 32, decInfo->fptr_src_image);
    decode_size_from_lsb(size, buffer);

    decInfo->size_dest_file_extn = *size;

    printf("Extension size = %d\n", *size);

    return e_success;
}

Status decode_secret_file_extn(int size,
                               DecodeInfo *decInfo)
{
    printf("Decoding extension...\n");

    char buffer[8];
    char ch;

    for (int i = 0; i < size; i++)
    {
        fread(buffer, 1, 8, decInfo->fptr_src_image);
        decode_byte_from_lsb(&ch, buffer);
        decInfo->extn_secret_file[i] = ch;
    }

    decInfo->extn_secret_file[size] = '\0';

    printf("Decoded extension: %s\n", decInfo->extn_secret_file);

    strcat(decInfo->dest_fname, decInfo->extn_secret_file);

    printf("Output file name: %s\n", decInfo->dest_fname);

    decInfo->fptr_dest_file =
        fopen(decInfo->dest_fname, "wb");

    if (decInfo->fptr_dest_file == NULL)
    {
        perror("fopen");
        return e_failure;
    }

    printf("Output file created successfully\n");

    return e_success;
}

Status decode_secret_file_size(long *file_size,
                                DecodeInfo *decInfo)
{
    printf("Decoding secret file size...\n");

    char buffer[32];
    int size;

    fread(buffer, 1, 32, decInfo->fptr_src_image);
    decode_size_from_lsb(&size, buffer);

    *file_size = size;
    decInfo->size_dest_file = size;

    printf("Secret file size = %ld bytes\n", *file_size);

    return e_success;
}

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    printf("Decoding secret file data...\n");

    char buffer[8];
    char ch;

    for (long i = 0; i < decInfo->size_dest_file; i++)
    {
        fread(buffer, 1, 8, decInfo->fptr_src_image);
        decode_byte_from_lsb(&ch, buffer);

        fwrite(&ch, 1, 1, decInfo->fptr_dest_file);
    }

    printf("Secret data written successfully\n");

    return e_success;
}

/* -------------------------------------------------------------------------- */
/*                           MAIN DECODING FLOW                               */
/* -------------------------------------------------------------------------- */

Status do_decoding(DecodeInfo *decInfo)
{
    printf("Decoding process started...\n");

    if (open_decode_files(decInfo) == e_failure)
        return e_failure;

    if (skip_bmp_header(decInfo->fptr_src_image) == e_failure)
        return e_failure;

    if (decode_magic_string(MAGIC_STRING, decInfo) == e_failure)
        return e_failure;

    if (decode_secret_file_extn_size(
            &decInfo->size_dest_file_extn, decInfo) == e_failure)
        return e_failure;

    if (decode_secret_file_extn(
            decInfo->size_dest_file_extn, decInfo) == e_failure)
        return e_failure;

    if (decode_secret_file_size(
            &decInfo->size_dest_file, decInfo) == e_failure)
        return e_failure;

    if (decode_secret_file_data(decInfo) == e_failure)
        return e_failure;

    fclose(decInfo->fptr_dest_file);
    fclose(decInfo->fptr_src_image);

    printf("Decoding completed successfully\n");

    return e_success;
}