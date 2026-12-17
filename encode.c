#include <stdio.h>
#include<string.h>
#include<ctype.h>
#include "encode.h"
#include "types.h"

#define reset   "\033[0m"
#define red     "\033[1;31m"
#define green   "\033[1;32m"
#define yellow  "\033[1;33m"
#define blue    "\033[1;34m"
#define magneta "\033[1;35m"
#define cyan    "\033[1;36m"
#define white   "\033[1;37m"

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
    printf(cyan"Image width = %u\n"reset, width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf(cyan"Image height = %u\n"reset, height);

    // Return image capacity
    return width * height * 3;
}

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo) //opening files 
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	printf("ERROR: Unable to open file %s\n", encInfo->src_image_fname);
        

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


Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo) //validating arguments
{
    if(strstr(argv[2],".bmp")) //checking .bmp extension
    {
        encInfo->src_image_fname = argv[2]; //storing the file name 
        if(strstr(argv[3],".txt")) //checking .txt extension
        {
            encInfo->secret_fname = argv[3]; //storing the file name 
            strcpy(encInfo->extn_secret_file, strstr(argv[3], ".")); //storing the extn of the file 
            if(argv[4] != NULL) //checking user entered the outputfile name 
            {
                if(strstr(argv[4],".bmp")) //checking .bmp extension
                {
                    encInfo->stego_image_fname = argv[4]; //storing the file name 
                    return e_success;
                }
            }
            else //if the user doesn't entered the output file name
            {
                encInfo->stego_image_fname = "stego.bmp"; //creating a default file name & storing 
                return e_success;
            }
        }
    }
    return e_failure; 
}

Status check_capacity(EncodeInfo *encInfo) //checking the image capacity
{
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image); //getting image dimensions from the function

    // printf("Image_capacity = %d\n",encInfo->image_capacity);
    

    printf("Enter the magic string : "); //asking to enter magic string from user
    scanf("%s", encInfo->magic_string); //storing the magic string

    fseek(encInfo->fptr_secret, 0, SEEK_END); //setting the cursor to first
    encInfo->size_secret_file = ftell(encInfo->fptr_secret); //storing the length of the secret file 
    if(encInfo->size_secret_file == 0){ //if secret file length is 0 exit
        printf("The Secret File is Empty \n");
        return e_failure;
    }
    // printf("Size : %d\n",encInfo->size_secret_file);
    //calculating the total bytes to encode
    int size_of_info = (sizeof(int) + strlen(encInfo->magic_string) + sizeof(int) + strlen(encInfo->extn_secret_file)  +sizeof(int) + encInfo->size_secret_file);

    if(encInfo->image_capacity > size_of_info * 8) //checking the image capacity is greater than size of data to encode in bytes
    { 
        return e_success;
    }
    return e_failure;
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image) //copying header file to o/p file
{
    //Move the src_fptr to the 0th position
    char arr[54];
    rewind(fptr_src_image);
    fread(arr, 1,54, fptr_src_image);

    //write the arr to the fptr_dest_image;
    fwrite(arr,1 , 54, fptr_dest_image);

    return e_success;
}

Status encode_size_to_lsb(int size, char *image_data) //encoding size to lsb
{
    for(int i=0;i<32;i++){
        int temp=(size>>i)&(1);
        image_data[i]=image_data[i]&(~(1));
        image_data[i]=image_data[i]|temp;
    }
    
    return e_success;
}

Status encode_byte_to_lsb(char data, char *image_buffer) //encoding bytes to lsb
{
    for(int i=0;i<8;i++){
        int temp=(data>>i)&(1);
        image_buffer[i]=image_buffer[i]&(~(1));
        image_buffer[i]=image_buffer[i]|temp;
    }
    return e_success;
}

Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image) //encode data to image
{
    for(int i = 0; i < size; i++)
    {
        char arr[8];
        // read 8 byte from src image
        fread(arr,1,8,fptr_src_image);
        //encode
        encode_byte_to_lsb(data[i], arr);
        //write 8 bytes to the dest image
        fwrite(arr,1,8,fptr_stego_image);
    }
    return e_success;
}

Status encode_magic_string_size(EncodeInfo *encInfo) //encoding magic string size
{
    // printf("Magic String Size : %d\n",strlen(encInfo->magic_string));
    char arr[32];

    fread(arr, 1, 32, encInfo->fptr_src_image);

    encode_size_to_lsb(strlen(encInfo->magic_string), arr);

    fwrite(arr, 1, 32, encInfo->fptr_stego_image);
    
    return e_success;
}

