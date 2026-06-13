#include <stdio.h>
#include<string.h>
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
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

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
    //step1 -> check source file name having .bmp present or not
            // no -> return e_failure
            // yes -> store source file name into encInfo->src_image_fname
    
    if(strstr(argv[2],".bmp")!=NULL)
    {
        encInfo->src_image_fname = argv[2];
    }
    else
    {
        return e_failure;
    }

    //step2 -> check secret file having extn or not
            // no -> return e_failure
            // yes -> store secret file name into encInfo->src_image_fname
    if(strstr(argv[3],".txt")!=NULL)
    {
        encInfo->secret_fname = argv[3];
    }
    else
    {
        return e_failure;
    }

    // step3 -> check optional file is passed or not
            // yes -> check the file having .bmp or not
                    // no -> return e_failure
                    //yes -> store the file name into encInfo->stego_image_fname
            // no -> store default name to encInfo->stego_image_fname = "stego.bmp";
    if(argv[4]!=NULL)
    {
        if(strstr(argv[4],".bmp")!=NULL)
        {
            encInfo->stego_image_fname = argv[4];
        }
        else
        {
            return e_failure;
        }
    }
    else
    {
        encInfo->stego_image_fname = "stego.bmp";
    }

    //step4 -> return e_success
    return e_success;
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
    // step1 -> encInfo->image_capacity =get_image_size_for_bmp(source_file_pointer)
        encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
    // step2 -> find secret file size encInfo -> size_secret_file = get_file_size(secret file pointer)
        encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);
    // step3 -> compare encInfo->image_capacity > 16 + 32 + 32 + 32 + 54 + (encInfo -> size_secret_file * 8)
            //yes -> return e_success
            // no -> return e_failure
        if(encInfo->image_capacity > 16 + 32+ 32 + 32 + 54+ (encInfo -> size_secret_file * 8))
        {
            return e_success;
        }
        else
        return e_failure;
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
   //step1 -> rewind file pointer 0th pos
    rewind(fptr_src_image);
    //step2 -> read 54 bytes from source file(use fread)
    char temp[54];
    fread(temp,1,54,fptr_src_image);
    //step3 -> write the 54 bytes to stego image file(from buffer)
    fwrite(temp,1,54,fptr_dest_image);
    // return e_success
    return e_success;
}

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    //step1 ->  read 8 bytes of buffer from source image
    
    //step2 -> call encode_bytes_to_lsb(magic_string[0], buffer)

    //step3 -> store the buffer to stego image file
            // do this upto magic string size time (step1)

    // return e_success;
    char temp[8];
    for(int i=0;i<strlen(magic_string);i++)
    {
        fread(temp,1,8,encInfo->fptr_src_image);
        if(encode_byte_to_lsb(magic_string[i],temp) == e_success)
        {
            fwrite(temp,1,8,encInfo->fptr_stego_image);
        }
        else
        {
            return e_failure;
        }
    }
    
    return e_success;
}

Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)
{
    char buffer[32];
    //step1 -> read 32 bytes of buffer from source image
    fread(buffer,1,32,encInfo->fptr_src_image);
   
    //step2 -> call encode_size_to_lsb(file_size, buffer)
    encode_size_to_lsb(size,buffer);
    //step3 -> store the buffer to stego image file
    fwrite(buffer,1,32,encInfo->fptr_stego_image);
    
    // return e_success.
    return e_success;
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    //step1 -> read 8 bytes of buffer from source image file
    
    //step2 -> call encode_byte_to_lsb(file_extn[0], buffer)

    //step3 -> store the buffer into stego image file
            // repeat this upto size of extn size

    for(int i=0;i < strlen(file_extn);i++)
    {
        char buffer[8];
        fread(buffer,1,8,encInfo->fptr_src_image);
        encode_byte_to_lsb(file_extn[i], buffer);
        fwrite(buffer,1,8,encInfo->fptr_stego_image);
    }

    // return e_success
    return e_success;
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    //step1 -> read 32 bytes of buffer from source image
    char buffer[32];
    fread(buffer,1,32,encInfo->fptr_src_image);
    
    //step2 -> call encode_size_to_lsb(file_size, buffer)
    encode_size_to_lsb(file_size,buffer);
    
    //step3 -> store the buffer to stego image file
    fwrite(buffer,1,32,encInfo->fptr_stego_image);
    
    // return e_success.
    return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    //step1 -> read the secret data into one data_buffer
    rewind(encInfo->fptr_secret);
    fread(encInfo->secret_data,1,encInfo->size_secret_file,encInfo->fptr_secret);
    
    for(int i=0;i<encInfo->size_secret_file;i++)
    {
        char buffer[8];
        //step2 -> read 8 bytes of buffer from source image file
        fread(buffer,1,8,encInfo->fptr_src_image);

        //step3 -> call encode_byte_to_lsb(data_buffer[0], buffer)
        encode_byte_to_lsb(encInfo->secret_data[i], buffer);

        //step4 -> store the buffer into stego image file
            // repeat this upto size of secret file(step2)
        fwrite(buffer,1,8,encInfo->fptr_stego_image);
    }
    
    // return e_success.
    return e_success;
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    int ch;
    // run a loop upto reaching EOF
    // read buffer from source image file
    // store into stego image file.
    while((ch=getc(fptr_src))!=EOF)
    {
        putc(ch,fptr_dest);
    }
    
    // return e_success.
    return e_success;

}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
   // logic to encode the data.
    char bit;
    for(int i=7;i>=0;i--)
    {
        bit = (unsigned)(data & (1<<i))>>i;
        image_buffer[7-i] = image_buffer[7-i] & ~1;
        image_buffer[7-i] = image_buffer[7-i] | bit;
    }
    return e_success;

}

