# LSB Image Steganography in C
## Project Overview
LSB Image Steganography is a C programming project that implements data hiding using the Least Significant Bit (LSB) technique.The application allows users to hide a secret file inside a BMP (Bitmap) image and retrieve the hidden file later without making noticeable visual changes to the original image.
The project supports two operations:
1. Encoding: Hides a secret file inside a BMP image and generates a stego image.
2. Decoding: Extracts the hidden secret file from the stego image and reconstructs the original data.

## Features
1. Encode secret files into BMP images.
2. Decode and extract hidden files from stego images.
3. Uses the Least Significant Bit (LSB) technique.
4. Supports command-line arguments.
5. Handles file operations using C file handling functions.
6. Uses bitwise operations to embed and extract data.

## Technologies
### Programming Language: C
### Image Format: BMP
### Concepts Used:
1. Pointers
2. File Handling
3. Structures
4. Dynamic Memory Allocation
5. Bitwise Operators
6. Command-Line Arguments

## Project Structure
### LSB-Image-Steganography/
1. test_encode.c       # Main function and operation selection
2. encode.c            # Encoding implementation
3. encode.h            # Encoding structure and function declarations
4. decode.c            # Decoding implementation
5. decode.h            # Decoding structure and function declarations
6. common.h            # Common definitions
7. types.h             # User-defined data types and status enums
8. beautiful.bmp       # Sample input BMP image
9. .gitignore          # Files excluded from Git
10. README.md          # Project documentation

## How to Run the Program

### Encoding
Use the following command to hide a secret file inside a BMP image:

./steganography -e beautiful.bmp secret.txt stego.bmp

### Decoding
Use the following command to extract the hidden data:

./steganography -d stego.bmp

## Error Handling
1. Invalid command-line arguments.
2. Unsupported operation.
3. Unable to open input or output files.
4. Insufficient image capacity.
5. Invalid or missing magic string.
6. Memory allocation failure.
7. File read or write failure.

## Learning Outcomes
1. Understanding the LSB image steganography technique.
2. Working with BMP image files.
3. Implementing bitwise data manipulation.
4. Reading and writing binary files using C.
5. Using pointers and structures.
6. Managing memory dynamically.
7. Implementing modular C programming.
8. Handling command-line arguments.
9. Developing encoding and decoding logic.

## Author
Chile Vasudev












