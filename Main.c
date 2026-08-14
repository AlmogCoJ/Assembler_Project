#include <stdio.h>
#include <stdlib.h>
#include "Pre_assembler.h"
#include "First_pass.h"



/*---------------------------------------------_-M A I N _------------------------------------------------*/
int main(int argc, char *argv[])
{
  int file_index;
  char *curr_file;
  First_pass_result result;
  int first_pass_check;
  
  if(argc<2)
    {
      printf("There was no input files\n");
      return 0;
    }
 /* --------------------- start of opening AS files -------------------------------*/
    for(file_index=1;file_index<argc;file_index++)
      {
        curr_file = pre_assembler(argv[file_index]);
        
        if(curr_file == NULL)
          {
            continue;
          }
        first_pass_check = first_pass(curr_file,&result);
        if(first_pass_check ==0)
          {
            free(curr_file);
            continue;
          }
        
        /*future -
        int second_pass(const char *am_file , First_pass_result *result)
        */
      }
      return 1;
}
