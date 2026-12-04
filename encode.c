#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "encode.h"
#include "types.h"

// Function definitions

// Validate that the secret file has a supported extension before embedding it.
// Only a small set of media formats are accepted by this project.
//This function checks whether the secret file provided by the user has a supported file extension.
Status validate_secret_file_type(char *argv[], EncodeInfo *encInfo)
{
    // Pointer to store the secret file extension
    char *extension;

    // Find the last dot (.) in the secret file name
    extension = strrchr(argv[3], '.');

    // Check whether the file has an extension
    if (extension == NULL)
    {
        printf("The secret file type is not supported\n");
        return e_failure;
    }

    // Check whether the extension is supported
    if (strcmp(extension, ".txt") == 0 ||
        strcmp(extension, ".mp3") == 0 ||
        strcmp(extension, ".jpeg") == 0 ||
        strcmp(extension, ".png") == 0 ||
        strcmp(extension, ".mp4") == 0)
    {
        // Store the secret file name in the structure
        encInfo->secret_fname = argv[3];

        // Copy the secret file extension into the structure
        strcpy(encInfo->extn_secret_file, extension);

        // Return success if the file type is supported
        return e_success;
    }

    // Return failure if the extension is not supported
    printf("The secret file type is not supported\n");
    return e_failure;
}

// Read and validate command-line arguments for the encoding mode.

/*The source image must be a BMP file, and the output stego image can be
either user-provided or set to a default name.*/
//This function checks whether the command-line arguments provided by the user are valid for encoding.
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    // Check whether the source image has a .bmp extension
    if (strstr(argv[2], ".bmp") != NULL)
    {
        // Store the source image filename in the structure
        encInfo->src_image_fname = argv[2];
    }
    else
    {
        printf("\nError : It is not a .bmp file\n");
        return e_failure;
    }

    // Validate the secret file type
    if (validate_secret_file_type(argv, encInfo) != e_success)
    {
        return e_failure;
    }

    // Check whether the user provided an output image filename
    if (argv[4] != NULL)
    {
        // Check whether the output image has a .bmp extension
        if (strstr(argv[4], ".bmp") != NULL)
        {
            // Store the output image filename
            encInfo->stego_image_fname = argv[4];
        }
        else
        {
            printf("\nError : It is not a .bmp file\n");
            return e_failure;
        }
    }
    else
    {
        // Use stego.bmp as the default output filename
        encInfo->stego_image_fname = "stego.bmp";
    }

    // Get secret file extension.
    char *extension = strrchr(encInfo->secret_fname, '.');

    // Check whether the extension exists
    if (extension != NULL)
    {
         // Copy the extension into the structure
        strcpy(encInfo->extn_secret_file, extension);
    }
    else
    {
        // Store an empty string if no extension is found
        strcpy(encInfo->extn_secret_file, "");
    }

    // Return success after all validations are completed
    return e_success;
}

//This function calculates the size of the BMP image's pixel data using its width and height.
uint get_image_size_for_bmp(FILE *fptr_image)
{
    // Variables to store the width and height of the BMP image
    uint width, height;

    // Move the file pointer to byte position 18
    // BMP stores width and height information starting from byte 18
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width of the image from the BMP header
    fread(&width, sizeof(int), 1, fptr_image);

    // Read the height of the image from the BMP header
    fread(&height, sizeof(int), 1, fptr_image);

    // Display the image width and height
    printf("\nwidth = %u\n", width);
    printf("height = %u\n", height);

    // Move the file pointer back to the beginning of the image
    rewind(fptr_image);

    // Calculate and return the image size (3 bytes per pixel for 24-bit BMP)
    return width * height * 3; // 3 bytes per pixel (RGB)
}

// Open all required files for encoding:
// - source BMP image
// - secret file to hide
// - destination stego image

// This function opens all three files required for the encoding process.
Status open_files_for_encoding(EncodeInfo *encInfo)
{
    // Open the source BMP image in read binary mode
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");

    // Check whether the source image opened successfully
    if (encInfo->fptr_src_image == NULL)
    {
        // Display the reason for the file opening failure
        perror("fopen");
        printf("Error: Unable to open source image!!\n");

        return e_failure;
    }

     // Open the secret file in read mode
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");

    // Check whether the secret file opened successfully
    if (encInfo->fptr_secret == NULL)
    {
        perror("fopen");
        printf("Error: Unable to open secret file!!\n");

        // Close the source image because it was already opened
        fclose(encInfo->fptr_src_image);
        return e_failure;
    }

     // Create the output stego image in write binary mode
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");

    // Check whether the stego image opened successfully
    if (encInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        printf("Error: Unable to open stego image!!\n");

        // Close the previously opened files
        fclose(encInfo->fptr_src_image);
        fclose(encInfo->fptr_secret);

        return e_failure;
    }

    // Return success if all three files opened successfully
    return e_success;
}

