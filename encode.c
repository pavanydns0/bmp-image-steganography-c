/******************************************************************************
 * File Name    : encode.c
 * Description  : BMP Image Steganography - Encoding Module
 * Author       : Pavan
 *
 * This file contains all encoding logic:
 *  - Argument validation
 *  - File handling
 *  - Capacity checking
 *  - Magic string encoding
 *  - File extension encoding
 *  - File size encoding
 *  - Secret data encoding
 *  - Remaining image data copy
 *
 ******************************************************************************/

#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "common.h"

/* -------------------------------------------------------------------------- */
/*                          UTILITY FUNCTIONS                                 */
/* -------------------------------------------------------------------------- */

uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;

    fseek(fptr_image, 18, SEEK_SET);

    fread(&width, sizeof(int), 1, fptr_image);
    fread(&height, sizeof(int), 1, fptr_image);

    printf("Width  = %u\n", width);
    printf("Height = %u\n", height);

    return width * height * 3;
}

uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);
    uint size = ftell(fptr);
    fseek(fptr, 0, SEEK_SET);
    return size;
}

/* -------------------------------------------------------------------------- */
/*                     READ & VALIDATE ENCODE ARGUMENTS                       */
/* -------------------------------------------------------------------------- */

Status read_and_validate_encode_args(int argc, char *argv[], EncodeInfo *encInfo)
{
    if (argc < 4 || argc > 5)
    {
        printf("Usage: ./a.out -e <input.bmp> <secret.txt> [output.bmp]\n");
        return e_failure;
    }

    /* Validate source image */
    int len = strlen(argv[2]);

    if (len < 4 || strcmp(&argv[2][len - 4], ".bmp") != 0)
    {
        printf("ERROR: Source file must be .bmp\n");
        return e_failure;
    }

    encInfo->src_image_fname = argv[2];

    /* Validate secret file */
    encInfo->secret_image_fname = argv[3];

    char *dot = strrchr(argv[3], '.');
    if (dot == NULL)
    {
        printf("ERROR: Secret file has no extension\n");
        return e_failure;
    }

    strcpy(encInfo->extn_secret_file, dot);

    /* Optional output file */
    if (argc == 5)
    {
        len = strlen(argv[4]);
        if (len < 4 || strcmp(&argv[4][len - 4], ".bmp") != 0)
        {
            printf("ERROR: Output file must be .bmp\n");
            return e_failure;
        }

        encInfo->stego_image_fname = argv[4];
    }
    else
    {
        encInfo->stego_image_fname = "stego.bmp";
    }

    return e_success;
}

/* -------------------------------------------------------------------------- */
/*                           CAPACITY CHECK                                   */
/* -------------------------------------------------------------------------- */

Status check_capacity(EncodeInfo *encInfo)
{
    printf("Checking capacity...\n");

    encInfo->image_capacity =
        get_image_size_for_bmp(encInfo->fptr_src_image);

    encInfo->size_secret_file =
        get_file_size(encInfo->fptr_secret);

    printf("Image capacity      = %u bytes\n", encInfo->image_capacity);
    printf("Secret file size    = %ld bytes\n", encInfo->size_secret_file);

    uint required_size =
        54 +
        (strlen(MAGIC_STRING) * 8) +
        32 +
        (strlen(encInfo->extn_secret_file) * 8) +
        32 +
        (encInfo->size_secret_file * 8);

    printf("Required size       = %u bytes\n", required_size);

    if (encInfo->image_capacity >= required_size)
    {
        printf("Capacity check PASSED\n");
        return e_success;
    }

    printf("ERROR: Insufficient capacity\n");
    return e_failure;
}

/* -------------------------------------------------------------------------- */
/*                           FILE OPENING                                     */
/* -------------------------------------------------------------------------- */

Status open_files(EncodeInfo *encInfo)
{
    printf("Opening source image...\n");
    encInfo->fptr_src_image =
        fopen(encInfo->src_image_fname, "rb");

    if (!encInfo->fptr_src_image)
        return e_failure;

    printf("Opening secret file...\n");
    encInfo->fptr_secret =
        fopen(encInfo->secret_image_fname, "rb");

    if (!encInfo->fptr_secret)
        return e_failure;

    printf("Creating stego image...\n");
    encInfo->fptr_stego_image =
        fopen(encInfo->stego_image_fname, "wb");

    if (!encInfo->fptr_stego_image)
        return e_failure;

    return e_success;
}

/* -------------------------------------------------------------------------- */
/*                          HEADER COPYING                                    */
/* -------------------------------------------------------------------------- */

Status copy_bmp_header(FILE *src, FILE *dest)
{
    char buffer[54];

    fseek(src, 0, SEEK_SET);
    fread(buffer, 1, 54, src);
    fwrite(buffer, 1, 54, dest);

    printf("BMP header copied successfully\n");

    return e_success;
}

