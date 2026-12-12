#include <stdio.h>
#include <stdlib.h>

#include "Pre_assembler.h"
#include "First_pass.h"
#include "instructions_f.h"/*Almog*/
#include "instructions_f_f.h"/*Almog*/
#include "kidud.h"/*Almog*/
#include "line_parser.h"/*ido*/
#include "symbol_table.h"/*ido*/
#include "data_image.h"/*ido*/

int comment_line (const char *line);
int empty_line(const char *line);

int first_pass(const char *am_file, First_pass_result *result,const Macro *mcros, int mcros_count)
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
      printf("FIRST PASS--> Failed to open AM file \n");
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
      /* if we found label , we copy it to "label" and "rest" gets the index after the label else rest=0*/
      rest = find_label(line, label);
      
      if(rest != 0)
        {
          has_label =1;/*theres a label , "label" holds its name and "rest" holds the index*/
        }
      else
        {
          has_label =0;/* theres no label in this line and rest = 0*/
        }
      /* cheking if the white chat right after the : of a label */
      if(has_label == 1 && is_white(line[rest]) == 0 && is_line_end(line[rest])==0)
        {
          printf("FIRST PASS--> line %d : a white char must follow : \n" , line_number);
          error=1;
          continue;
        }
      /*if "rest" = 0 statement points to the start of the line - if "rest" has the index "statement" points the after the :*/
      statement = line + rest;
      /*calssifying the line type after the label or just line type if theres no label*/
      kind = classify_line(statement);
       
      /*dealing with every directive kind (starts with a .)*/
      if (kind == LINE_DIRECTIVE)
        {
          operands_at = 0;/*storing the location of the start of the operands*/
          data_size = 0;/* storing how many bytes added to the data image*/
          message = NULL;/*a pointer that will get error message*/
          
          /*classifying wich directive is it, and pointing "operands_at" to the place after the directive
          if the directive is uknown it returns 0 */
          if (directive_kind(statement, &operands_at, &dir) == 0)
            {
              printf("FIRST PASS--> Line %d: unknown directive\n", line_number);
              error = 1;
              continue;
            }
            /* checkig if extern and entry are valid */
              if((dir == DIR_ENTRY ||  dir == DIR_EXTERN) && has_label ==1 && valid_label_name(label,&message)==0)
                {
                  printf("FIRST PASS--> Line %d : %s : %s \n" , line_number , label, message);
                  error =1 ;
                }
              
              /*handeling extern directive*/
              if (dir == DIR_EXTERN)
              {
                  /* extrecting operand . cheking valid symbol . searching in symbol table and making sure 
                  theres no duplicates , adding to the symbol table*/
                  if (handle_extern(&table, statement, operands_at, line_number, &error) == 0)
                  {
                      error = 1;
                      break;
                  }

                  continue;
              }
              /*handeling entry directive*/
              if (dir == DIR_ENTRY)/* second pass*/
              {
                  continue;
              }
              /*storing the data depends on the directive kind , and return how much data stored as int*/
              data_size = store_data(dir, statement, operands_at, &data_image, &message);
              
              
              if (message != NULL)
              {
                  printf("FIRST PASS--> Line %d: %s\n", line_number, message);
                  error = 1;
                  continue;
              }
              
              if (has_label == 1)
              {
                if(mcro_already_exists(mcros,mcros_count,label)==1)
                  {
                    printf("FIRST PASS--> Line %d: label is a mcro name\n",line_number);
                    error=1;
                    continue;
                  }
                if (add_label(&table, label, DC, SYMBOL_DATA, line_number, &error) == 0)
                  {
                    error = 1;
                    break;
                  }
              }

              DC = DC + data_size;
              continue;
          
            }
            /*handeling insctrution*/
          else if (kind == LINE_INSTRUCTION)
            {
              if(has_label ==1 )
                { 
                  if(mcro_already_exists(mcros,mcros_count,label)==1)
                  {
                    printf("FIRST PASS--> Line %d: label is a mcro name\n",line_number );
                    error=1;
                    continue;
                  }
                  /* storing the label in the symbol table with the name , IC value , and kind
                  if theres a invalid label name - error =1 but we keep going , if thers memory erorr it 
                  returns 0 and the error =1 and break */
                  if(add_label(&table,label,IC,SYMBOL_CODE,line_number,&error)==0)
                    {
                      error =1;
                      break;
                    }
                }
              ins_pos = store_ins_name(statement,ins_name);/* extrecting instruction name to "ins_name"*/
              operands = statement + ins_pos;/*pointing to the start of the operands (after the ins name)*/
              ins = find_ins(ins_name);/*searching for the instrcution in the instrution table and holding all the data*/ 
              
              if(ins == NULL)/*instruction name did not match any instrctions */
                {
                  printf("FIRST PASS--> Line %d : found unknown instruction\n",line_number); 
                  error =1;
                  continue;
                }
              /*checking if the data structure of the opearnd is valid*/
              ins_valid =ins_check(operands , ins );
              if(ins_valid==0)
                {
                  printf("FIRST PASS--> Invalid data structure for instruction line %d \n" ,line_number);
                  error =1;
                  continue;
                }
              /*clearing the struct that will hold the data of the operands*/
              clear_ope(&curr_ope);
              /*extrecting to the struct we just cleared*/
              extract_insdata(&curr_ope,operands,ins);
              /*encoding from the struct based on the ins type and structure*/
              kode = kidud_instruction(ins,&curr_ope);
              /*updating IC and saving in "code_image" the encoded data- return 0 if failed to get memory*/
              k_check = store_kode(&code_image , &code_size , kode);
                      
              if(k_check ==0)
                {
                  printf("FIRST PASS--> Failed to get memory for code image array \n");
                  error=1;
                  break;
                }
              IC = IC + KODE_SIZE;
             }
                
            else if ( has_label == 1)
              {
                printf("FIRST PASS--> No statement afetr label in line %d \n", line_number);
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
            
            /* storing in the struct we send to main and then to second pass everything we need for 2nd pass*/
            result->table = table;
            result->data_image = data_image;
            result->code_image = code_image;
            result->code_size = code_size;
            result->ICF = IC;
            result->DCF = DC;
           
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
  
  
  
  
  
  

