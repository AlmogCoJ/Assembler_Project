/*kidud*/
#include <stdlib.h>
#include "kidud.h" 

#define KODE_SIZE 4
#define B_MASK 0xFFUL

#define OPCODE_SHIFT 26
#define RS_SHIFT 21
#define RT_SHIFT 16
#define RD_SHIFT 11
#define FUNCT_SHIFT 6


#define REG_SHIFT 25
#define IMM_MASK 0xFFFFUL
#define ADDRESS_MASK 0x1FFFFFFUL

/* R- instruction  returns its machine word*/
static unsigned long kidud_R(const Instruction *ins , const Operand *curr_ope);

/* I- instruction, fully or partially, for the first pass*/
static unsigned long kidud_I(const Instruction *ins , const Operand *curr_ope);

/* J- instruction, fully or partially, for the first pass*/
static unsigned long kidud_J(const Instruction *ins , const Operand *curr_ope);

/*fully encoding the missing field  - I instruction */
void update_i_label(unsigned char *code_image , int code_i, long distance);

/*fully encoding the missing field - J instruction */
void update_j_label(unsigned char *code_image, int code_i, unsigned long address);


int store_kode(unsigned char **code_image , int *code_size , unsigned long kode)
  {
    unsigned char *temp;
    
    temp = realloc(*code_image , *code_size + KODE_SIZE);
    
    if(temp == NULL)
      {
        return 0;
      }
    
    *code_image = temp;
    
    (*code_image)[*code_size]=(unsigned char)(kode & B_MASK);
    
    (*code_image)[*code_size +1]=(unsigned char)((kode >> 8)&B_MASK);
    
    (*code_image)[*code_size+2]=(unsigned char)((kode >>16)&B_MASK);
    
    (*code_image)[*code_size+3]=(unsigned char)((kode >> 24)&B_MASK);
    
    *code_size = *code_size + KODE_SIZE;
    
    return 1;
  }





/* selects the right kidud function and returns 32 bit machine code*/
unsigned long kidud_instruction(const Instruction *ins , const Operand *curr_ope)
  {
    switch (ins->format)
      {
        case R:
          return kidud_R(ins , curr_ope);
          
        case I:
          return kidud_I(ins , curr_ope);
          
        case J:
          return kidud_J(ins , curr_ope);
      }
    return 0;
  }
  
/* R- instruction  returns its machine word*/
static unsigned long kidud_R(const Instruction *ins , const Operand *curr_ope)
  {
    unsigned long k;
    int rs;
    int rt;
    int rd;
    int funct;
    int opcode;
    unsigned long shift_val;
    
    k=0;
    rs=0;
    rt=0;
    rd=0;
    funct = ins->funct;
    opcode = ins->opcode;
    
    if(ins->operand_pattern == REG_REG_REG)
      {
        rs =curr_ope->reg1;
        rt =curr_ope->reg2;
        rd =curr_ope->reg3;
      }
      
    else if(ins->operand_pattern == REG_REG)
      {
        rs =curr_ope->reg1;
        rt=0;
        rd =curr_ope->reg2;
      }
      
    shift_val = (unsigned long)opcode;
    shift_val = shift_val<<OPCODE_SHIFT;
    k = k|shift_val;
    
    shift_val = (unsigned long)rs;
    shift_val = shift_val<<RS_SHIFT;
    k = k|shift_val;
    
    shift_val = (unsigned long)rt;
    shift_val = shift_val<<RT_SHIFT;
    k = k|shift_val;
    
    shift_val = (unsigned long)rd;
    shift_val = shift_val<<RD_SHIFT;
    k = k|shift_val;
    
    shift_val = (unsigned long)funct;
    shift_val = shift_val<<FUNCT_SHIFT;
    k = k|shift_val;
    
    return k;
  }


/* I- instruction, fully or partially, for the first pass*/
static unsigned long kidud_I(const Instruction *ins , const Operand *curr_ope)
  {
    unsigned long k;
    int rs;
    int rt;
    long imm;
    int opcode;
    unsigned long shift_val;
    
    k=0;
    rs=0;
    rt=0;
    imm=0;
    opcode= ins->opcode;
    
    if(ins->operand_pattern == REG_IMM_REG)
      {
        rs= curr_ope->reg1;
        rt= curr_ope->reg2;
        imm= curr_ope->imm1;
      }
      
    else if(ins->operand_pattern == REG_REG_LABEL)
      {
        rs= curr_ope->reg1;
        rt= curr_ope->reg2;
        imm = 0;
      }
      
    shift_val= (unsigned long) opcode;
    shift_val = shift_val << OPCODE_SHIFT;
    k = k|shift_val;
    
    shift_val= (unsigned long) rs;
    shift_val = shift_val << RS_SHIFT;
    k = k|shift_val;
    
    shift_val= (unsigned long) rt;
    shift_val = shift_val << RT_SHIFT;
    k = k|shift_val;
    
    shift_val= (unsigned long) imm;
    shift_val = shift_val & IMM_MASK;
    k = k|shift_val;
    
    return k;
  }
  
  /* J- instruction, fully or partially, for the first pass*/
static unsigned long kidud_J(const Instruction *ins , const Operand *curr_ope)
  {
    unsigned long k;
    unsigned long address;
    int reg;
    int opcode;
    unsigned long shift_val;
    
    k=0;
    shift_val=0;
    address=0;
    reg=0;
    opcode=ins->opcode;
    
    if(ins->operand_pattern == LABEL_OR_REG)
      {
        if(curr_ope->is_reg == 1)
          {
            reg=1;
            address= (unsigned long)curr_ope->reg1;
          }
        else
          {
            reg =0;
            address =0;
          }
      }
    
    else if(ins->operand_pattern == LABEL)
      {
        reg =0;
        address =0;
      }
    
    else if(ins->operand_pattern == NONE)
      {
        reg = 0;
        address = 0;
      }
      
      shift_val = (unsigned long)opcode;
      shift_val = shift_val << OPCODE_SHIFT;
      k = k|shift_val;
      
      shift_val = (unsigned long)reg;
      shift_val = shift_val << REG_SHIFT;
      k = k|shift_val;
      
      shift_val = address;
      shift_val = shift_val & ADDRESS_MASK;
      k = k|shift_val;
      
      return k;
  }
  
  
  
  
  /*                              for second pass                  */
  
  /*fully encoding the missing field  - I instruction */
void update_i_label(unsigned char *code_image , int code_i, long distance)
    {
      unsigned long k ;
      
      k = (unsigned long)distance;
      k = k & IMM_MASK;
      
      code_image[code_i] = (unsigned char)( k & B_MASK);
      code_image[code_i + 1 ] = (unsigned char)(( k >> 8) & B_MASK);
      
    }
 
 /*fully encoding the missing field - J instruction */
void update_j_label(unsigned char *code_image, int code_i, unsigned long address)
  {
    unsigned long k;

    k = address & ADDRESS_MASK;

    code_image[code_i] = (unsigned char)(k & B_MASK);
    code_image[code_i + 1] = (unsigned char)((k >> 8) & B_MASK);
    code_image[code_i + 2] = (unsigned char)((k >> 16) & B_MASK);

    code_image[code_i+ 3] = (unsigned char)(code_image[code_i+ 3]  | (k >> 24));
        
        
  }