Status encode_magic_string(EncodeInfo *encInfo) // encode magic string
{
    // printf("Magic String : %s\n",encInfo->magic_string);
    if(encode_data_to_image(encInfo->magic_string, strlen(encInfo->magic_string), encInfo->fptr_src_image, encInfo->fptr_stego_image)==e_success)
    {
        return e_success;
    }

    return e_failure;
    
}

Status encode_extn_size(EncodeInfo *encInfo) //encode extn size
{
    // printf("Extn Size : %d\n",strlen(encInfo->extn_secret_file));
    
    char arr[32];

    fread(arr, 1, 32, encInfo->fptr_src_image);

    encode_size_to_lsb(strlen(encInfo->extn_secret_file), arr);

    fwrite(arr, 1, 32, encInfo->fptr_stego_image);
    
    return e_success;
}

Status encode_secret_file_extn(EncodeInfo *encInfo) //encode extn 
{
    // printf("Extn Of File : %s\n",encInfo->extn_secret_file);
    if(encode_data_to_image(encInfo->extn_secret_file, strlen(encInfo->extn_secret_file), encInfo->fptr_src_image, encInfo->fptr_stego_image)==e_success)
    {
        return e_success;
    }
    
    return e_failure;
}

Status encode_secret_file_size(EncodeInfo *encInfo) //encode secret file size
{
    // printf("Secret File Size : %d\n",encInfo->size_secret_file);
    char arr[32];

    fread(arr, 1, 32, encInfo->fptr_src_image);

    encode_size_to_lsb(encInfo->size_secret_file, arr);

    fwrite(arr, 1, 32, encInfo->fptr_stego_image);
    
    return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo) //encode secret file data
{

    fseek(encInfo->fptr_secret,0,SEEK_SET);
    char buffer[encInfo->size_secret_file+1];
    fread(buffer,1,encInfo->size_secret_file,encInfo->fptr_secret);
    buffer[encInfo->size_secret_file]=0;
    // printf("Secret File Info : %s\n",buffer);
    if((encode_data_to_image(buffer,encInfo->size_secret_file,encInfo->fptr_src_image,encInfo->fptr_stego_image))==e_success)
    {
        return e_success;
    }
	else
    {
        return e_failure;
    }
	

}


Status copy_remaining_img_data(int image_capacity,FILE *fptr_src,FILE *fptr_dest) //copy reamining bytes
{
    char ch;
    while(fread(&ch,1,1,fptr_src)>0)
	fwrite(&ch,1,1,fptr_dest);
    return e_success;
    return e_success;
}



Status do_encoding(EncodeInfo *encInfo) //do encoding
{
    if(open_files(encInfo) == e_success)
    {
        printf(
            "Open files was success\n");
    }
    else
    {
        printf("Files din't opened\n");
        return e_failure;
    }

    if(check_capacity(encInfo) == e_success)
    {
        printf("Capacity checking is a success\n");
    }
    else
    {
        printf("capacity checking is a failure\n");
        return e_failure;
    }

    if(copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
    {
        printf("Copying header is a success\n");
    }
    else
    {
        printf("Copying header is a failure\n");
        return e_failure;
    }

    if(encode_magic_string_size(encInfo)==e_success)
    {
        printf("Encoding magic_string size is a success\n");
    }
    else
    {
        printf("Encoding magic_string size is a failure\n");
        return e_failure;
    }

    if(encode_magic_string(encInfo)==e_success)
    {
        printf("Encoding magic_string is a success\n");
    }
    else
    {
        printf("Encoding magic_string is a failure\n");
        return e_failure;
    }
    
    if(encode_extn_size(encInfo)==e_success)
    {
        printf("Encode extn size is a success\n");
    }
    else
    {
        printf("Encode of extn size is a failure\n");
        return e_failure;
    }

    if(encode_secret_file_extn(encInfo)==e_success)
    {
        printf("Encode extn is a success\n");
    }
    else
    {
        printf("Encode extn is a failure\n");
        return e_failure;
    }

    if(encode_secret_file_size(encInfo)==e_success)
    {
        printf("Encode secret file size is a success\n");
    }
    else
    {
        printf("Encode secret file size is a failure\n");
        return e_failure;
    }

    if(encode_secret_file_data(encInfo)==e_success)
    {
        printf("Encode secret file data is a success\n");
    }
    else
    {
        printf("Encode secret file data is a failure\n");
        return e_failure;
    }

    if(copy_remaining_img_data(encInfo->image_capacity,encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_success)
    {
        printf("Copying remaining data is a success\n");
    }
    else
    {
        printf("Copying remaining data is a failure\n");
        return e_failure;
    }
    
    return e_success;
}

