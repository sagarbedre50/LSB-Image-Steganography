#include <stdio.h>
#include "encode.h"
#include "types.h"
#include "decode.h"

int main(int argc,char *argv[])
{

    if(argc<3) // checking argument validation
    {
        printf("\033[31m+----------------------------------------------------------------+\n");
        printf("| Invalid Operation !                                            |\n");
        printf("|                                                                |\n");
        printf("| Encoding: ./a.out -e <.bmp file> <.txt file> [output file]     |\n");
        printf("|                                                                |\n");
        printf("| Decoding: ./a.out -d <.bmp file> [output file]                 |\n");
        printf("+----------------------------------------------------------------+\033[0m\n");
        return 0;
    }

    int result=check_operation_type(argv); // check type of operatio like encoding or decoding
    if(result==e_encode )  
    {
        if(argc>3)
        {
             EncodeInfo encInfo;

          result=read_and_validate_encode_args(argc,argv,&encInfo); // validating the arguments
          if(result==e_failure)
          {
             printf("Invalid file passed !\n");
          }
   
          if(do_encoding(&encInfo)==e_success)  // doing encoding
          {
             printf("\n\033[32mEncoding successfully completed !\033[0m\n\n");
          }
          else
          {
            printf("\033[31m Encoding not completed !\033[0m\n");
          }
        }
        else
        {
            printf("\033[31mOperation is encoding but arguments are invalid !\033[0m\n");
            return 0;
        }
        
    }

    else if(result==e_decode)
    {
         DecodeInfo decInfo;

         if(read_and_validate_decode_args(argc,argv,&decInfo)==e_success) // checking validation
         {  
             if(do_decoding(&decInfo)==e_success) // doing decoding
             {
                printf("\n\033[32mDecoding completed successfully !\033[0m\n\n");
             }  
         }
         else{
            printf("\033[31mDecoding Not completed\033[0m\n");
         }
         
        return 0;
    }
    else if(result==e_unsupported) 
    {
        printf("\033[31m Invalid opearation ![0m\n");
        return 0;
    }
    return 0;
}
