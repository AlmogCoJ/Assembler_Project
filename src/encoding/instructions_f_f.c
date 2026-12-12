/*extrecting instructions data*/

#include "instructions_f_f.h"



#define R 1
#define I 2
#define J 3

#define REG_REG_REG 1
#define REG_REG 2

#define REG_IMM_REG 3
#define REG_REG_LABEL 4

#define LABEL_OR_REG 5
#define LABEL 6
#define NONE 0

#define IMM_MIN -32768
#define IMM_MAX 32767
#define IMM_FAIL 32768



/* ---    P r o t o t y p e s   -----*/

/*copies a label into lname & advances the os to the first char after the lavel*/
void copy_label(const char *line, int *pos, char *lname);

/*extracts 3 register from the line*/
void get_REG_REG_REG(const char *line, Operand *curr_ope);

/*extracts 2 register from the line*/
void get_REG_REG(const char *line, Operand *curr_ope);

/*extracts 2 register from the line and the immediate beetwin them*/
void get_REG_IMM_REG(const char *line , Operand *curr_ope );

/*extracts 2 register from the line and the label */
void get_REG_REG_LABEL(const char *line , Operand *curr_ope);

/*extracts either register or label */
void get_LABEL_OR_REG(const char *line , Operand *curr_ope);

/*extracts label */
void get_LABEL(const char *line , Operand *curr_ope);

/*clears operand struct for next line*/
void clear_ope(Operand *curr_ope);


/*send the index after the instruction name - extracting the data to struct base on operand_pattern*/
void extract_insdata(Operand *curr_ope , const char *line ,const Instruction *ins )
  {
    switch(ins->operand_pattern)
      {
        case REG_REG_REG:
          get_REG_REG_REG(line,curr_ope);
          break;
          
        case REG_REG:
          get_REG_REG(line,curr_ope);
          break;
          
        case REG_IMM_REG:
          get_REG_IMM_REG(line,curr_ope);
          break;
          
        case REG_REG_LABEL:
          get_REG_REG_LABEL(line,curr_ope);
          break;
          
        case LABEL_OR_REG:
          get_LABEL_OR_REG(line,curr_ope);
          break;
          
        case LABEL:
          get_LABEL(line,curr_ope);
          break;
        
        case NONE:
          break;
      }
  }



/*copies a label into lname & advances the os to the first char after the lavel*/
void copy_label(const char *line, int *pos, char *lname)
{
    int i;

    i = 0;

    while(line[*pos]!=' ' && line[*pos]!='\t' && line[*pos]!='\n'&&line[*pos]!='\0')
      {
        lname[i] = line[*pos];
        i++;
        (*pos)++;
      }

    lname[i] = '\0';
}

/*extracts 3 register from the line*/
void get_REG_REG_REG(const char *line, Operand *curr_ope)
  {
    int pos ;
    int reg1;
    int reg2;
    int reg3;
    
    pos =0;
    
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
      
    reg1 =check_reg(line,&pos);

    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
 
    pos++;
    
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
      
    reg2 =check_reg(line,&pos);

    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
   
    pos++;
    
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
      
    reg3= check_reg(line,&pos);
 
    curr_ope->reg1=reg1;
    curr_ope->reg2=reg2;
    curr_ope->reg3=reg3;
  }



void get_REG_REG(const char *line, Operand *curr_ope)
  {
    int pos ;
    int reg1;
    int reg2;

    pos =0;
    
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
      
    reg1 =check_reg(line,&pos);

    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
 
    pos++;
    
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
      
    reg2 =check_reg(line,&pos);

    curr_ope->reg1=reg1;
    curr_ope->reg2=reg2;
   
  }
  
  /*extracts 2 register from the line and the immediate beetwin them*/
void get_REG_IMM_REG(const char *line , Operand *curr_ope )
  {
    int pos;
    int reg1;
    long imm1;
    int reg2;
    
    pos=0;
    
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
    reg1 =check_reg(line,&pos);
  
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
  
    pos++;
    
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
      
    imm1 = check_imm(line,&pos);

    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }

    pos++;
    
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
      
    reg2= check_reg(line,&pos);
    
    curr_ope->reg1=reg1;
    curr_ope->imm1=imm1;
    curr_ope->reg2=reg2;
  }
  
  /*extracts 2 register from the line and the label */
void get_REG_REG_LABEL(const char *line , Operand *curr_ope)
  {
    int pos ;
    int reg1;
    int reg2;
    
    pos =0;
    
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
      
    reg1 =check_reg(line,&pos);
   
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }

    pos++;
    
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
      
    reg2 =check_reg(line,&pos);
   
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }

    pos++;
    
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
      
    curr_ope->reg1=reg1;
    curr_ope->reg2=reg2;
    copy_label(line,&pos,curr_ope->label);
  }
  
  /*extracts either register or label */
void get_LABEL_OR_REG(const char *line , Operand *curr_ope)
  {
    int pos;
    int reg1;
    
    pos=0;
    
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
    if(line[pos]=='$')
      {
        reg1 =check_reg(line,&pos);
        
        curr_ope->reg1=reg1;
        curr_ope->is_reg=1;
      }
      
    else
      {
        copy_label(line,&pos,curr_ope->label);
        
        curr_ope->is_reg=0;
      }
  }
  
  /*extracts  label */
void get_LABEL(const char *line , Operand *curr_ope)
  {
    int pos;
    
    pos =0;
    
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
      
    copy_label(line,&pos,curr_ope->label);
  }
  
  
  /*clears operand struct for next line*/
void clear_ope(Operand *curr_ope)
  {
    curr_ope->reg1 =0;
    curr_ope->reg2=0;
    curr_ope->reg3=0;
    curr_ope->imm1=0;
    curr_ope->label[0] = '\0';
    curr_ope->is_reg=0;
  }
