#include <stdio.h>
#include <stdlib.h>
#include "encode.h" 
#include <string.h>
#include "decode.h"
#include "types.h"
#include "common.h"

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
     char *dot;

    if(argv[2] == NULL)
    {
        printf(".bmp is not present.\n");
        return e_failure;
    }
    else
    {
       dot = strrchr(argv[2],'.');
       if(dot == NULL || strcmp(dot,".bmp") != 0)
       {
           return e_failure;
       }
       decInfo->stego_image_fname = argv[2];
    }

    if(argv[3] == NULL)
    {
       decInfo->Dsecret_fname = "d_secret";
        printf("INFO : No output filename provided.Default file name -> %s\n",decInfo->Dsecret_fname);
    }
    else if(strrchr(argv[3],'.') != NULL )
    {
        dot = strrchr(argv[3],'.');
        if (dot != NULL)
       *dot = '\0';
       decInfo->Dsecret_fname = argv[3];
       printf("INFO : Output file name provided (without extension): %s\n",decInfo->Dsecret_fname);

    }
    else
    {
       decInfo->Dsecret_fname = argv[3];
       printf("INFO : Output file name provided: %s\n",decInfo->Dsecret_fname);
    }

    return e_success;
}

/* Get File pointers for i/p and o/p files */
Status D_open_files(DecodeInfo *decInfo)
{
      decInfo -> fptr_stego_image = fopen( decInfo -> stego_image_fname,"r");

      if( decInfo ->fptr_stego_image == NULL )
      {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_image_fname);
        return e_failure;
      }
      return e_success;

}

/* Decode a byte into LSB of image data array */
Status decode_lsb_to_byte(char *data, char *image_buffer)
{
    unsigned char ch = 0;
    for(int i = 0; i <= 7; i++)
    {
        ch = (ch << 1) | (image_buffer[i] & 1);
    }
    *data = ch; 

    return e_success;
}

/* Store Magic String */
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo)
{
    
    
//check the magic_string is encoded or not
    if (magic_string == NULL || decInfo == NULL || decInfo-> fptr_stego_image == NULL) 
    {
        fprintf(stderr, "ERROR: Invalid input to decode_magic_string\n");
        return e_failure;
    }

    // Skip BMP header
    if (fseek(decInfo-> fptr_stego_image, 54, SEEK_SET) != 0) 
    {
        fprintf(stderr, "ERROR: fseek failed in decode_magic_string\n");
        return e_failure;
    }
    //find string length
    size_t len = strlen(magic_string);
    char *decoded_str = malloc(len + 1);
    if (decoded_str == NULL) 
    {
        fprintf(stderr, "ERROR: Memory allocation failed\n");
        return e_failure;
    }

    for (size_t i = 0; i < len; i++) 
    {
        unsigned char decoded_char;
        char buffer[8];

        // Read 8 bytes into buffer
        if (fread(buffer, 1, 8, decInfo-> fptr_stego_image) != 8) 
        {
            fprintf(stderr, "ERROR: Unable to read 8 bytes for magic string decoding at pos %zu\n", i);
            free(decoded_str);
            return e_failure;
        }

        // Decode using buffer
        if (decode_lsb_to_byte(&decoded_char, buffer) != e_success) 
        {
            fprintf(stderr, "ERROR: decode_byte_from_lsb failed at magic string pos %zu\n", i);
            free(decoded_str);
            return e_failure;
        }
        //store the string
        decoded_str[i] = (char)decoded_char;
    }

    decoded_str[len] = '\0';
   //compare the magic_string matched to the encoded magic or not
    if (strcmp(decoded_str, magic_string) != 0)
    {
        fprintf(stderr, "ERROR: Magic string mismatch (expected \"%s\", got \"%s\")\n",
                magic_string, decoded_str);
        free(decoded_str);
        return e_failure;
    }

    printf("INFO : Magic string matched successfully: %s\n", decoded_str);
    free(decoded_str);
    return e_success;
}

