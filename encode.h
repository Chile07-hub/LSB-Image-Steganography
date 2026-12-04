#ifndef ENCODE_H
#define ENCODE_H

#include <stdio.h>
#include "types.h" // Contains user defined types

// Structure to store all information required for encoding
// the secret file into the source BMP image.


#define MAX_SECRET_BUF_SIZE 1 // Maximum size of secret data processed at a time (1 byte).
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8) // Maximum image buffer size required to hide 1 secret byte (8 bits).
#define MAX_FILE_SUFFIX 20 // Maximum buffer size allocated for storing the secret file extension.

typedef struct _EncodeInfo
{
    // Store the magic string used to identify the encoded image.
    char magic_string[20];

    // Source image info.
    char *src_image_fname;  // Store the source BMP image filename.
    FILE *fptr_src_image;   // Store the source BMP image file pointer.
    uint image_capacity;    // Store the available capacity of the source image.



    // Secret file information.
    char *secret_fname;   // Store the secret file filename.
    FILE *fptr_secret;    // Store the secret file file pointer.
    char extn_secret_file[MAX_FILE_SUFFIX];  // Store the secret file extension.
    long size_secret_file;  // Store the size of the secret file in bytes.
 
    // Stego image information.
    char *stego_image_fname;  // Store the output stego image filename.
    FILE *fptr_stego_image;   // Store the output stego image file pointer.


} EncodeInfo;

// Check the command-line argument to identify encoding or decoding operation.
OperationType check_operation_type(char *argv[]);

// Read and validate encode arguments required for encoding.
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo);

// Validate the secret file name and check whether its extension is supported.
Status validate_secret_file_type(char *argv[], EncodeInfo *encInfo);

// Perform the complete encoding process by calling the required functions.
Status do_encoding(EncodeInfo *encInfo);

// Open the source image, secret file and output stego image.
Status open_files_for_encoding(EncodeInfo *encInfo);

// Check whether the source image has enough capacity to store the secret file.
Status check_capacity(EncodeInfo *encInfo);

// Get the size of the BMP image using its width and height.
uint get_image_size_for_bmp(FILE *fptr_image);

// Copy the 54-byte BMP header from the source image to the output image.
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image);

// Encode a 32-bit integer into the LSBs of 32 image bytes.
void encode_int_image(char *arr, int data);

// Encode a string character by character into the LSBs of image data.
void encode_string_to_image(const char *str, int len, FILE *fptr_src_image, FILE *fptr_stego_image);

// Encode one character into the LSBs of 8 image bytes.
void encode_char_to_image(char *arr, char data);

// Encode the size of the magic string into the image.
Status encode_size_of_MS(EncodeInfo *encInfo);

// Encode the magic string into the source image.
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo);

// Encode the secret file extension into the source image.
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo);

// Encode the original secret file size into the source image.
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo);

// Read the secret file and encode its complete data into the image.
Status encode_secret_file_data(EncodeInfo *encInfo);

// Encode the secret file data into the LSBs of the source image.
Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image);

// Copy the remaining image data from the source image to the output stego image.
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest);

#endif