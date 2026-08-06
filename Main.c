#include <stdio.h>
#include <stdlib.h>
#include "Pre_assembler.h"


/*---------------------------------------------_-M A I N _------------------------------------------------*/
int main(int argc, char *argv[])
{
  int file_index;
  char *curr_file;
  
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
      }
      return 1;
}
