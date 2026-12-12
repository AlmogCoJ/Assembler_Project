/*-------------- The Assembler -------------*/
#include <stdio.h>
#include <stdlib.h>
#include "Pre_assembler.h"
#include "First_pass.h"
#include "Second_pass.h"



/*---------------------------------------------_-M A I N _------------------------------------------------*/
int main(int argc, char *argv[])
{
  int file_index;
  char *curr_file;
  First_pass_result result;
  int first_pass_check;
  int second_pass_check;
  Macro *mcros;
  int mcros_count;
  
  

  
  if(argc<2)
    {
      printf("MAIN --> There was no input files\n");
      return 1;
    }
 /* --------------------- start of opening AS files -------------------------------*/
    for(file_index=1;file_index<argc;file_index++)
      {
        mcros = NULL;
        mcros_count=0;
        
        curr_file = pre_assembler(argv[file_index],&mcros,&mcros_count);
        
        if(curr_file == NULL)
          {
            continue;
          }
          
        first_pass_check = first_pass(curr_file,&result,mcros,mcros_count);
        
        free_mcros(mcros, mcros_count); 
        mcros = NULL;
        mcros_count=0;
        
        if(first_pass_check ==0)
          {
            free(curr_file);
            continue;
          }
             
        second_pass_check = second_pass(curr_file, &result);
        
        if(second_pass_check ==0)
          {
            free_symbols(result.table);
            free(result.code_image);
            free(curr_file);
            continue;
          }
        free_symbols(result.table);
        free(result.code_image);
        free(curr_file);
      }
    return 0;
}
