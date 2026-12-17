#ifndef DECODE_H
#define DECODE_H

#include "types.h" // Contains user defined types

#define MAX_FILE_SUFFIX 4
#define MAX_SECRET_BUF_SIZE 1

typedef struct _DecodeInfo{

    /* Stego Image Info */
    char *stego_image_fname;
    FILE *fptr_stego_image;

    /* Secret File Info */
    char secret_fname[100];
    FILE *fptr_secret;
    int size_of_extn;
    char extn_secret_file[MAX_FILE_SUFFIX];
    int secret_data_size;
    
    int size_of_magic_string;
    char magic_string[50];


} DecodeInfo;

Status read_and_validate_decode_args(char *argv[], DecodeInfo *dInfo);

Status do_decoding(DecodeInfo *encInfo);

Status open_files_stego(DecodeInfo *dInfo);

Status open_files_D_secret(DecodeInfo *dInfo);

Status skip_header(DecodeInfo *dInfo);

Status decode_size_from_lsb(char *arr,unsigned int *n);

Status decode_size_of_magic_string(DecodeInfo *dInfo);

Status decode_secret_file_extn_size(DecodeInfo *dIinfo);

Status decode_Extn(DecodeInfo *dInfo);

Status decode_secret_data_size(DecodeInfo *dInfo);



#endif
