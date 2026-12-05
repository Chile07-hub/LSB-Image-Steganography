# LSB Image Steganography in C
## Project Overview
LSB Image Steganography is a C programming project that implements data hiding using the Least Significant Bit (LSB) technique.The application allows users to hide a secret file inside a BMP (Bitmap) image and retrieve the hidden file later without making noticeable visual changes to the original image.
The project supports two operations:
1. Encoding: Hides a secret file inside a BMP image and generates a stego image.
2. Decoding: Extracts the hidden secret file from the stego image and reconstructs the original data.

## Features
Encode secret files into BMP images.
Decode and extract hidden files from stego images.
Uses the Least Significant Bit (LSB) technique.
Supports command-line arguments.
Handles file operations using C file handling functions.
Uses bitwise operations to embed and extract data.
