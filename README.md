# LSB Image Steganography

A command-line tool written in C that implements **LSB (Least Significant Bit) Steganography** — a technique for hiding secret data inside a BMP image without noticeably changing its appearance.

## Overview

The project supports two operations:

1. **Encoding (Hiding data)**
   A secret file (text, C source, shell script, etc.) is hidden inside a BMP image by modifying the least significant bit of each pixel byte. The resulting "stego image" looks visually identical to the original.

2. **Decoding (Extracting data)**
   The hidden secret file is retrieved from a stego image by reading the same LSBs and reconstructing the original data.

### Additional Features
- Uses a magic string (`$$`) embedded in the image to verify it's a valid stego image before decoding
- Encodes the secret file's extension and size along with its data, so the extracted file is reconstructed correctly
- Checks that the source image has enough capacity to hold the secret data before encoding
- Clear `INFO` and `Error` logs at each stage

## Project Structure

```
complete_stego/
├── main.c          # Entry point — parses command-line args, dispatches encode/decode
├── encode.c/.h      # Encoding logic (hide secret file inside a BMP)
├── decode.c/.h      # Decoding logic (extract secret file from a BMP)
├── common.h        # Shared constants (magic string)
├── types.h           # Shared enums (Status, OperationType)
├── beautiful.bmp  # Sample source image
├── default.bmp     # Sample source image
├── hai.bmp             # Sample source image
├── secret.txt        # Sample secret file to hide
├── prash.txt          # Sample secret file to hide
├── a.out                # Prebuilt Linux binary
└── a.exe                # Prebuilt Windows binary
```

## How It Works

- A BMP file stores pixel data as bytes (one per color channel). Each byte's least significant bit can be changed with almost no visible effect on the image.
- To hide data, each bit of the secret file (plus a magic string, the file extension, and the file size) is written into the LSB of successive image bytes.
- To recover data, the program reads the LSB of each relevant image byte and reassembles the original bits.
- Image capacity is calculated as `width × height × 3` bytes (3 bytes per pixel for BGR), read from the BMP header at offset 18.

## Building

Compile all source files together:

```bash
gcc main.c encode.c decode.c -o stego
```

(Prebuilt `a.out` for Linux and `a.exe` for Windows are already included, if you'd rather not compile.)

## Usage

**Encoding** — hide a secret file inside a BMP image:
```bash
./stego -e <source_image.bmp> <secret_file> <output_image.bmp>
```
Example:
```bash
./stego -e beautiful.bmp secret.txt encoded.bmp
```

**Decoding** — extract a hidden file from a stego image:
```bash
./stego -d <stego_image.bmp> <output_file>
```
Example:
```bash
./stego -d encoded.bmp extracted_secret.txt
```

### Notes on valid inputs
- The source/stego image must have a `.bmp` extension.
- The secret file must have a `.txt`, `.c`, or `.sh` extension.
- Encoding fails if the source image doesn't have enough capacity to hold the secret file's magic string, extension, size, and data.

## Learning Outcomes

This project demonstrates:
- File handling in C
- Bitwise operations and masking
- Binary data manipulation within image files
- A real-world application of data hiding and basic information security concepts

## Author

P. Prashanth