// Decode a size to lsb
Status decode_lsb_to_size(int *size, char *imageBuffer)
{
    *size = 0;
   for(int i = 0; i < 32 ; i++)
      {
        *size = (*size << 1) | (imageBuffer[i] & 1);
      }
      return e_success;
}

Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    char buffer[32];
    fread(buffer, 32, 1, decInfo->fptr_stego_image);
    decode_lsb_to_size(&decInfo->extn_size, buffer);

    printf("INFO : Decoded extension size = %d\n", decInfo->extn_size);
    return e_success;
}
/* Decode secret file extenstion */
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
  char buffer[8], ch;
  for(size_t i = 0; i < decInfo -> extn_size; i++)
  {
    fread(buffer , 8 , 1, decInfo -> fptr_stego_image);
    decode_lsb_to_byte(&ch,buffer);
    decInfo ->extn[i] = ch;
  }
   decInfo->extn[decInfo->extn_size] = '\0';
  return e_success;
}

/* Decode secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo)
{
   char buffer[32];
   fread(buffer, 32, 1, decInfo -> fptr_stego_image);
   decode_lsb_to_size((int *)&decInfo -> size_dsecret_file, buffer);

  // decInfo -> size_dsecret_file;

   return e_success;
}

/* Decode secret file data*/
Status decode_secret_file_data(DecodeInfo *decInfo)
{
   decInfo -> fptr_dsecret = fopen(decInfo -> Dsecret_fname, "w");
   if(decInfo -> fptr_dsecret == NULL)
   {
      perror("fopen");
      return e_failure;
   }

   char buffer[8];
   unsigned char ch;
   for(size_t i = 0; i < decInfo -> size_dsecret_file ; i++)
   {
       fread(buffer, 8, 1, decInfo->fptr_stego_image);
       ch = 0;
       decode_lsb_to_byte((char *)&ch, buffer);
       fwrite(&ch, 1, 1, decInfo->fptr_dsecret);
   }
   
   fclose(decInfo -> fptr_dsecret);
   return e_success;

}

/* Perform the Decoding */
Status do_decoding(DecodeInfo *decInfo)
{
    //open file
    if((D_open_files(decInfo) )== e_failure)
    {
        //print the error msg
        //return d_failure
        printf("INFO : FILES not opened\n");
        return e_failure;

    }
    else
    {
        //print the success
        printf("INFO : FILES opened successfully\n");
    }

    //decode magic string
    if(decode_magic_string(MAGIC_STRING,decInfo) == e_failure)
   {
        //print the erro msg
        //return d_failure
        printf("INFO : The magic string not MATCHED \n");
        return e_failure;
    }
    else
    {
        //print the success msg
        printf("INFO : Decode MAGIC STRING successfully\n");
    }  
    
      // decode secret file etxn size
    if (decode_secret_file_extn_size(decInfo) == e_failure)
    {
        printf("INFO:Decode secret file extension size is FAILED\n");
        return e_failure;
    }
    else
    {
        printf("INFO : Decode secret file extension size successfully\n");
    }
    
    //decode secret file extn
    if (decode_secret_file_extn(decInfo) == e_failure)
    {
        printf("INFO:Decode secret file extension is FAILED\n");
        return e_failure;
    }
    else
    {
        printf("INFO : Decode secret file extension successfully\n");
    }

    //strcat(decInfo -> secret_fname, ".");
    strcat(decInfo -> Dsecret_fname, decInfo -> extn);

    //decode secret file size
    if(decode_secret_file_size(decInfo) == e_failure)
    {
        printf("Secret file size\n\n\n%ld\n", decInfo -> size_dsecret_file);
        printf("INFO : Decode secret file size is failed...\033[0m\n");
        return e_failure;
    }
    else
    {
        printf("INFO : Decode  secret file size succeesfully\n");
    }

    //decode secret file data
    if(decode_secret_file_data(decInfo) == e_failure)
    {
        printf("INFO : Decode secret file data is failed...\033[0m\n");
        return e_failure;
    }
    else
    {
        printf("INFO : Decode secret file data successfully \n");
    }

    //close the src_image_fname
    fclose(decInfo -> fptr_stego_image);
    

    return e_success;
 }