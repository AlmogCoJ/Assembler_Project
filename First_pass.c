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
  int after;/*-----------ido*/
  int size;/*-----------ido*/
  char label[MAX_LABEL + 2];
  int kind;/* what is the line kind  0 if empty 1 if comment 2 if data 3 if instruction*/
  int k_check;
  Directive dir;/*-----------ido*/
  Data_image *image;/*-----------ido*/livdok1
  const char *message;/*-----------ido*/
  int is_data;/*-----------ido*/
  Symbol *table;/*-----------ido*/

  
  k_check=0;
  line_number = 0;
  IC = 100;
  DC =0;
  error=0;
  code_image= NULL;
  data_image= NULL;/*-----------ido*/ livdok1
  code_size=0;
  rest = 0;
  has_label= 0;
  after= 0;
  size= 0;
  kind =0;
  kode=0;
  is_data=0;
  table = NULL;
  
  
  input = fopen(am_file,"r");
  if(input == NULL)
    {
      printf("Failed to open AM file \n");
      return 0;
    }
  
  while(fgets(line,sizeof(line),input)!=NULL)
    {
      line_number++;
      
      if(empty_line(line)|| comment_line(line))
        {
          continue;
        }
    
    kind =classify_line(line);
    
    if(kind == 2)
      {
        /* data - ido*/
        if (directive_kind(line + rest, &after, &dir) == 0)
            {
              printf("line %d: unknown directive\n", line_number);
              error = 1;
            }
          else if (dir == DIR_EXTERN)
            {
              if (handle_extern(table, line + rest, after, line_number, &error) == 0)                          
                {
                  return 1;
                }
            }
          else if (dir == DIR_ENTRY)
            {
              /* .entry is handled in the second pass. */
            }
          else
            {
              size = store_data(dir, line + rest, after, image, &message);
              if (message != NULL)
                {
                  printf("line %d: %s\n", line_number, message);
                  error = 1;
                }
              else
                {
                  is_data = 1;
                }  
            }
      }
      
    if(kind == 3)
      {
        /* instruction almog */
        
        ins = find_ins(line);
        if(ins != NULL)
          {
            ins_valid =ins_check(line , ins );
            if(ins_valid==0)
              {
                printf("Invalid data structure for instruction line %d \n" ,line_number);
                continue;
              }
              
            extract_insdata(&curr_ope,line,ins);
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
        
      }
    /* if theres a label we get the index after the label , else we get 0*/ 
    rest = find_label(line, label);
    
    if(rest!=0)
      {
        has_label=1;  
      }
    if(rest == 0)
      {
        has_label=0;
        /*---------------------------NOTE TO US - CHECK IF WE NEED TO PRINT ERROR ____---- UNKNKOWN LINE-----------------------------*/
      }
      
      if (has_label == 1 &&(kind == LINE_INSTRUCTION || is_data == 1 ||kind == LINE_BLANK || kind == LINE_COMMENT))
        {
          if (add_label(table, label, kind, is_data, IC, DC, line_number,&error) == 0)
            {
              return 1;
            }
        }
      /* Save the label first, then move the correct counter. */
      if (kind == LINE_INSTRUCTION)
        {
          IC += FIRST_PASS_INSTRUCTION_SIZE;
        }
      if (is_data == 1)
        {
          DC += size;
        }
    }

  *ICF = IC;
  *DCF = DC;

    if (error == 1)
      {
        return 1;
      }

    update_data_symbols(*table, IC);
    return 0;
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
  
  
  
  /*draft for finding instruction line
  1) ido's functions tells me if its instruction
  2) i use ins=find_ins("name"); to get the whole instruction block from the instrcution table (ins have to be handeld first?)
  3) we use ins check to check the data structure after the ins - we send the line and the ins , returns 1 if its okay and 0 if not(send the line afer the name
  4) we create struct to extract the data to ,+we store operand_pattern, - Operand curr_operand;
  3) we use operand pattern_pattern to decide wich extract function to use - GET_....
  5) we encode we kidud functions 
  6) we save CODE_IMAGE and updating ic */
