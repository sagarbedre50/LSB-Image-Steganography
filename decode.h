#ifndef DECODE_H
#define DECODE_H

#include<stdio.h>
#include"encode.h"

typedef struct _DecodeInfo
{
    /* Source destination files */
    FILE *fptr_decoded_data;
    FILE *fptr_encoded_file;

    /* File names */
    char *output_file_name;
    char *encoded_image_name;

} DecodeInfo;

/*Read and validate arguments */
Status read_and_validate_decode_args(uint argc,char *argv[], DecodeInfo *encInfo);

/*Open all files*/
Status open_files_(DecodeInfo *decInfo);

/*Decode magic string*/
Status decode_magic_string(DecodeInfo *decInfo);

/*Decode extn size and extn data*/
Status decode_extn_s_f_(DecodeInfo *decInfo);

/*Decode secret file size*/
uint decode_secret_file_size(DecodeInfo *decInfo);

/*Decode file data*/
Status decode_file_data(DecodeInfo *decInfo,uint size);

Status decode_lsb_bytes(char data,char *image_buffer);

/*Do decoding operations*/
Status do_decoding(DecodeInfo *decInfo);


#endif