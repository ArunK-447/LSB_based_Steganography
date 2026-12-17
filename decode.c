#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include "decode.h"
#include "types.h"

#define reset   "\033[0m"
#define red     "\033[1;31m"
#define green   "\033[1;32m"
#define yellow  "\033[1;33m"
#define blue    "\033[1;34m"
#define magneta "\033[1;35m"
#define cyan    "\033[1;36m"
#define white   "\033[1;37m"


Status read_and_validate_decode_args(char *argv[], DecodeInfo *dInfo) //validating arguments
{
    if(strstr(argv[2],".bmp")) //checking .bmp extension
    {
        dInfo->stego_image_fname = argv[2]; //storing the file name 
        if(argv[3] != NULL) //checking user entered the outputfile
        {
            if(strstr(argv[3],".txt")) //checking .txt extension
            {
                char filename[50];
                strcpy(filename,argv[3]);
                char *i=strstr(filename,".txt");
                if(i!=NULL)
                {
                    *i=0;
                }
                //printf("Output filename stored : %s\n",filename);
                strcpy(dInfo->secret_fname, filename); //storing the file name 
                return e_success;
            }
        }
        else //if the user doesn't entered the output file name
        {
            strcpy(dInfo->secret_fname , "D_secret"); //creating a default file name & storing 
            return e_success;
        }
    }
    return e_failure;
}


/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */


