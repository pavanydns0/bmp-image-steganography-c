#include <stdio.h>
#include<string.h>
#include "encode.h"
#include "types.h"
#include "decode.h"

OperationType check_operation_type(char *);

int main(int argc, char *argv[])
{
    if(argc < 2)
    {
        printf("Error: Insufficient arguments\n");
        return 1;
    }

    OperationType op_type = check_operation_type(argv[1]);

    if(op_type == e_encode)
    {
        printf("Encoding selected\n");

        if(argc < 4 || argc > 5)
        {
             printf("Usage: ./a.out -e input.bmp secret.txt [output.bmp]\n");
             return e_failure;
        }
        EncodeInfo encInfo;

        if(read_and_validate_encode_args(argc,argv, &encInfo) == e_failure)
        {
            printf("Error: Invalid arguments for encoding\n");
            return 1;
        }

        if(do_encoding(&encInfo) == e_failure)
        {
            printf("Error: Encoding process failed\n");
            return 1;
        }

        printf("Encoding completed successfully\n");
    }
    else if(op_type == e_decode)
    {
        printf("Decoding selected\n");

         if(argc < 3)
        {
            printf("Error: Insufficient arguments for decoding\n");
            printf("Usage: ./a.out -d stego.bmp output.txt\n");
            return 1;
        }

        DecodeInfo decInfo;

        if(read_and_validate_decode_args(argv, &decInfo) == e_failure)
        {
            printf("Error: Invalid arguments for decoding\n");
            return 1;
        }

        if(do_decoding(&decInfo) == e_failure)
        {
            printf("Error: Decoding process failed\n");
            return 1;
        }

        printf("Decoding completed successfully\n");
        
    }
    else
    {
        printf("Error: Unsupported operation\n");
        printf("Use:\n");
        printf("-e for encode\n");
        printf("-d for decode\n");
        return 1;
    }

    return 0;
}

OperationType check_operation_type(char *symbol)
{
    if(strcmp(symbol, "-e") == 0)
    {
        return e_encode;
    }
    else if(strcmp(symbol, "-d") == 0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}
