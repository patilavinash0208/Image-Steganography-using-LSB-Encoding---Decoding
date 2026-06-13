#include <stdio.h>
#include<string.h>
#include "decode.h"
#include "types.h"
#include "common.h"

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    //step1 -> check stego file name having .bmp present or not
            // no -> return e_failure
            // yes -> store stego file name into decInfo->stego_image_fname
    if(strstr(argv[2],".bmp")!=NULL)
    {
        decInfo->stego_image_fname = argv[2];
    }
    else
    {
        return e_failure;
    }

    //step2 -> check optional file is passed or not
            // yes -> store the file name without extn into decInfo->secret_fname
            // no -> store default name to decInfo->secret_fname = "output";
    if(argv[3] != NULL)
    {
        strcpy(decInfo->secret_fname , strtok(argv[3],"."));
    }
    else
    {
        strcpy(decInfo->secret_fname ,"output");
    }

    //step3 -> return e_success
    return e_success;
}

Status open_files_dec(DecodeInfo *decInfo)
{
    // Stego Image file
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "r");
    
    // Do Error handling
    if (decInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_image_fname);

        return e_failure;
    }

    // No failure return e_success
    return e_success;
}

Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo)
{
    char buffer[8];
    //skip first 54 bytes of header
    fseek(decInfo->fptr_stego_image,54,SEEK_SET);
    
    //run a loop till length of magic string
    for(int i=0; i < strlen(magic_string);i++)
    {
        //read 8 bytes from stego image store in buffer
        fread(buffer,1,8,decInfo->fptr_stego_image);
        
        //decode buffer data and return a char from that func and check if that character matches with magic string character
            //-> no ->return e_failure;
            //-> yes ->repeat the process
        if(decode_byte_to_lsb(buffer) != magic_string[i])
        {
            return e_failure;
        }
    }

    //return e_success
    return e_success;
}

char decode_byte_to_lsb( char *image_buffer)
{
    // logic to decode the data.
    char c=0;
    for(int i=0;i<8;i++)
    {
        // c = ((image_buffer[i] & (1<<0))<<(7-i)) | c;
        c = c<<1;
        c |= (image_buffer[i]&1);
    }
    return c;
}

unsigned int decode_size_to_lsb( char *image_buffer)
{
    // logic to decode the size.
    unsigned int size=0;
    for(int i=0;i<32;i++)
    {
        // size = ((image_buffer[i] & (1<<0))<<(31-i)) | size;
        size = size << 1;
        size |= (image_buffer[i]&1);
    }
    return size;
}

Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    char buffer[32];
    //read 32 bytes from stego image and store in buffer
    fread(buffer,1,32,decInfo->fptr_stego_image);

    //decode the buffer data and return size from func and store it in decInfo->extn_size
    decInfo->extn_size = decode_size_to_lsb(buffer);
    // printf("%u\n",decInfo->extn_size);

    //return e_success
    return e_success;
}

Status decode_secret_file_extn( DecodeInfo *decInfo)
{
    char buffer[8];
    int i;
    //run a loop till extn_size
    for( i=0; i < decInfo->extn_size; i++)
    {
        //read 8 bytes from stego image and store in buffer
        fread(buffer,1,8,decInfo->fptr_stego_image);
        //decode buffer data and return a char from that func and store that char in decInfo->extn_secret_file[i]
        decInfo->extn_secret_file[i] = decode_byte_to_lsb(buffer);

    }
    //store last character as null character
    decInfo->extn_secret_file[i] = '\0';

    // printf("%s\n",decInfo->extn_secret_file);
    return e_success;
}

Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char buffer[32];
    //read 32 bytes from stego image and store in buffer
    fread(buffer,1,32,decInfo->fptr_stego_image);
    //decode the buffer data and return size from func and store it in decInfo->size_secret_file
    decInfo->size_secret_file = decode_size_to_lsb(buffer);
    // printf("%lu\n",decInfo->size_secret_file);

    return e_success;
}

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char buffer[8];
    //run a loop till decInfo->size_secret_file
    for(int i=0; i < decInfo->size_secret_file; i++)
    {
        //read 8 bytes from stego image and store in buffer
        fread(buffer,1,8,decInfo->fptr_stego_image);
        //decode buffer data and return a char from that func and store that char in decInfo->secret_data[i]
        decInfo->secret_data[i] = decode_byte_to_lsb(buffer);
        // printf("%c",decInfo->secret_data[i]);
    }

    //write decInfo->secret_data into decInfo->fptr_secret
    fwrite(decInfo->secret_data,1,decInfo->size_secret_file,decInfo->fptr_secret);
    return e_success;
}

Status do_decoding(DecodeInfo *decInfo)
{
    if(open_files_dec(decInfo) == e_success)
    {
        printf("Files opened successfully\n");
    }
    else
    {
        printf("Files opening failed\n");
        return e_failure;
    }

    if(decode_magic_string(MAGIC_STRING, decInfo) == e_success)
    {
        printf("Magic string decoded successfully\n");
    }
    else
    {
        printf("Magic string decoding failed\n");
        return e_failure;
    }

    if(decode_secret_file_extn_size(decInfo) == e_success)
    {
        printf("Extension length decoded successfully\n");
    }
    else
    {
        printf("Extension length decoding failed\n");
        return e_failure;
    }

    if(decode_secret_file_extn( decInfo) == e_success)
    {
        printf("Secret file extension decoded successfully\n");
    }
    else
    {
        printf("Secret file extension decoding failed\n");
        return e_failure;
    }

    //concatenating secret file extn with the secretfile name and opening secret file

    strcat(decInfo->secret_fname,decInfo->extn_secret_file);
    // printf("%s\n",decInfo->secret_fname);
    decInfo->fptr_secret = fopen(decInfo->secret_fname,"w");
    printf("%s file opened successfully\n",decInfo->secret_fname);

    if(decode_secret_file_size(decInfo) == e_success)
    {
        printf("Secret file size decoded successfully\n");
    }
    else
    {
        printf("Secret file size decoding failed\n");
        return e_failure;
    }

    if(decode_secret_file_data(decInfo) == e_success)
    {
        printf("Secret file data decoded successfully\n");
    }
    else
    {
        printf("Secret file data decoding failed\n");
        return e_failure;
    }

    return e_success;
}