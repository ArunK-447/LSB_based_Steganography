#include <stdio.h>
#include "encode.h"
#include "decode.h"
#include "types.h"
#include<string.h>

#define reset   "\033[0m"
#define red     "\033[1;31m"
#define green   "\033[1;32m"
#define yellow  "\033[1;33m"
#define blue    "\033[1;34m"
#define magneta "\033[1;35m"
#define cyan    "\033[1;36m"
#define white   "\033[1;37m"


OperationType check_operation_type(char *argv[]) //function to check the user want to encode or decode
{
    if(strcmp(argv[1],"-e")==0) //comparing the argument to -e
    {
        return e_encode; //call the encode function
    }
    else if(strcmp(argv[1],"-d")==0) //comparing the argument to -d
    {
        return e_decode; //call decode function
    }
    else //if the user entered -e or -d 
    {
        return e_unsupported; //return 0 to terminate the program with error
    }
}

int main(int argc, char *argv[]) 
{
    
    if(argc<3) //checking the user entered minimum of 3 command line argument
    {
        printf(cyan"======================================================================================\n"reset);
        printf(green"                                   HELP MENU                                   \n"reset);
        printf(cyan"======================================================================================\n"reset);
        printf(yellow"Instructions To Give : \n"reset);
        printf("    "blue"-e <imagefile.bmp> <textfile.txt> <output_image_file.bmp>"reset"      --> To Encode\n");
        printf("    "blue"-d <imagefile.bmp> <textfile.txt>                        "reset"      --> To Decode\n");
        printf(cyan"======================================================================================\n"reset);
        printf(cyan"======================================================================================\n"reset);
    }

    if(check_operation_type(argv) == e_encode) //checking if user entered -e 
    {
        // encodeing
        EncodeInfo encInfo;
        printf(yellow" INFO : You Selected Encode File \n"reset); 
        if(read_and_validate_encode_args(argv,&encInfo) == e_success) //validating the arguments 
        {
            printf(yellow" INFO : Read and validate args was success \n"reset);
            if(do_encoding(&encInfo)==e_success) //validation is correct it calls encoding function
            {
                printf(green" INFO : ENCODING SUCCESS \n"reset);
            }
            else //if any error occurred in encoding process it return 0 with error
            {
                printf(red" INFO : ENCODING FAILURE \n"reset);
            }
        }
        else //if the validation is wrong it return 0 and terminate program with error
        {
            printf(red" INFO : Encoding FAILUR\n"yellow"---> Due to Inalid Arguments"reset);
            return 0;
        }

    }
    else if(check_operation_type(argv) == e_decode) //checking if user entered -e 
    {
        // decodeing
        DecodeInfo dInfo;
        printf(green" INFO : Selected Decode File \n"reset);
        if(read_and_validate_decode_args(argv,&dInfo) == e_success) //validating the arguments 
        {
            printf(green" INFO : Read and validate args was success \n"reset);
            if(do_decoding(&dInfo)==e_success) //validation is correct it calls decoding function
            {
                printf(green" INFO : DECODING SUCCESS \n"reset);
            }
            else //if any error occurred in decoding process it return 0 with error
            {
                printf(red" INFO : DECODING FAILURE \n"reset);
                return 0;
            }
        }
        else //if the validation is wrong it return 0 and terminate program with error
        {
            printf(red".....INFO: DECODING FAILURE.....\n"reset);
            return 0;
        }
    }

    return -1; //exit the program
}
