#include <stdio.h>
#include "encode.h"
#include "decode.h"
#include "types.h"
#include <string.h>

int main(int argc, char *argv[])
{
    // Create structures to store encoding and decoding information
    EncodeInfo encode;
    DecodeInfo decode;

    // Command-line arguments:
    // Encoding: ./a.out -e beautiful.bmp secret.txt stego.bmp
    // Decoding: ./a.out -d stego.bmp


    // Check whether the user selected encoding or decoding
    int ret = check_operation_type(argv);
    if(ret == e_encode)
    {
        //selected Encoding
        printf("Selected Encoding\n\n");
        // Validate the command-line arguments for encoding
        if(read_and_validate_encode_args(argv, &encode) == e_success)
        {
            printf("Read and Validate Success\n");

            // Start the encoding process
            if(do_encoding(&encode) == e_success)
            {
                printf("Do encoding success\n");
            }
            else
            {
                printf("Do encoding Failure");
            }
        }
        else
        {
            printf("Read and Validate Failure\n");
        }
    }
    // If the user selects decoding
   else if(ret == e_decode)
   {
    // Selected Decoding
        printf("Selected Decoding\n\n");

        // Validate the command-line arguments for decoding
        if(read_and_validate_decode_args(argv, &decode) == e_success)
        {
            printf("Read and Validate Decode Arguments Success\n");
            // Start the decoding process
            if(do_decoding(&decode) == e_success)
            {
                printf("Do decoding success\n");
            }
            else
            {
                printf("Do decoding Failure\n");
            }
        }
        else
        {
            printf("Read and Validate Decode Arguments Failure\n");
        }
    }
    return 0;
}


OperationType check_operation_type(char *argv[])
{
    // Check whether the user selected encoding (-e)
    if(strcmp(argv[1], "-e") == 0)
    {
        return e_encode;
    }
    // Check whether the user selected decoding (-d)
    else if(strcmp(argv[1], "-d") == 0)
    {
        return e_decode;
    }
    // If the entered option is neither -e nor -d
    return e_unsupported;
}


/*
    uint img_size;

    // Fill with sample filenames
    encInfo.src_image_fname = "beautiful.bmp";
    encInfo.secret_fname = "secret.txt";
    encInfo.stego_image_fname = "stego_img.bmp";

    // Test open_files
    if (open_files(&encInfo) == e_failure)
    {
    	printf("ERROR: %s function failed\n", "open_files" );
    	return 1;
    }
    else
    {
    	printf("SUCCESS: %s function completed\n", "open_files" );
    }

    // Test get_image_size_for_bmp
    img_size = get_image_size_for_bmp(encInfo.fptr_src_image);
    printf("INFO: Image size = %u\n", img_size);

    return 0;
}

*/