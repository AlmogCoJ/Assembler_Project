/*extrecting instructions data*/
#include "instructions_f.h"

typedef struct
{
    int reg1;
    int reg2;
    int reg3;
    long imm1;
    char label[MAX_LABEL_LENGTH + 1]; /* form ido*/
    int is_reg;
} Operand;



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

/* send index afer the instrcution*/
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
