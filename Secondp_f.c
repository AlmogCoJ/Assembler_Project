#include <stdlib.h>
#include "symbol_table.h"
#include "Secondp_f.h"

/*adding and external struct and with the label name and IC adress*/
int add_external(External **external, int *external_count , const char *name , int curr_address)
  {
    External *temp;
    int ext_name_pos;
    int sym_name_pos;
    
    ext_name_pos = 0;
    sym_name_pos =0;
    
    temp = realloc(*external, (*external_count +1) *sizeof(External));
    
    if(temp == NULL)
      {
        return 0;
      }
      
    *external = temp;
    
    while(name[sym_name_pos] != '\0')
      {
        (*external)[*external_count].name[ext_name_pos]= name[sym_name_pos];
        sym_name_pos++;
        ext_name_pos++;
      }
    (*external)[*external_count].name[ext_name_pos]='\0';
    (*external)[*external_count].address = curr_address;
    
    (*external_count)++;
    
    return 1;
  }
