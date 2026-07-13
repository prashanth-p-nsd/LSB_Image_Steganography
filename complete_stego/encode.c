#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "common.h"

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
   // printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
   // printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

uint get_file_size(FILE *fptr)
{
    // Find the size of secret file data
    fseek(fptr,0,SEEK_END);
    return ftell(fptr);
}

/*
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    char *dot ;
    //check whether the file name  is there or not (before.)
    if(argv[2] == NULL)
    {
        return e_failure;
    }
    else
    {
       dot = strrchr(argv[2],'.');
       if(dot == NULL || strcmp(dot,".bmp") != 0)
       {
           return e_failure;
       }
       else
       {
         encInfo -> src_image_fname = argv[2];
       }
    }
    //check the src file is having (.bmp) or not
    // encInfo -> src_image_frame = argv[2]
    //return failure

    //check whether the file name  is there or not (before.)
     if(argv[3] == NULL)
    {
        return e_failure;
    }
    else
    {
       dot = strrchr(argv[3],'.');
       if(dot == NULL || strcmp(dot,".txt") != 0 && strcmp(dot,".c") != 0 && strcmp(dot,".sh"))
       {
           return e_failure;
       }
       else
       {
        encInfo -> secret_fname = argv[3];
       }
    }
    //check the src file is having (.txt) or not
    // encnfo -> secret_fname = argv[3]
    //return failure

    //check whether the argv[4] is having NULL or not
      if(argv[4] == NULL)
    {
        //encInfo -> stego_image_frame = "default.bmp";
        encInfo -> stego_image_fname = "default.bmp";
        //printf("INFO : No file is provided.default file name \n");
    }
    else
    {
        //check whether the file name is there or not(before.)
       dot = strrchr(argv[4],'.');
        //check the src file is having (.bmp) or not
       if(dot == NULL || strcmp(dot,".bmp") != 0)
       {
           return e_failure;
       }
       else
       {
        //encInfo -> stego_image_fname = argv[4]
         encInfo ->stego_image_fname = argv[4];
       }
    }

    return e_success;
    //return failure
    //return e_success
}

Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

        return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

        return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

        return e_failure;
    }

    // No failure return e_success
    return e_success;
}

Status check_capacity(EncodeInfo *encInfo)
{
    encInfo -> image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
    encInfo -> size_secret_file = get_file_size(encInfo -> fptr_secret);

    char * extn = strstr(encInfo -> secret_fname,".txt");
    int extn_size = strlen(extn);
    int total_bytes = 54 + (strlen(MAGIC_STRING)*8) + 32 + strlen(encInfo -> extn_secret_file)*8 + 32 +(encInfo -> size_secret_file * 8);

    if(encInfo -> image_capacity > total_bytes)
    return e_success;
    else 
    return e_failure;
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char buffer[54];
    rewind(fptr_src_image);

    fread(buffer,54,1,fptr_src_image);
    fwrite(buffer,54,1,fptr_dest_image);

    if(ftell(fptr_src_image)==ftell(fptr_dest_image))
    return e_success;
    else
    return e_failure;
}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    char buffer[8];
    for (size_t i = 0; i < strlen(magic_string); i++)
    {
        fread(buffer, 8, 1, encInfo -> fptr_src_image);
        encode_byte_to_lsb(magic_string[i], buffer);
        fwrite(buffer, 8, 1, encInfo -> fptr_stego_image);
    }
    return e_success;
}
Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)
{
     char buffer[32];
    fread(buffer, 32, 1, encInfo -> fptr_src_image);
    encode_size_to_lsb(size, buffer);
    fwrite(buffer, 32, 1, encInfo -> fptr_stego_image);
   return e_success ;
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
     char buffer[8];
    for (size_t i = 0; i < strlen(file_extn); i++)
    {
        fread(buffer, 8, 1, encInfo -> fptr_src_image);
        encode_byte_to_lsb(file_extn[i], buffer);
        fwrite(buffer, 8, 1, encInfo -> fptr_stego_image);
    }
    return e_success;
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
       char buffer[32];
    fread(buffer, 32, 1, encInfo -> fptr_src_image);
    encode_size_to_lsb(file_size, buffer);
    fwrite(buffer, 32, 1, encInfo -> fptr_stego_image);
    return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    rewind(encInfo -> fptr_secret);
    fread(encInfo -> secret_data, encInfo -> size_secret_file, 1, encInfo -> fptr_secret);
         char buffer[8];
    for (size_t i = 0; i < encInfo -> size_secret_file; i++)
    {
        fread(buffer, 8, 1, encInfo -> fptr_src_image);
        encode_byte_to_lsb(encInfo -> secret_data[i], buffer);
        fwrite(buffer, 8, 1, encInfo -> fptr_stego_image);
    }
    return e_success;
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
      char ch;
    while (fread(&ch, 1, 1, fptr_src) == 1)
    {
        fwrite(&ch, 1, 1, fptr_dest);
    }
    return e_success;
}

Status encode_byte_to_lsb(char data, char *imageBuffer)
{
     for(int i = 0; i < 8; i++)
     {
      imageBuffer[i] = (imageBuffer[i] & (~1)) | ((data >> (7 - i)) & 1);
     }
     return e_success;
}

Status encode_size_to_lsb(int size, char *imageBuffer)
{
     for(int i = 0; i < 32; i++)
     {
      imageBuffer[i] = imageBuffer[i] & (~1) | (size >>(31 - i)) & 1;
     }
     return e_success;
}

Status do_encoding(EncodeInfo *encInfo)
{
      //Call the open_files(encInfo)                            
    if (open_files(encInfo) == e_success)
    printf("INFO : Files opened successfully \n");
    else
    {
        printf("INFO : FILES not opened \n");
     return e_failure;
    }
     

    //Call the check_capacity(encInfo)
    if (check_capacity(encInfo) == e_failure)
    {
        printf("Error: Image doesn't have enough capacity to encode secret file.\n");
        return e_failure;
    }
    else 
      printf("INFO : Image has enough capacity to encode secret file\n");

    //Call the copy_bmp_header(src_file, dest_file)
    if (copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
        return e_failure;
    else
       printf("INFO : BMP header copied successfully\n");

    //call the encode_magic_string(MAGIC_STRING, encInfo)
    if (encode_magic_string(MAGIC_STRING, encInfo) == e_failure)
        return e_failure;
    else
       printf("INFO : Magic string encoded successfully\n");

    // Encode extension size
    char *extn = strrchr(encInfo->secret_fname, '.');

    if(encode_secret_file_extn_size(strlen(extn), encInfo) == e_failure)
      return e_failure;
    else
    printf("INFO : Secret file extension size encoded successfully\n");

    // Encode extension
    if(encode_secret_file_extn(extn, encInfo) == e_failure)
     return e_failure;
    else
       printf("INFO : Secret file extension encoded successfully\n");

    // Encode file size
    if(encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_failure)
      return e_failure;
    else
     printf("INFO : Secret file size encoded successfully\n");

    // Encode file data
    if(encode_secret_file_data(encInfo) == e_failure)
      return e_failure;
    else
     printf("INFO : Secret file data encoded successfully\n");

    // Copy remaining image bytes
   if(copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
     return e_failure;
   else 
     printf("INFO : Remaining image data copied successfully\n");


    return e_success;
}
