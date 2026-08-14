#include <stdio.h>
#include <stdlib.h>

#include "instructions_f.h"/*Almog*/
#include "instructions_f_f.h"/*Almog*/
#include "kidud.h"/*Almog*/
#include "line_parser.h"/*ido*/
#include "symbol_table.h"/*ido*/
#include "data_image.h"/*ido*/

int comment_line (const char *line);
int empty_line(const char *line);

int first_pass(const char *am_file)
{
  FILE *input;
  char line [MAX_LINE];
  int line_number;
  int IC;
  int DC;
  int ins_valid;
  int error;/* 1 we found error in this file , 0 no error found*/
  const Instruction *ins;/*keeps ins data from the insruction table*/
  Operand curr_ope;
  unsigned char *code_image;
  unsigned long kode;/* will hold the encoded instruction */
  int code_size;
  int rest;/*-----------ido*/
  int has_label;/*-----------ido*/
  char label[MAX_LABEL_LENGTH + 2];
  int kind;/* what is the line kind  0 if empty 1 if comment 2 if data 3 if instruction*/
  int k_check;
  Directive dir;/*-----------ido*/
  Data_image data_image;/*-----------ido*/ 
  const char *message;/*-----------ido*/
  Symbol *table;/*-----------ido*/
  int ins_pos;/*will hold the index after the instruction in the line*/
  char ins_name[MAX_LINE];/*holds the instruction name if its an instruction line*/
  const char *statement;/*-----------ido*/          /*will hold the text after a label?*/
  const char *operands;/*-----------ido*/
  int operands_at;/*-----------ido*/               /*will point to operands after the ins as a index?*/
  int data_size;/*-----------ido*/

  
  k_check=0;
  line_number = 0;
  IC = 100;
  DC =0;
  error=0;
  code_image= NULL;

  code_size=0;
  rest = 0;
  has_label= 0;
  kind =0;
  kode=0;
  table = NULL;
  
  
  input = fopen(am_file,"r");
  if(input == NULL)
    {
      printf(stderr,"Failed to open AM file \n");
      return 0;
    }
    
  clear_data_image(&data_image);
  
  while(fgets(line,sizeof(line),input)!=NULL)
    {
      line_number++;
      has_label =0;
      
      if(empty_line(line)|| comment_line(line))
        {
          continue;
        }
        
      rest = find_label(line, label);
      
      if(rest != 0)
        {
          has_label =1;
        }
      else
        {
          has_label =0;
        }
        
      statement = line + rest;
      kind = classify_line(statement);
          
      if (kind == LINE_DIRECTIVE)
        {
          operands_at = 0;
          data_size = 0;
          message = NULL;

          if (directive_kind(statement, &operands_at, &dir) == 0)
            {
                  printf("Line %d: unknown directive\n", line_number);
                  error = 1;
                  continue;
              }

              if (dir == DIR_EXTERN)
              {
                  if (handle_extern(&table, statement, operands_at, line_number, &error) == 0)
                  {
                      error = 1;
                      break;
                  }

                  continue;
              }

              if (dir == DIR_ENTRY)
              {
                  continue;
              }

              data_size = store_data(dir, statement, operands_at, &data_image, &message);

              if (message != NULL)
              {
                  printf("Line %d: %s\n", line_number, message);
                  error = 1;
                  continue;
              }

              if (has_label == 1)
              {
                  if (add_label(&table, label, DC, SYMBOL_DATA, line_number, &error) == 0)
                  {
                      error = 1;
                      break;
                  }
              }

              DC = DC + data_size;
              continue;
          
            }
            
          else if (kind == LINE_INSTRUCTION)
            {
              if(has_label ==1 )
                {
                  if(add_label(&table,label,IC,SYMBOL_CODE,line_number,&error)==0)
                    {
                      error =1;
                      break;
                    }
                }
              ins_pos = store_ins_name(statement,ins_name);
              operands = statement + ins_pos;
              ins = find_ins(ins_name);
              
              if(ins == NULL)
                {
                  printf("Line %d : found unknown instruction",line_number); 
                  error =1;
                  continue;
                }
                ins_valid =ins_check(operands , ins );
                if(ins_valid==0)
                  {
                    printf("Invalid data structure for instruction line %d \n" ,line_number);
                    error =1;
                    continue;
                  }
                      
                  extract_insdata(&curr_ope,operands,ins);
                  kode = kidud_instruction(ins,&curr_ope);
                  k_check = store_kode(&code_image , &code_size , kode);
                      
                  if(k_check ==0)
                    {
                      printf("Failed to get memory for code image array \n");
                      error=1;
                      continue;
                    }
                  IC = IC + KODE_SIZE;
                }
                
            else if ( has_label == 1)
              {
                printf("No statement afetr label in line %d \n", line_number);
                error=1;
                continue;
              }
                
            }/* end while loop of reading lines*/
            
            fclose(input);
            
            if(error==1)
              {
                free(code_image);
                free_symbols(table);
                return 0;
              }
            update_data_symbols(table,IC);
            
            free(code_image);
            free_symbols(table);
            return 1;
        } 
    /* ----- do we test other line kind??----------*/
    






int empty_line(const char *line)
  {
    int pos;
    
    pos =0;
    
    while(line[pos]==' '||line[pos]=='\t')
      {
        pos++;
      }
    if(line[pos]=='\n'||line[pos]=='\0')
      {
        return 1;
      }
    return 0;
  }



int comment_line (const char *line)
  {
    int pos;
    
    pos=0;
    
    while(line[pos]==' '||line[pos]=='\t')
      {
        pos++;
      }
    if(line[pos]==';')
      {
        return 1;
      }
    return 0;
  }
  
  
  
  
  
  

