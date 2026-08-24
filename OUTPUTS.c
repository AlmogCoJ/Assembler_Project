#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "OUTPUTS.h"

#define IC_START 100
#define BYTES_INLINE 4

/*replacing the .am extension to the correct one*/
static char *make_output_name(const char *am_file, const char *extension)
  {
    char *out_file_name;
    int am_length;
    int base_length;
    int extension_length;
    int ind;
    
    am_length = (int)strlen(am_file);
    base_length = am_length - 3;/* -.am*/
    extension_length = (int)strlen(extension);
    
    out_file_name = malloc(base_length + extension_length +1);
    
    if(out_file_name == NULL)
      {
        return NULL ;
      }
      
    for( ind = 0 ; ind < base_length ; ind++)
      {
        out_file_name[ind] = am_file[ind];
      }
      
    for( ind = 0 ; ind < extension_length ; ind++)
      {
        out_file_name[base_length +ind ] = extension[ind];
      }
      
    out_file_name[base_length + extension_length] = '\0';
    
    return out_file_name;
  }
  
  
  /*creates ob file and wries the code and data image*/
int w_ob_file(const char *am_file, const First_pass_result *result)
  {
    FILE *output;
    char *file_name;
    int ind;
    int byte_ind;
    
    file_name = make_output_name(am_file, ".ob");
    
    if(file_name == NULL)
      {
        return 0 ;
      }
      
    output = fopen(file_name, "w");
    
    if(output == NULL)
      {
        free(file_name);
        return 0;
      }
      
    fprintf(output, "%d %d\n" , result->code_size , result->data_image.count);
    
    for( ind = 0 ; ind < result->code_size ; ind = ind + BYTES_INLINE)
      {
        fprintf(output, "%04d" , IC_START +ind);
        
        for(byte_ind = 0 ; byte_ind < BYTES_INLINE ; byte_ind ++)
          {
            fprintf(output, " %02X" , (unsigned int)result->code_image[ind+byte_ind]);
          }
          
        fprintf(output,"\n");
      }
      
    for(ind = 0 ; ind < result->data_image.count; ind = ind + BYTES_INLINE)
      {
        fprintf(output , "%04d" , result->ICF+ ind);
        
        for(byte_ind = 0 ; byte_ind < BYTES_INLINE && ind + byte_ind < result->data_image.count ; byte_ind++)
          {
            fprintf(output, " %02X" , (unsigned int)result->data_image.bytes[ind + byte_ind]);
          }
          
        fprintf(output, "\n");
      }
      
    fclose(output);
    free(file_name);
      
    return 1;
  }
 
 /* creates ent file and writes the every entry symbol*/
int w_ent_file(const char *am_file, const Symbol *table)
  {
    FILE *output;
    char *file_name;
    const Symbol *curr_symbol;
    
    file_name = make_output_name(am_file , ".ent");
    
    if(file_name == NULL)
      {
        return 0 ;
      }
      
    output = fopen(file_name, "w");
    
    if(output == NULL)
      {
        free(file_name);
        return 0;
      }
      
    curr_symbol = table;
    
    while(curr_symbol != NULL)
      {
        if(curr_symbol->is_entry ==1)
          {
            fprintf(output, "%s %04d\n", curr_symbol->name , curr_symbol->value);
          }
        curr_symbol =curr_symbol->next;
      }
      
    fclose(output);
    free(file_name);
    
    return 1;
  }

/* creates the external file and writes external symbols & adresse*/
int w_ext_file(const char *am_file, const External *external, int external_count)
  {
    FILE *output;
    char *file_name;
    int ind;
    
    file_name = make_output_name(am_file , ".ext");
    
    if(file_name == NULL)
      {
        return 0 ;
      }
      
    output = fopen(file_name, "w");
    
    if(output == NULL)
      {
        free(file_name);
        return 0;
      }
      
    for(ind =0 ; ind < external_count ; ind++)
      {
        fprintf(output, "%s %04d\n" , external[ind].name , external[ind].address);
      }
      
    fclose(output);
    free(file_name);
    
    return 1;
  }