/*Check whether the image has enough space to hide:
- magic string size
- file extension size
- secret file size
- actual secret data bits*/


//This function checks whether the source BMP image has enough space to hide the secret file.
Status check_capacity(EncodeInfo *encInfo)
{
    // Variables to store secret file size and required encoding capacity
    long secret_file_size;
    long required_size;

    // Move the secret file pointer to the end of the file
    fseek(encInfo->fptr_secret, 0, SEEK_END);

    // Get the total size of the secret file in bytes
    secret_file_size = ftell(encInfo->fptr_secret);


    // Move the secret file pointer back to the beginning
    rewind(encInfo->fptr_secret);

    // Store the secret file size in the structure
    encInfo->size_secret_file = secret_file_size;

    /* Calculate the total bits required for encoding:
       Magic string size       = 32 bits
       Magic string            = characters * 8
       Secret file extension   = characters * 8
       Secret file size        = 32 bits
       Secret file data        = file size * 8
    */


    // Calculate the total number of bits required to hide all information
    required_size = 32 + (strlen(encInfo->magic_string) * 8) +
        (strlen(encInfo->extn_secret_file) * 8) + 32 + (secret_file_size * 8);

    // Get the available capacity of the source BMP image
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);

    // Display image and secret file sizes
    printf("Image size : %u\n", encInfo->image_capacity);
    printf("Secret file size: %ld\n", encInfo->size_secret_file);


    // Check whether the image has enough capacity for encoding
    if (required_size <= encInfo->image_capacity)
    {
        return e_success;
    }


    // Return failure if the image does not have enough capacity
    return e_failure;
}

// This function copies the original BMP image header from the source image to the output stego image.
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_stego_image)
{
    // Array to temporarily store the 54-byte BMP header
    char header[54];

    // Read the 54-byte header from the original BMP image
    fread(header, 1, 54, fptr_src_image);
    // Copy the header into the output stego image
    fwrite(header, 1, 54, fptr_stego_image);
    // Return success after copying the BMP header
    return e_success;
}

// This function hides the length (size) of the magic string inside the BMP image.
Status encode_size_of_MS(EncodeInfo *encInfo)
{
    // Calculate the length of the magic string
    int size = strlen(encInfo->magic_string);
    // Create an array to store 32 bytes from the source image
    char arr[32];

    // Read 32 bytes from the source image
    fread(arr, 1, 32, encInfo->fptr_src_image);
    // Encode the magic string length into the LSBs of these 32 bytes
    encode_int_image(arr, size);
    // Write the modified 32 bytes into the stego image
    fwrite(arr, 1, 32, encInfo->fptr_stego_image);
    // Return success after encoding the magic string length
    return e_success;
}

//This function hides the actual magic string inside the BMP image.
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    // Encode the magic string into the LSBs of the source image bytes
    // strlen() gives the number of characters in the magic string
    encode_string_to_image(magic_string, strlen(magic_string), encInfo->fptr_src_image, encInfo->fptr_stego_image);
    // Return success after encoding the magic string
    return e_success;
}

// This function encodes the secret file extension into the BMP image.
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    // Array to store 32 bytes from the source image
    char arr[32];
    // Variable to store the extension length
    int extension_size;
    // Calculate the number of characters in the extension
    extension_size = strlen(file_extn);
    // Read 32 bytes from the source image
    fread(arr, 1, 32, encInfo->fptr_src_image);
    // Encode the extension length into the LSBs of the image bytes
    encode_int_image(arr, extension_size);
    // Write the modified 32 bytes into the stego image
    fwrite(arr, 1, 32, encInfo->fptr_stego_image);

    printf("Encoded extn size Successfully\n");
    // Encode the actual secret file extension into the image
    encode_string_to_image(file_extn, extension_size,encInfo->fptr_src_image,encInfo->fptr_stego_image);

    printf("Encoded secret file extension Successfully\n");

    return e_success;
}

//This function stores the original size of the secret file inside the BMP image.
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    // Array to store 32 bytes from the source image
    char arr[32];
    // Read 32 bytes from the original BMP image
    fread(arr, 1, 32, encInfo->fptr_src_image);
    // Encode the secret file size into the LSBs of the image bytes
    encode_int_image(arr, file_size);
    // Write the modified 32 bytes into the stego image 
    fwrite(arr, 1, 32, encInfo->fptr_stego_image);

    return e_success;
}