Status encode_size_to_lsb(int size, char *imageBuffer)
{
    // logic to encode the size.
    char bit;
    for(int i=0;i<32;i++)
    {
        bit = (unsigned)(size & (1<<(31-i)))>>(31-i);
        imageBuffer[i] = imageBuffer[i] & ~1;
        imageBuffer[i] = imageBuffer[i] | bit;
    }
    return e_success;
}

Status do_encoding(EncodeInfo *encInfo)
{
    //step1 -> call open file(encInfo)
            // e_failure -> print error msg and return e_failure
            // e_success -> print success msg goto next step
            if(open_files(encInfo) == e_failure)
            {
                printf("Error: Files opening failed\n");
                return e_failure;
            }
            else{
                printf("Files opened successfully\n");
            }

    // step2 -> call check_capacity(encInfo)
            // e_failure -> print error msg and return e_failure
            // e_success -> print success msg goto next step
            if(check_capacity(encInfo) == e_failure)
            {
                printf("Error: Insufficient %s file size for encoding %s file data\n", encInfo->src_image_fname, encInfo->secret_fname);
                return e_failure;
            }
            else{
                printf("Capacity check successful\n");
            }

    // step3 -> call copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image);
            // print success msg and goto next step
            if(copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_success)
            {
                printf("Copy bmp header successful\n");
            }
            else
            {
                printf("Copy bmp header Failed\n");
                return e_failure;
            }

    // step4 -> call encode_magic_string(MAGIC_STRING,encInfo)
            // print success msg and goto next step
            if(encode_magic_string(MAGIC_STRING,encInfo)==e_success)
            {
                printf("Magic string encoded successfully\n");
            }
            else
            {
                printf("Magic string encoding failed\n");
                return e_failure;
            }

    // step5 -> call encode_secret_file_extn_size(strlen(encInfo -> extn_secret_file), encInfo)
            // print success msg and goto next step
            strcpy(encInfo->extn_secret_file ,strchr(encInfo->secret_fname,'.'));
            
            if(encode_secret_file_extn_size(strlen(encInfo -> extn_secret_file), encInfo) == e_success)
            {
                printf("%ld\n",strlen(encInfo -> extn_secret_file));
                printf("Secret file extension size encoded successfully\n");
            }
            else
            {
                printf("Secret file extension size encoding failed\n");
                return e_failure;
            }
    // step6 -> call encode_secret_file_extn(encInfo -> extn_secret_file, encInfo)
            // print success msg and goto next step
            if(encode_secret_file_extn(encInfo -> extn_secret_file, encInfo) == e_success)
            {
                printf("Secret file extension encoded successfully\n");
            }
            else
            {
                printf("Secret file extension encoding failed\n");
                return e_failure;
            }
    //step7 -> call encode_secret_file_size(encInfo -> size_secret_file, encInfo)
            // print success msg and goto next step
            if(encode_secret_file_size((encInfo -> size_secret_file), encInfo) == e_success)
            {
                printf("Secret file size encoded successfully\n");
            }
            else
            {
                printf("Secret file size encoding failed\n");
                return e_failure;
            }
    //step8 -> call encode_secret_file_data(encInfo)
            // print success msg and goto next step
            if(encode_secret_file_data(encInfo) == e_success)
            {
                printf("Secret file data encoded successfully\n");
            }
            else
            {
                printf("Secret file data encoding failed\n");
                return e_failure;
            }

    //step9 -> call copy_remaining_img_data(pass two file pointers)
            // print success msg and goto next step
            if(copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_success)
            {
                printf("Remaining image data copied successfully\n");
            }
            else
            {
                printf("Remaining image data copying failed\n");
                return e_failure;
            }

    //step10 -> return e_seccess.
            return e_success;

}
