#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "types.h"

//This function validates the command-line arguments provided during the decoding operation.
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    // Check whether the input stego image has a .bmp extension.
    if (strstr(argv[2], ".bmp") != NULL)
    {
        // Store the stego image filename.
        decInfo->stego_file = argv[2];
    }
    else
    {
        printf("\nError: Stego file is not a .bmp file\n");
        return e_failure;
    }

    // Check whether the user provided an output filename.
    if (argv[3] != NULL)
    {
        // Copy the provided filename into the structure.
        strncpy(decInfo->secret_fname, argv[3], sizeof(decInfo->secret_fname) - 1);

        // Ensure the filename ends with a null character.
        decInfo->secret_fname[sizeof(decInfo->secret_fname) - 1] = '\0';
    }
    else
    {
        // Use "output" as the default filename.
        strcpy(decInfo->secret_fname, "output");
    }
    return e_success;
}

//This function opens the stego BMP image in read-binary mode so that we can extract the hidden secret information from it.
Status open_files_for_decoding(DecodeInfo *decInfo)
{
    // Open the stego image in read-binary mode.
    decInfo->fptr_stego_image = fopen(decInfo->stego_file, "rb");

    // Check whether the file was opened successfully.
    if (decInfo->fptr_stego_image == NULL)
    {
        printf("\nError: Unable to open stego image file %s\n", decInfo->stego_file);
        return e_failure;
    }
    return e_success;
}

// This function skips the first 54 bytes of the BMP image header and moves the file pointer to the beginning of the image's pixel data.
Status skip_header_file(DecodeInfo *decodeinfo)
{
    // Move the stego image file pointer to byte 54 from the beginning.
    if(fseek(decodeinfo->fptr_stego_image, 54, SEEK_SET) != 0)
        return e_failure;

    return e_success;
}

// This function extracts a 32-bit integer from 32 image bytes by reading the LSB (Least Significant Bit) of each byte.
int decode_int_from_lsb_image(char *arr)
{
    int data = 0;
    int bit;

    // Extract all 32 hidden bits from the image bytes.
    for (int i = 0; i < 32; i++)
    {
        // Extract the LSB from the current image byte.
        bit = arr[i] & 1;
        // Shift existing bits left and insert the newly extracted bit.
        data = (data << 1) | bit;
    }
    return data;
}

// This function extracts the size (length) of the magic string from the stego image.
Status decode_size_magic_string(DecodeInfo *decodeinfo)
{
    // Create an array to store 32 bytes from the stego image
    char arr[32];
    // Read 32 bytes containing the hidden magic string length.
    fread(arr, 32, 1, decodeinfo->fptr_stego_image);
    // Extract the original integer from the LSBs of these 32 bytes.
    decodeinfo->size_magic_string = decode_int_from_lsb_image(arr);

    // Check whether the decoded magic string size is valid.
    if (decodeinfo->size_magic_string <= 0 ||
        decodeinfo->size_magic_string >= 100)
    {
        printf("\nInvalid magic string size\n");
        return e_failure;
    }
    return e_success;
}

// This function extracts one character from 8 image bytes by reading the LSB (Least Significant Bit) of each byte.
char decode_string_from_lsb_image(char *arr)
{
    char data = 0;
    int bit;

    // Extract all 8 hidden bits from the image bytes.
    for (int i = 0; i < 8; i++)
    {
        // Extract the LSB from the current image byte.
        bit = arr[i] & 1;
        // Shift existing bits left and insert the extracted bit.
        data = (data << 1) | bit;
    }

    return data;
}

// This function extracts the hidden magic string from the stego image and compares it with the magic string entered by the user.
Status decode_magic_string(DecodeInfo *decodeinfo)
{

    char arr[8];
    char decoded_magic_string[100];

    // Validate the recovered magic string size.
    if (decodeinfo->size_magic_string <= 0 ||
        decodeinfo->size_magic_string >= (int)sizeof(decoded_magic_string))
    {
        printf("\nInvalid magic string size\n");
        return e_failure;
    }
    // Extract each character from 8 image bytes.
    for (int i = 0; i < decodeinfo->size_magic_string; i++)
    {

        fread(arr, 8, 1, decodeinfo->fptr_stego_image);
        decoded_magic_string[i] = decode_string_from_lsb_image(arr);
    }
    // Terminate the recovered string.
    decoded_magic_string[decodeinfo->size_magic_string] = '\0';

    // Ask the user to enter the magic string.
    printf("Enter Magic String to Verify : ");
    scanf(" %99[^\n]", decodeinfo->magic_string);
    // Compare the entered string with the recovered string.
    if (strcmp(decodeinfo->magic_string, decoded_magic_string) != 0)
    {
        printf("\nMagic String is Not Matching!\n");
        return e_failure;
    }
    return e_success;
}

