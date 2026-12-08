#include<stdio.h>
#include"decode.h"
#include"encode.h"
#include<string.h>

Status read_and_validate_decode_args(uint argc,char *argv[], DecodeInfo *decInfo)// validation of argument
{
  if(strstr(argv[2],".bmp")==NULL)
    {
       return e_failure;
    }
    decInfo->encoded_image_name=argv[2];
    if(argc==3)
    {
      printf("INFO : Output file not mentioned. creating decoded.txt default\n");
       decInfo->output_file_name="decoded.txt";
    }
    else
    {
        // if(strstr(argv[3],".txt")==NULL)
        // {
        //    return e_failure;
        // }
        decInfo->output_file_name=argv[3];
    }
    return e_success;
}

Status open_files_(DecodeInfo *decInfo)   // Open files
{
    decInfo->fptr_encoded_file=fopen(decInfo->encoded_image_name,"rb");
    if(decInfo->fptr_encoded_file==NULL)
    {
        return e_failure;
    }
    printf("INFO : Opened %s\n",decInfo->encoded_image_name);
    printf("INFO : Decoding magic string \n");

    if(decode_magic_string(decInfo)==e_failure)
    {
        printf("Magic string not found !\n");
       return e_failure;
    }
    else
    printf("INFO : Done\n");
    decInfo->fptr_decoded_data=fopen(decInfo->output_file_name,"wb");
    if(decInfo->fptr_decoded_data==NULL)
    {
        return e_failure;
    }
    printf("INFO : Opened %s\n",decInfo->output_file_name);
    return e_success;
}


Status decode_lsb_bytes(char data,char *image_buffer)
{
    int i,j;
    for (int i = 0; i < 8; i++)
      {
        if((image_buffer[7-i] & (1<<0)) && 1)
        {
          data=data | (1<<i);
        }
     }
     return data;

}
Status decode_magic_string(DecodeInfo *decInfo)   // Decoding the magic string
{
   fseek(decInfo->fptr_encoded_file,54,SEEK_CUR);
   char ch;
   char buffer[8];
   char mg_str[]={"#*"};

   for (int j = 0; j <strlen(mg_str) ; j++)
   {
    ch=0;
    fread(buffer,1,8,decInfo->fptr_encoded_file);
     ch=decode_lsb_bytes(ch,buffer);
     if(ch!=mg_str[j])
     {
         printf("Magic string not found !\n");
         return e_failure;
     }
   }
   return e_success;
}

// Status decode_extn_s_f_(DecodeInfo *decInfo)   // decoding extn size and extn file data
// {
//     int extn_size=32;
//     int extn_data=32;
//     int total=extn_size+extn_data;
//     char buffer[total];
//     fread(buffer,1,total,decInfo->fptr_encoded_file);
// }
 Status decode_extn_s_f_(DecodeInfo *decInfo)   // decoding extn size and extn file data
{
    int extn_size=0;
    char buffer[32];
    fread(buffer,1,32,decInfo->fptr_encoded_file);
    for (int i = 0; i < 32; i++)
    {
        if((buffer[31-i] & (1<<0)) && 1)
        {
            extn_size=extn_size | (1<<i);
        }
    }
    int extn_data=extn_size*8;
    char buffe_1[extn_data];
    fread(buffer,1,extn_data,decInfo->fptr_encoded_file);
}

uint decode_secret_file_size(DecodeInfo *decInfo)  // Decoding secret file size
{
    uint size=0;
    char buffer[32];
    fread(buffer,1,32,decInfo->fptr_encoded_file);
    for (int i = 0; i < 32; i++)
    {
        if((buffer[31-i] & (1<<0)) && 1)
        {
            size=size | (1<<i);
        }
    }
    return size;
}

Status decode_file_data(DecodeInfo *decInfo, uint secret_data_size)   // Decoding secret data 
{
    int ch=0;
    int count=secret_data_size/8;
    printf("%d\n",secret_data_size);
    char buffer[8];
    for (int i = 0; i < count; i++)
    {
        ch=0;
        fread(buffer,1,8,decInfo->fptr_encoded_file);
        ch=decode_lsb_bytes(ch,buffer);
        fputc(ch,decInfo->fptr_decoded_data);
    }
}

Status do_decoding(DecodeInfo *decInfo)  // decoding the secret data
{
    printf("\n   ## Decoding procedure started ##\n\n");
    printf("INFO : Opening required files !\n");
    if(open_files_(decInfo)==e_failure)
    {
        return e_failure;
    }
    printf("INFO : Done. Opened all required files \n");
   
    decode_extn_s_f_(decInfo);
 
    printf("INFO : Decoding secret masage file size\n");
    uint secret_data_size=decode_secret_file_size(decInfo);
    printf("INFO : Done \n");

    printf("INFO : Decoding secret file data\n");
    decode_file_data(decInfo,secret_data_size);
    printf("INFO : Done\n");

    return e_success;
}