//This function reads the complete secret file into memory and then hides its actual contents inside the BMP image using the LSB (Least Significant Bit) technique.
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char *data;
    // Allocate memory based on the secret file size.
    data = malloc(encInfo->size_secret_file);
    // Check whether memory allocation was successful.
    if (data == NULL)
    {
        printf("Error: Memory allocation failed\n");
        return e_failure;
    }
    // Move the secret file pointer to the beginning.
    rewind(encInfo->fptr_secret);
    // Read the complete secret file into the allocated memory.
    if (fread(data, sizeof(char), encInfo->size_secret_file, encInfo->fptr_secret) != encInfo->size_secret_file)
    {
        printf("Error: Unable to read secret file\n");
        free(data);
        return e_failure;
    }
    // Hide the secret file data inside the image using LSB encoding.
    encode_data_to_image(data, encInfo->size_secret_file, encInfo->fptr_src_image, encInfo->fptr_stego_image);
    // Release the dynamically allocated memory.
    free(data);

    return e_success;
}
// This function copies all the remaining data from the original BMP image into the output stego image without modifying it.
Status copy_remaining_img_data(FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char ch;
    // Read the remaining image data one byte at a time.
    while (fread(&ch, sizeof(char), 1, fptr_src_image) == 1)
    {
        // Copy the read byte into the stego image without modification.
        fwrite(&ch, sizeof(char), 1, fptr_stego_image);
    }

    return e_success;
}

//  This function is responsible for passing the actual secret file data to another function that performs the LSB encoding.
Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    // Pass the secret data to the function that performs LSB encoding.
    encode_string_to_image(data, size, fptr_src_image, fptr_stego_image);

    return e_success;
}

// The function work is to hide a string inside the BMP image by replacing the LSB (Least Significant Bit) of image bytes with the bits of each character.
void encode_string_to_image(const char *str, int len, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    int i;
    char arr[8];
    // Process each character of the secret string.
    for (i = 0; i < len; i++)
    {
        // Read 8 bytes from the original image to hide one character.
        fread(arr, sizeof(char), 8, fptr_src_image);
        // Replace the LSBs of these 8 bytes with the current character's bits.
        encode_char_to_image(arr, str[i]);
        // Write the modified 8 bytes into the stego image.
        fwrite(arr, sizeof(char), 8, fptr_stego_image);
    }
}

// Encode one byte by modifying only the least significant bits of 8 image bytes.
// This is the core of the LSB-based steganography technique.
void encode_char_to_image(char *arr, char data)
{
    // Replace each LSB in the 8-byte block with one bit from the secret byte.
    for (int i = 0; i < 8; i++)
    {
        // Clear the LSB of the current image byte.
        arr[i] = arr[i] & (~1);
        // Extract one bit from the secret character (MSB first).
        int get_bit = (data >> (7 - i)) & 1;
        // Store the extracted secret bit in the image byte's LSB.
        arr[i] = arr[i] | get_bit;
    }
}

// Encode an integer into 32 bits by storing each bit in the LSB of a byte.
// This is used for lengths and sizes in the hidden metadata.
void encode_int_image(char *arr, int data)
{
    // Process all 32 bits of the integer.
    for (int i = 0; i < 32; i++)
    {
         // Clear the LSB of the current image byte.
        arr[i] = arr[i] & (~1);
         // Extract one bit from the integer (MSB first).
        int get_bit = (data >> (31 - i)) & 1;
         // Store the extracted bit in the LSB of the image byte.
        arr[i] = arr[i] | get_bit;
    }
}

// Main encoding routine.
/*It writes the metadata first, then the hidden secret data, and finally copies
the remaining original image bytes to preserve the visual image.*/
Status do_encoding(EncodeInfo *encInfo)
{
    if(open_files_for_encoding(encInfo) == e_failure)
    {
        printf("Error: Failed to open files\n");
        return e_failure;
    }

    printf("Open file successfull\n");

    printf("Enter the magic string to be encoded: ");
    scanf(" %[^\n]", encInfo->magic_string);

    if(check_capacity(encInfo) == e_failure)
        return e_failure;

    printf("Check capacity successfull\n");

    if(copy_bmp_header(encInfo->fptr_src_image,
                       encInfo->fptr_stego_image) == e_failure)
        return e_failure;

    printf("Copy bmp header Successfull\n");

    if(encode_size_of_MS(encInfo) == e_failure)
        return e_failure;

    printf("Encoded magic string size Successfully\n");

    if(encode_magic_string(encInfo->magic_string, encInfo) == e_failure)
        return e_failure;

    printf("Encode magic string Successfull\n");

    if(encode_secret_file_extn(encInfo->extn_secret_file, encInfo) == e_failure)
        return e_failure;

    if(encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_failure)
        return e_failure;

    printf("Encoded secret file size Successfully\n");

    if(encode_secret_file_data(encInfo) == e_failure)
        return e_failure;

    printf("Encoded secret file data Successfully\n");

    if(copy_remaining_img_data(encInfo->fptr_src_image,
                               encInfo->fptr_stego_image) == e_failure)
        return e_failure;

    printf("Copy remaining image data Successfully\n");

    fclose(encInfo->fptr_src_image);
    fclose(encInfo->fptr_secret);
    fclose(encInfo->fptr_stego_image);
    
    return e_success;
}