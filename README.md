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
Programming Language: C
Image Format: BMP
Concepts Used:
1. Pointers
2. File Handling
3. Structures
4. Dynamic Memory Allocation
5. Bitwise Operators
6. Command-Line Arguments

## Project Structure
LSB-Image-Steganography/
│
├── test_encode.c       # Main function and operation selection
│
├── encode.c            # Encoding implementation
├── encode.h            # Encoding structure and function declarations
│
├── decode.c            # Decoding implementation
├── decode.h            # Decoding structure and function declarations
│
├── common.h            # Common definitions
├── types.h             # User-defined data types and status enums
│
├── beautiful.bmp       # Sample input BMP image
├── .gitignore          # Files excluded from Git
└── README.md           # Project documentation











