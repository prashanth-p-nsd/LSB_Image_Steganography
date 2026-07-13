/******************************************************************************
 * Project Title   : LSB Image Steganography
 * Language        : C
 * Description     :
 * ---------------------------------------------------------------------------
 * This project implements the concept of LSB (Least Significant Bit) 
 * Steganography — a technique used to hide secret data inside an image file 
 * without noticeably changing its appearance.
 * 
 * The project supports two main operations:
 * 
 * 1. Encoding (Hiding data)
 *    - A secret file (text, C code, etc.) is hidden inside a BMP image.
 *    - The data is embedded by modifying the least significant bits (LSB) of 
 *      each pixel byte of the image.
 *    - The encoded image (called stego image) visually appears unchanged.
 * 
 * 2. Decoding (Extracting data)
 *    - The hidden secret file is retrieved from the stego image.
 *    - The process reads the same pixel bits and reconstructs the original data.
 * 
 * Additional Features:
 * --------------------
 * - Uses a unique magic string (#*)to identify and verify stego images.
 * - Supports secret file extension and size encoding.
 * - Includes clear INFO and ERROR logs for every stage.
 * - Ensures minimal image distortion by using only the least significant bits.
 * 
 * Example Workflow:
 * -----------------
 *   $ ./stego encode beautiful.bmp secret.txt output.bmp
 *   $ ./stego decode output.bmp extracted_secret.txt
 * 
 * Learning Outcome:
 * -----------------
 * This project helps understand:
 *   - File handling in C
 *   - Bitwise operations and masking
 *   - Binary data manipulation in images
 *   - Real-world application of data hiding and information security
 * 
 * ---------------------------------------------------------------------------*/


#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"
OperationType check_operation_type(char *);

Status error_guide(int count)
{
    printf("Error: Too few arguments provided.\n");
    printf("Usage:\n");
    printf("  To encode: ./a.out -e <source_image.bmp> <secret.txt> <output_image.bmp>\n");
    printf("  To decode: ./a.out -d <stego_image.bmp> <output_text.txt>\n");
    printf("Example:\n");
    printf("  ./a.out -e beautiful.bmp secret.txt encoded.bmp\n");
}

int main(int argc, char *argv[])
{
     OperationType res;
    // Step 1 : Check the argc >= 4 true - > step 2
    if(argc >= 3)
    {
    // Step 2 : Call the check_operation_type(argv[1]) == e_encode )) true - > step 3
      res =  check_operation_type(argv[1]);
      if(res == e_encode )
       {
         // Step 3 : Declare structure variable EncodeInfo enc_info
           EncodeInfo encInfo;
           // Step 4 : Call the read_and_validate_encode_args(argv,&enc_info)== e_success)
           printf("--------------------------------------------------------\n");
           printf("================== SELECTED ENCODING ===================\n");
           printf("--------------------------------------------------------\n");
           //  true -> Step 5 , false - > terminate the program
          if(read_and_validate_encode_args(argv,&encInfo) == e_success)
              {
                  printf("INFO : Validation of input files successful\n");
              }
              else
              {
                printf("Error in validation");
                return e_failure;
              }
              
          // Step 5 : Call the do_encoding (&encInfo);
            if(do_encoding (&encInfo) == e_success)
            {
              printf("--------------------------------------------------------\n");
              printf("✅ INFO : Encoding process completed successfully✅\n");
              printf("--------------------------------------------------------\n");
            }
            
       }
       else if(res == e_decode)
       {
         // Declare structure variable DecodeInfo decInfo
         DecodeInfo decInfo;

           printf("--------------------------------------------------------\n");
           printf("================== SELECTED DECODING ===================\n");
           printf("--------------------------------------------------------\n");

           if(read_and_validate_decode_args(argv,&decInfo) == e_success)
              {
                printf("INFO : Decode validation is successful\n");
              }
              else
              {
                printf("Error in Decode validation\n");
                  return e_failure;
              }
             // Call the do_decoding (&decInfo);
             if(do_decoding(&decInfo) == e_success)
             {
               printf("--------------------------------------------------------\n");
               printf("✅ INFO : Decoding process completed successfully✅\n");
               printf("--------------------------------------------------------\n");
             }
             
       }
       else
       {
          printf("Entered Wrong argument after the ./a.out\n");
          printf("choose -e = encoding\n");
          printf("-d = decoding\n");
       }
    }
    else
    {
       error_guide(argc);
       return e_failure;
    }
}

OperationType check_operation_type(char *symbol)
{
    // Step 1 : Check whether the symbol is -e or not true - > return e_encode false -> Step 2
       if(strcmp(symbol,"-e") == 0)
       {
          return e_encode;
       }
       // Step 2 : Check whether the symbol is -d or not true - > return e_decode false -> return e_unsupported
       else if(strcmp(symbol,"-d") == 0)
       {
        return e_decode;
       }
       else
       {
        return e_unsupported;
       }
    
}