// This function extracts the size (length) of the hidden file extension from the stego image.
Status decode_size_of_extension(DecodeInfo *decodeinfo)
{

    char arr[32];
    // Read 32 image bytes containing the hidden extension size.
    fread(arr, 32, 1, decodeinfo->fptr_stego_image);
    // Recover the original extension size.
    decodeinfo->size_of_extension = decode_int_from_lsb_image(arr);
    // Validate the recovered extension size.
    if (decodeinfo->size_of_extension <= 0 ||
        decodeinfo->size_of_extension >= 100)
    {
        printf("Invalid extension size\n");
        return e_failure;
    }
    return e_success;
}

//This function extracts the original secret file extension from the stego image and appends it to the output filename.
Status decode_extension(DecodeInfo *decodeinfo)
{
    char arr[8];
    char extension[100];

    // Validate the recovered extension size.
    if (decodeinfo->size_of_extension <= 0 || decodeinfo->size_of_extension >= sizeof(extension))
    {
        printf("Invalid extension size\n");
        return e_failure;
    }
    // Extract each character of the extension from 8 image bytes
    for (int i = 0; i < decodeinfo->size_of_extension; i++)
    {
        fread(arr, 1, 8, decodeinfo->fptr_stego_image);

        extension[i] = decode_string_from_lsb_image(arr);
    }
    // Terminate the recovered extension string.
    extension[decodeinfo->size_of_extension] = '\0';

    // Append the recovered extension to the output filename.
    strcat(decodeinfo->secret_fname, extension);

    return e_success;
}

// This function extracts the original size of the secret file from the stego image.
Status decode_data_size(DecodeInfo *decodeinfo)
{

    char arr[32];
    // Read 32 image bytes containing the hidden secret file size.
    fread(arr, 32, 1, decodeinfo->fptr_stego_image);
    // Recover the original secret file size.
    decodeinfo->data_size = decode_int_from_lsb_image(arr);
    return e_success;
}

//This function extracts the actual hidden secret file data from the stego image and writes it into the recovered output file.
Status decode_data(DecodeInfo *decodeinfo)
{
    char arr[8];
    char ch;
    // Repeat until all original secret file bytes are decoded.
    for (int i = 0; i < decodeinfo->data_size; i++)
    {
        // Read 8 image bytes to recover one secret byte.
        if (fread(arr, 1, 8, decodeinfo->fptr_stego_image) != 8)
        {
            return e_failure;
        }
        // Reconstruct one secret byte from the image LSBs.
        ch = decode_string_from_lsb_image(arr);
        // Write the recovered byte into the output file.
        if (fwrite(&ch, 1, 1, decodeinfo->output_file) != 1)
        {
            return e_failure;
        }
    }
    return e_success;
}

/*Main decode flow:
1. open the stego image
2. skip the BMP header
3. read the hidden metadata
4. verify the magic string
5. rebuild the extension and output file name
6. extract the secret data into the output file*/

/*It reads the metadata in the same order used during encoding, verifies the
magic string, and finally rebuilds the secret file from the embedded bits.*/

Status do_decoding(DecodeInfo *decInfo)
{
    if(open_files_for_decoding(decInfo) == e_failure)
    {
        printf("Open files failure\n");
        return e_failure;
    }

    printf("Open files success\n");

    if(skip_header_file(decInfo) == e_failure)
        return e_failure;

    printf("Skipping header success\n");

    if(decode_size_magic_string(decInfo) == e_failure)
        return e_failure;

    printf("Decode magic string size success\n");

    if(decode_magic_string(decInfo) == e_failure)
        return e_failure;

    printf("Decode magic string success\n");

    if(decode_size_of_extension(decInfo) == e_failure)
        return e_failure;

    printf("Decode extension size success\n");

    if(decode_extension(decInfo) == e_failure)
        return e_failure;

    printf("Decode extension success\n");

    if(decode_data_size(decInfo) == e_failure)
        return e_failure;

    printf("Decode secret file size success\n");

    decInfo->output_file = fopen(decInfo->secret_fname, "wb");

    if(decInfo->output_file == NULL)
    {
        perror("fopen");
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }

    if(decode_data(decInfo) == e_failure)
    {
        fclose(decInfo->output_file);
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }

    printf("Decode secret file data success\n");

    fclose(decInfo->output_file);
    fclose(decInfo->fptr_stego_image);

    printf("Secret File Decoded Successfully : %s\n",
           decInfo->secret_fname);
           
           
    return e_success;
}