/* -------------------------------------------------------------------------- */
/*                          LSB ENCODING CORE                                 */
/* -------------------------------------------------------------------------- */

Status encode_byte_to_lsb(char data, char *buffer)
{
    for (int i = 0; i < 8; i++)
    {
        buffer[i] &= 0xFE;
        buffer[i] |= ((data >> (7 - i)) & 1);
    }
    return e_success;
}

Status encode_size_to_lsb(int size, char *buffer)
{
    for (int i = 0; i < 32; i++)
    {
        buffer[i] &= 0xFE;
        buffer[i] |= ((size >> (31 - i)) & 1);
    }
    return e_success;
}

/* -------------------------------------------------------------------------- */
/*                         ENCODING STEPS                                     */
/* -------------------------------------------------------------------------- */

Status encode_magic_string(const char *magic_string,
                           EncodeInfo *encInfo)
{
    printf("Encoding magic string...\n");

    char buffer[8];

    for (int i = 0; i < strlen(magic_string); i++)
    {
        fread(buffer, 1, 8, encInfo->fptr_src_image);
        encode_byte_to_lsb(magic_string[i], buffer);
        fwrite(buffer, 1, 8, encInfo->fptr_stego_image);
    }

    return e_success;
}

Status encode_secret_file_extn_size(int size,
                                    EncodeInfo *encInfo)
{
    printf("Encoding extension size...\n");

    char buffer[32];

    fread(buffer, 1, 32, encInfo->fptr_src_image);
    encode_size_to_lsb(size, buffer);
    fwrite(buffer, 1, 32, encInfo->fptr_stego_image);

    return e_success;
}

Status encode_secret_file_extn(const char *extn,
                               EncodeInfo *encInfo)
{
    printf("Encoding extension...\n");

    char buffer[8];

    for (int i = 0; i < strlen(extn); i++)
    {
        fread(buffer, 1, 8, encInfo->fptr_src_image);
        encode_byte_to_lsb(extn[i], buffer);
        fwrite(buffer, 1, 8, encInfo->fptr_stego_image);
    }

    return e_success;
}

Status encode_secret_file_size(long size,
                                EncodeInfo *encInfo)
{
    printf("Encoding secret file size...\n");

    char buffer[32];

    fread(buffer, 1, 32, encInfo->fptr_src_image);
    encode_size_to_lsb(size, buffer);
    fwrite(buffer, 1, 32, encInfo->fptr_stego_image);

    return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    printf("Encoding secret data...\n");

    char data;
    char buffer[8];

    for (long i = 0; i < encInfo->size_secret_file; i++)
    {
        fread(&data, 1, 1, encInfo->fptr_secret);
        fread(buffer, 1, 8, encInfo->fptr_src_image);

        encode_byte_to_lsb(data, buffer);

        fwrite(buffer, 1, 8, encInfo->fptr_stego_image);
    }

    return e_success;
}

Status copy_remaining_img_data(FILE *src, FILE *dest)
{
    printf("Copying remaining image data...\n");

    char ch;

    while (fread(&ch, 1, 1, src))
    {
        fwrite(&ch, 1, 1, dest);
    }

    return e_success;
}

/* -------------------------------------------------------------------------- */
/*                           MAIN ENCODING FLOW                               */
/* -------------------------------------------------------------------------- */

Status do_encoding(EncodeInfo *encInfo)
{
    printf("Encoding process started...\n");

    if (open_files(encInfo) == e_failure)
        return e_failure;

    if (check_capacity(encInfo) == e_failure)
        return e_failure;

    if (copy_bmp_header(encInfo->fptr_src_image,
                        encInfo->fptr_stego_image) == e_failure)
        return e_failure;

    if (encode_magic_string(MAGIC_STRING, encInfo) == e_failure)
        return e_failure;

    if (encode_secret_file_extn_size(
            strlen(encInfo->extn_secret_file), encInfo) == e_failure)
        return e_failure;

    if (encode_secret_file_extn(
            encInfo->extn_secret_file, encInfo) == e_failure)
        return e_failure;

    if (encode_secret_file_size(
            encInfo->size_secret_file, encInfo) == e_failure)
        return e_failure;

    if (encode_secret_file_data(encInfo) == e_failure)
        return e_failure;

    if (copy_remaining_img_data(
            encInfo->fptr_src_image,
            encInfo->fptr_stego_image) == e_failure)
        return e_failure;

    printf("Encoding completed successfully\n");

    fclose(encInfo->fptr_src_image);
    fclose(encInfo->fptr_secret);
    fclose(encInfo->fptr_stego_image);

    return e_success;
}