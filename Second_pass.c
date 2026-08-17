#include <stdio.h>
#include <stdlib.h>

#include "First_pass.h"
#include "symbol_table.h"
#include "instructions_f.h"
#include "instructions_f_f.h"
#include "Secondp_f.h"
#include "kidud.h"
#include "line_parser.h" 
#include "Second_pass_ido_helpers.h"

#define IC_START 100

int second_pass(const char *am_file, First_pass_result *result)
  {
    FILE *input;
    char line[MAX_LINE];
    int line_number;
    int code_i;/*location in the bite array*/
    const Instruction *ins;
    char ins_name[MAX_LINE];
    Symbol *curr_sym;/* holds the tavit from the symbol table*/
    Operand curr_ope;
    int error;
    int k_distance;/* for encoding label*/
    int ins_pos; /* holds index to the rest of the line after the ins name*/
    int curr_address;/* memmory location*/
    int external_count;/*keep track of how many external ins used*/
    External *external;/* holds external labels and IC adress*/
    int rest;
    char label[MAX_LABEL_LENGTH + 2] ;
    const char *statement;
    Line_kind kind;
    Directive dir;
    int operands_at;
    
    
    line_number=0;
    code_i = 0 ;
    error =0;
    ins_pos = 0;
    curr_address = IC_START;
    external_count =0;
    external = NULL;
    
    input = fopen(am_file,"r");
    if(input== NULL)
      {
        fprintf(stderr,"Failed to open AM file in second pass\n");
        return 0;
      }
      
    while(fgets(line,sizeof(line),input)!=NULL)
      {
        line_number++;
        /*has_label =0;*/
        
        if(empty_line(line)||comment_line(line))
          {
            continue;
          }
         /*                        3                            */ 
        /*                        ido                          */
        kind = classify_line(line);
      /* Step 3: skip a label at the start of the line. */
        rest = find_label(line, label);
        statement = line + rest;

      /* Check what appears after the optional label. */
        kind = classify_line(statement);

        /* Steps 4-6: check directive lines. */
        if (kind == LINE_DIRECTIVE)
          {
            operands_at = 0;

            /* Find the directive and its operand position. */
            if (directive_kind(statement, &operands_at, &dir) == 0)
              {
                printf("Line %d: unknown directive\n", line_number);
                error = 1;
                  continue;
              }

            /* Step 6: mark the symbol named by .entry. */
            if (dir == DIR_ENTRY)
              {
                handle_entry(result->table, statement, operands_at,line_number, &error);              
              }
             /* Other directives were handled in the first pass. */
            continue;
          }
        /*                         7                         */
        /*                      almog                       */
        /*             its an instructions line             */
        
        /*"ins_pos" will hold index to the rest of the line after the ins name and "ins_name" holds the ins name*/
        ins_pos = store_ins_name(statement,ins_name);
        /*"ins" will hold the struct with all the ins information that */
        ins = find_ins(ins_name);
        /*clearing the current operator data cells in the struct so we store new data each iteration*/
        clear_ope(&curr_ope);
        /*extrecting new data from the line  to operators struct*/
        extract_insdata(&curr_ope , statement + ins_pos,ins);
        
        /*its an instruction with labels (in LABEL_OR_REG we make sure its label) */
        if(ins->operand_pattern==REG_REG_LABEL ||(ins->operand_pattern== LABEL_OR_REG && curr_ope.is_reg == 0) 
        || ins->operand_pattern== LABEL)
          {
            /*finding the tavit in the symbol label */
            curr_sym = find_symbol(result->table,curr_ope.label);
            /*checking if theres a match for the label in the symbol table*/
            if(curr_sym == NULL)
              {
                printf("Undefined label \n");
                error =1;
                code_i = code_i + KODE_SIZE;
                continue;
              }
                       
            if(ins->format== I)
              {
                  /*checking if its a valid label */
                 if(curr_sym->kind == SYMBOL_EXTERNAL)
                    {
                      printf("Cannot use external label \n");
                      error =1;
                      code_i = code_i + KODE_SIZE;
                      continue;
                    }
                curr_address = IC_START + code_i;
                k_distance = curr_sym->value - curr_address;
                
                if( k_distance < IMM_MIN || k_distance > IMM_MAX)
                  {
                    printf(" Distance is out of range \n");
                    code_i = code_i + KODE_SIZE;
                    error =1;
                    continue;
                  }
                update_i_label(result->code_image, code_i, k_distance);
              }
              
            if(ins->format== J )
              {
                curr_address = IC_START + code_i;
                if(curr_sym->kind == SYMBOL_EXTERNAL)
                  {
                    /*save curr_sym->name and curr_address in the external-use table */    
                    if(add_external(&external,&external_count , curr_sym->name,curr_address)==0)
                      {
                        fprintf(stderr,"Failed to get memory for external use table \n");
                        error =1;
                        break;
                      }
                  }
                else
                  {
                    update_j_label(result->code_image, code_i, (unsigned long)curr_sym->value);
                  }
              }
          }     
            code_i = code_i + KODE_SIZE;       
      }
      if(error==1)
        {
          free(external);
          return 0;
        }
      
  }
