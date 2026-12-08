#include <stdio.h>
#include<string.h>
#include "encode.h"
#include "types.h"

uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);

     fseek(fptr_image,-26, SEEK_CUR);
    // Return image capacity
    return width * height * 3;
}

Status open_files(EncodeInfo *encInfo)
{
    printf("INFO : Opening required files\n");
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }
    printf("INFO : Opened %s file\n",encInfo->src_image_fname);
    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "rb");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }
    printf("INFO : Opened %s file\n",encInfo->secret_fname);

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }
    printf("INFO : Opened %s file\n",encInfo->stego_image_fname);

    // No failure return e_success
    printf("INFO : DONE\n");
    return e_success;
}

OperationType check_operation_type(char *argv[]) // Check operation type
{
    if(strcmp(argv[1],"-e")==0) 
    return e_encode;

    if(strcmp(argv[1],"-d")==0)
    return e_decode;

    else
    return e_unsupported;
}

uint get_file_size(FILE *fptr)  // get secret file size
{
    uint ch,count=0;
    while ((ch=fgetc(fptr))!=EOF)
    {
        count++;
    }
    return count*8;
}

Status check_capacity(uint img_size,uint txt_size) // check file capacity
{
   uint header_size=54,magic_string=16,extn_size=32,extn=32,file_size=32;
   if(img_size<(header_size+magic_string+extn_size+extn+file_size+txt_size))
   {
    return e_failure;
   }
   return e_success;
}

Status read_and_validate_encode_args(uint argc,char *argv[], EncodeInfo *encInfo) // Validation of arguments
{
    if(strstr(argv[2],".bmp")==NULL)
    {
        return e_failure;
    }
    encInfo->src_image_fname = argv[2];
    // if(strstr(argv[3],".txt")==NULL )
    // {
    //     if(strstr(argv[3],".c")==NULL)
    //     {
    //          return e_failure;
    //     }
    //     else
    //     {
    //           encInfo->extn_secret_file=".c";
    //           encInfo->secret_fname = argv[3];
    //     } 
    // }
    // else
    // {
    //    encInfo->extn_secret_file=".txt";
    //    encInfo->secret_fname = argv[3];
    // }
     encInfo->secret_fname=argv[3];
     int count=0;
     static char buffer[100];
     for (int i = 0; i < strlen(argv[3]); i++)
     {
        if(argv[3][i]=='.')
        {
            for (int  j = i; j < strlen(argv[3]); j++)
            {
                buffer[count++]=argv[3][j];

            }
            break;
        }
        if(count!=0)
        break;
     }
     buffer[count]='\0';
      encInfo->extn_secret_file=buffer;

     
    
    if(argc==5)
    {
        if(strstr(argv[4],".bmp")==NULL)
        {
          return e_failure;
        }
        encInfo->stego_image_fname = argv[4];
    }
    else
    {
        printf("INFO : Output file not mentioned creating steged_img.bmp by default\n");
        encInfo->stego_image_fname = "steged_img.bmp";
    }

    
    return e_success;
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image) // copying heder data
{
    char heaer_buffeer[54];
    fread(heaer_buffeer,1,54,fptr_src_image);
    fwrite(heaer_buffeer,1,54,fptr_dest_image);
}

Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)// encoding data to the image
{
    fwrite(data,1,size,fptr_stego_image);
}

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)// encoding magic string
{
    unsigned char buffer[8];
    unsigned char ch=0;

    for (int j = 0; j < strlen(magic_string); j++)
    {
        ch=magic_string[j];
        fread(buffer,1,8,encInfo->fptr_src_image);
        encode_byte_to_lsb(ch,buffer);
        encode_data_to_image(buffer,8,encInfo->fptr_src_image,encInfo->fptr_stego_image);
    }
}

