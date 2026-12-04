#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "types.h" // Contains user-defined data types.

// Structure to store all information required for decoding
// the hidden secret file from the stego image.

typedef struct _DecodeInfo
{
    // Stego image information.
    char *stego_file;       // Store the input stego image filename.
    FILE *fptr_stego_image; // Store the stego image file pointer.

    // Magic string information.
    int size_magic_string;  // Store the size of the hidden magic string.
    char magic_string[100]; // Store the magic string entered by the user.

    // Secret file extension information.
    int size_of_extension;    // Store the size of the hidden file extension.
    char secret_fname[100];    // Store the output secret file name with its extension.

    // Output file information.
    FILE *output_file;    // Store the output file pointer.
    int data_size;        // Store the size of the hidden secret file in bytes.

} DecodeInfo;

// Perform the complete decoding process by calling the required functions.
Status do_decoding(DecodeInfo *decInfo);

// Read and validate the command-line arguments required for decoding.
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

// Open the stego image file for reading hidden data.
Status open_files_for_decoding(DecodeInfo *decInfo);

// Skip the 54-byte BMP header to reach the hidden image data.
Status skip_header_file(DecodeInfo *decodeinfo);

// Decode the size of the hidden magic string from the image.
Status decode_size_magic_string(DecodeInfo *decodeinfo);

// Extract a 32-bit integer from the LSBs of 32 image bytes.
int decode_int_from_lsb_image(char *arr);

// Extract one character from the LSBs of 8 image bytes.
char decode_string_from_lsb_image(char *arr);

// Decode the hidden magic string and verify it with the user's input.
Status decode_magic_string(DecodeInfo *decInfo);

// Decode the size of the hidden secret file extension.
Status decode_size_of_extension(DecodeInfo *decodeinfo);

// Decode the secret file extension and append it to the output filename.
Status decode_extension(DecodeInfo *decodeinfo);

// Decode the original size of the hidden secret file.
Status decode_data_size(DecodeInfo *decodeinfo);

// Extract the hidden secret file data and write it into the output file.
Status decode_data(DecodeInfo *decodeinfo);

#endif