Status open_files_stego(DecodeInfo *dInfo)
{

    // Stego Image file
    dInfo->fptr_stego_image = fopen(dInfo->stego_image_fname, "r");
    // Do Error handling
    if (dInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", dInfo->stego_image_fname);

    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}

Status open_files_D_secret(DecodeInfo *dInfo)
{
// Secret file
    dInfo->fptr_secret = fopen(dInfo->secret_fname, "w+");
    // Do Error handling
    if (dInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", dInfo->secret_fname);

    	return e_failure;
    }

    return e_success;
}


Status skip_header(DecodeInfo *dInfo) //skip the header file
{
    fseek(dInfo->fptr_stego_image,54,SEEK_SET);
    return e_success;
}

Status decode_size_from_lsb(char *arr,unsigned int *n) //decoding size to lsb
{
    unsigned int num=0;
    for(int i=0;i<32;i++){
        int temp=arr[i]&1;
        num= num|(temp<<i);
    }
    *n=num;
    return e_success;

}

Status decode_byte_to_lsb(char *data,char *arr) //decoding bytes to lsb
{
    char ch=0;
    for(int i=0;i<8;i++)
    {
        int temp=arr[i]&1;
        ch = ch |(temp<<i);

    }
    *data=ch;
    return e_success;
}

Status decode_data_to_image(char *data, int size, FILE *fptr_stego_image) //decode data to image
{
    
    for(int i = 0; i < size; i++)
    {
        char arr[8];
        // read 8 byte from stego image
        fread(arr,1,8,fptr_stego_image);
        //decode
        decode_byte_to_lsb(&data[i], arr);

    }
    data[size]=0;
    return e_success;

}


Status decode_size_of_magic_string(DecodeInfo *dInfo)  //decoding magic string size
{
    char arr[32];unsigned int n=0;
    fread(arr,1,32,dInfo->fptr_stego_image);
    if(decode_size_from_lsb(arr,&n)==e_success)
    {
        dInfo->size_of_magic_string=n;
        //printf("Size of Magic String : %d\n",dInfo->size_of_magic_string);
        return e_success;
    }
    return e_failure;
}

Status decode_magic_string(DecodeInfo *dInfo)  //decoding magic string 
{
    if(decode_data_to_image(dInfo->magic_string,dInfo->size_of_magic_string, dInfo->fptr_stego_image)==e_success)
    {
        //printf("Magic String Decoded From Image : %s\n",dInfo->magic_string);
        char arr[50];
        printf("Enter the magic String : ");
        scanf(" %s",arr);
        if(strcmp(arr,dInfo->magic_string)==0)
        {
            return e_success;

        }

    }

    return e_failure;

}

// function to decode secret file extension size
Status decode_secret_file_extn_size(DecodeInfo *dInfo) //decode extn size
{
    char arr[32];unsigned int n=0;
    fread(arr,1,32,dInfo->fptr_stego_image);
    if(decode_size_from_lsb(arr,&n)==e_success)
    {
        dInfo->size_of_extn=n;
        //printf("Size extn : %d\n",dInfo->size_of_extn);
        return e_success;
    }
    return e_failure;
}

Status decode_extn(DecodeInfo *dInfo) //decode extn 
{
    if(decode_data_to_image(dInfo->extn_secret_file,dInfo->size_of_extn, dInfo->fptr_stego_image)==e_success)
    {
        //printf("Extn Decoded From Image : %s\n",dInfo->extn_secret_file);
        strcat(dInfo->secret_fname,dInfo->extn_secret_file);
        //printf("After concatenate : %s\n",dInfo->secret_fname);
        
        return e_success;

    }

    return e_failure;

}

Status decode_secret_data_size(DecodeInfo *dInfo) //decode secret file size
{
    char arr[32];unsigned int n=0;
    fread(arr,1,32,dInfo->fptr_stego_image);
    if(decode_size_from_lsb(arr,&n)==e_success)
    {
        dInfo->secret_data_size=n;
        //printf("Size of secret data : %d\n",dInfo->secret_data_size);
        return e_success;
    }
    return e_failure;
}

Status decode_secret_file_data(DecodeInfo *dInfo) //decode secret file data
{
    char ch;
    for(int i=0;i<dInfo->secret_data_size;i++)
    {
        char arr[8];

        fread(arr,1,8,dInfo->fptr_stego_image);

        decode_byte_to_lsb(&ch,arr);

        fwrite(&ch,1,1,dInfo->fptr_secret);
    }
    return e_success;

}


Status do_decoding(DecodeInfo *dInfo) //do decoding
{
    if(open_files_stego(dInfo) == e_success)
    {
        printf(green"Open files was success\n"reset);
    }
    else
    {
        printf(red"Files didn't opened\n"reset);
        return e_failure;
    }

    if(skip_header(dInfo) == e_success)
    {
        printf(green"Skkiping Header Success\n"reset);
    }
    else
    {
        printf(red"Skipping Header Failed\n"reset);
        return e_failure;
    }

    if(decode_size_of_magic_string(dInfo) == e_success)
    {
        printf(green"Decoding The Size of Magic String Success\n"reset);
    }
    else
    {
        printf(red"Decoding The Size of Magic String Failure\n"reset);
        return e_failure;
    }

    if(decode_magic_string(dInfo) == e_success)
    {
        printf(green"Decoding The Magic String Success\n"reset);
    }
    else
    {
        printf(red"Decoding The Magic String Failure\n"reset);
        return e_failure;
    }

    if(decode_secret_file_extn_size(dInfo) == e_success)
    {
        printf(green"Decoding The Size of Secret file extn Success\n"reset);
    }
    else
    {
        printf(red"Decoding The Size of Secret file extn Failure\n"reset);
        return e_failure;
    }

    if(decode_extn(dInfo) == e_success)
    {
        printf(green"Decoding The extn of Secret file Success\n"reset);
    }
    else
    {
        printf(red"Decoding The extn of Secret file Failure\n"reset);
        return e_failure;
    }

    if(open_files_D_secret(dInfo) == e_success)
    {
        printf(green"Open files D_secret was success\n"reset);
    }
    else
    {
        printf(red"Files D_secret didn't opened\n"reset);
        return e_failure;
    }

    if(decode_secret_data_size(dInfo) == e_success)
    {
        printf(green"Decoding The Size of Secret file data Success\n"reset);
    }
    else
    {
        printf(red"Decoding The Size of Secret file data Failure\n"reset);
        return e_failure;
    }

    if(decode_secret_file_data(dInfo) == e_success)
    {
        printf(green"Decoding The Secret file Data Success\n"reset);
        printf("Want to print the Secret Data : [Y/N]\n");
        printf("Enter Your choice : ");
        char choice;
        scanf(" %c",&choice);
        if(choice=='Y'||choice=='y')
        {
            char ch;
            fflush(dInfo->fptr_secret);
            fseek(dInfo->fptr_secret,0,SEEK_SET);
            while(fread(&ch,1,1,dInfo->fptr_secret)>0)
            {
                printf("%c",ch);
            }
            printf("\n");

            return e_success;

        }
        return e_success;
    }
    else
    {
        printf(red"Decoding The Secret file Data Failure\n"reset);
        return e_failure;
    }
    
    
    return e_success;
}