Status encode_secret_file_extn_s(uint size, EncodeInfo *encInfo)  // Encode secret file extention size
{
    unsigned char buffer[32];
    fread(buffer,1,32,encInfo->fptr_src_image);
    int i,j;
    for ( i = 0; i < 32; i++)
    {
        if(size & (1<<i) && 1)
        {
            buffer[31-i]=buffer[31-i] | (1<<0);
        }
        else
        {
            buffer[31-i]=buffer[31-i] &~ (1<<0);
        }
    }
    encode_data_to_image(buffer,32,encInfo->fptr_src_image,encInfo->fptr_stego_image);
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo) // Encode secret file extention
{

    unsigned char buffer[8];
    unsigned char ch=0;

    for (int j = 0; j < strlen(file_extn); j++)
    {
        ch=file_extn[j];
        fread(buffer,1,8,encInfo->fptr_src_image);
        encode_byte_to_lsb(ch,buffer);
        encode_data_to_image(buffer,8,encInfo->fptr_src_image,encInfo->fptr_stego_image);
    }
}

Status encode_byte_to_lsb(char data, char *image_buffer) // Encode a byte into LSB of image data array
{

    for (int i = 0; i < 8; i++)
        { 
          if((data & (1<<i)) && 1)
          {
             image_buffer[7-i]=(image_buffer[7-i] | (1<<0));
          }
          else
          {
            image_buffer[7-i]=(image_buffer[7-i] &~ (1<<0));
          }
        }
}

Status encode_secret_file_size(uint file_size, EncodeInfo *encInfo)// encode secret file size
{
    unsigned char buffer[32];
    fread(buffer,1,32,encInfo->fptr_src_image);
    int i,j;
    for ( i = 0; i < 32; i++)
    {
        if(file_size & (1<<i) && 1)
        {
            buffer[31-i]=buffer[31-i] | (1<<0);
        }
        else
        {
            buffer[31-i]=buffer[31-i] &~ (1<<0);
        }
    }
    encode_data_to_image(buffer,32,encInfo->fptr_src_image,encInfo->fptr_stego_image);

}

Status encode_secret_file_data(EncodeInfo *encInfo)  // encoding secret file data
{
     int ch;
     unsigned char buffer[8];
     fseek(encInfo->fptr_secret,0,SEEK_SET);
     while ((ch=fgetc(encInfo->fptr_secret))!=EOF)
     {
        fread(buffer,1,8,encInfo->fptr_src_image);
        encode_byte_to_lsb(ch,buffer);
        encode_data_to_image(buffer,8,encInfo->fptr_src_image,encInfo->fptr_stego_image);
     }
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest) // copying remaining data
{
    int ch;
    while ((ch=fgetc(fptr_src))!=EOF)
    {
        fputc(ch,fptr_dest);
    }
}

Status do_encoding(EncodeInfo *encInfo) // do encoding work
{

    uint img_size;
    uint txt_size;
     // Test open_files
    if (open_files(encInfo) == e_failure)
    {
    	printf("ERROR: %s function failed\n", "open_files" );
    	return 1;
    }
    printf("\n  \033[32m ## Encoding procedure started ##\033[0m\n\n");
    printf("INFO : Checking for %s size\n",encInfo->secret_fname);
    txt_size=get_file_size(encInfo->fptr_secret);
    printf("INFO : Done. Not empty \n");

    // Test get_image_size_for_bmp
    img_size = get_image_size_for_bmp(encInfo->fptr_src_image);

    printf("INFO : Checking for %s capacity to handle %s\n",encInfo->src_image_fname,encInfo->secret_fname);
    // check capacity
    if(check_capacity(img_size,txt_size)==e_success)
    {
       printf("INFO : Done. found ok\n");
    }
    else
    {
        printf("INFO : Required size not found \n");
        return e_failure;
    }
    printf("INFO : Copying Image Header\n");
    copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image);
    printf("INFO : Done\n");

    printf("INFO : Encoding magic string signature\n");
    encode_magic_string("#*",encInfo);
    printf("INFO : Done\n");

    encode_secret_file_extn_s(strlen(encInfo->extn_secret_file),encInfo);

    
    printf("INFO : Encoding Secret file extenstion\n");
    encode_secret_file_extn(encInfo->extn_secret_file,encInfo);
    printf("INFO : Done\n");

    encode_secret_file_size(txt_size,encInfo);

    printf("INFO : Encoding secret file data\n");
    encode_secret_file_data(encInfo);
    printf("INFO : Done\n");

    printf("INFO : Copying remaining data\n");
    copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image);
    printf("INFO : Done\n");
    return e_success;
}

