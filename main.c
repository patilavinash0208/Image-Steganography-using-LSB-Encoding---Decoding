/*
    Name : Avinash Patil
    Batch: 25036A
    Date : 17/02/2026

    Description :
    Encoding secret data in bmp image and generate an output stego image.
    Decoding stego image,extract hidden data and writing that data in an output file.
*/
#include <stdio.h>
#include<string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

OperationType check_operation_type(char *);

int main(int argc, char *argv[])
{
    //step1 -> check_operation_type(argv[1])
    int ret = check_operation_type(argv[1]);
    //step2 -> check the return value == e_encode
            //declare structure variable EncodeInfo encInfo
            //--> read_and_validate_encode_args(pass command line arg, &encInfo) == e_success or e_failure
            // e_failure -> print error msg and stop the program
            // e_success -> next step.
        // call do_encoding(&encInfo);
            //e_failure -> print error msg and stop the program
    
    //step3 -> return value == e_decode
            // //declare structure variable DecodeInfo decInfo
            //--> read_and_validate_decode_args(pass command line arg, &decInfo) == e_success or e_failure
            // e_failure -> print error msg and stop the program
            // e_success -> next step.
        // call do_decoding(&decInfo);
            //e_failure -> print error msg and stop the program
    //step4 -> return value == e_unsupported
            // --> print invalid arg
            // -e -> encode
            // -d  -> decode
    
    if(ret == e_encode)
    {
        EncodeInfo encInfo;
        if(argc < 4 || argc>5)
        {
            printf("ERROR: Invalid number of arguments\n");
            return 0;
        }

        if(read_and_validate_encode_args(argv, &encInfo) == e_success)
        {
            if(do_encoding(&encInfo) == e_failure)
            {
                printf("ERROR: Encoding failed\n");
                return 0;
            }
            else
            {
                printf("Encoding done successfully\n");
                return 0;
            }
        }
        else
        {
            printf("ERROR: Invalid arguments\n");
            return 0;
        }

    }
    else if(ret == e_decode)
    {
        DecodeInfo decInfo;
        if(argc<3 || argc>4)
        {
            printf("ERROR: Invalid number of arguments\n");
            return 0;  
        }

        if(read_and_validate_decode_args(argv, &decInfo) == e_success)
        {
            if(do_decoding(&decInfo) == e_success)
            {
                printf("Decoding done successfully\n");
                return 0;
            }
            else
            {
                printf("ERROR: Decoding failed\n");
                return 0;
            }
        }
        else
        {
            printf("ERROR: Invalid arguments\n");
            return 0;
        }
    }
    else
    {
        printf("ERROR: Invalid operation type!\n");
        return 0;
    }
}

OperationType check_operation_type(char *symbol)
{
    //step1 -> check it is -e or -d 
    // if it is -e return e_encode
    // else if it is -d rteun e_decode
    // else return e_unsuported
    if(strcmp(symbol,"-e")==0)
    {
        return e_encode;
    }
    else if(strcmp(symbol,"-d")==0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}
