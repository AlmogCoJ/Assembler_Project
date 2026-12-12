/*holding insctructions table , checking valid instruction names , checking valid data structure*/ 
#include <string.h>
#include "symbol_table.h"
#include "instructions_f.h"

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





const Instruction ins_table[] =
  {
    {"add", R, 1, 0, 3, REG_REG_REG},
    {"sub", R, 2, 0, 3, REG_REG_REG},
    {"and", R, 3, 0, 3, REG_REG_REG},
    {"or",  R, 4 ,0 ,3, REG_REG_REG},
    {"nor", R ,5,0,3, REG_REG_REG},
    
    {"move",R,1,1,2,REG_REG},
    {"mvhi",R,2,1,2,REG_REG},
    {"mvlo",R,3,1,2,REG_REG},
    
    {"addi",I,0,10,3,REG_IMM_REG},
    {"subi",I,0,11,3,REG_IMM_REG},
    {"andi",I,0,12,3,REG_IMM_REG},
    {"ori",I,0,13,3,REG_IMM_REG},
    {"nori",I,0,14,3,REG_IMM_REG},
    
    {"bne",I,0,15,3,REG_REG_LABEL},
    {"beq",I,0,16,3,REG_REG_LABEL},
    {"blt",I,0,17,3,REG_REG_LABEL},
    {"bgt",I,0,18,3,REG_REG_LABEL},
    
    {"lb",I,0,19,3,REG_IMM_REG},
    {"sb",I,0,20,3,REG_IMM_REG},
    {"lw",I,0,21,3,REG_IMM_REG},
    {"sw",I,0,22,3,REG_IMM_REG},
    {"lh",I,0,23,3,REG_IMM_REG},
    {"sh",I,0,24,3,REG_IMM_REG},
    
    {"jmp",J,0,30,1,LABEL_OR_REG},
    {"la",J,0,31,1,LABEL},
    {"call",J,0,32,1,LABEL},
    {"hlt",J,0,63,0,NONE},
    {NULL,0,0,0,0}
  };

/*  ---------------------prototypes------------------------------------*/
const Instruction *find_ins(const char *name);

/* checks for 3 valid registers in the line*/
int check_REG_REG_REG(const char *line);

/* checks for 2 valid registers in the line*/
int check_REG_REG(const char *line);

/* checks for 2 valid registers in the line and 1 immediate beetwin them */
int check_REG_IMM_REG(const char *line);

/* checks for 2 valid registers in the line and a label */
int check_REG_REG_LABEL(const char *line);

/* checks for 1 label or 1 register */
int check_LABEL_OR_REG(const char *line);

/* checks for 1 label */
int check_LABEL(const char *line);


int check_NONE(const char *line);

/* will check if the data strcuture is valid to the instruction*/
int ins_check(const char *line ,const Instruction *ins);


int store_ins_name(const char *line , char *name);

/* if the register is valid we return its value , if not we return -1*/
int check_reg(const char *line , int *pos);

/* if the immed is valid we return its value , if not we return 32768 */
long check_imm(const char *line , int *pos);


int check_label(const char *line, int *pos );


/* if the word is an instruction we will get the info we need , if its not , we get NULL*/
const Instruction *find_ins(const char *name)
  {
    int i;
    
    i =0;
    
    while(ins_table[i].name!=NULL)
      {
        if(strcmp(name,ins_table[i].name)==0)
          {
            return &ins_table[i];
          }
        i++;
      }
    return NULL;
}
  
 /* will check if the data strcuture is valid to the instruction*/
int ins_check(const char *line ,const Instruction *ins)
  {
    if(ins == NULL)
      {
        return 0;
      }
      
    switch(ins->operand_pattern)
      {
        case REG_REG_REG:
          return check_REG_REG_REG(line);
          
        case REG_REG:
          return check_REG_REG(line);
          
        case REG_IMM_REG:
          return check_REG_IMM_REG(line);
          
        case REG_REG_LABEL:
          return check_REG_REG_LABEL(line);
          
        case LABEL_OR_REG:
          return check_LABEL_OR_REG(line);
          
        case LABEL:
          return check_LABEL(line);
          
        case NONE:
          return check_NONE(line);
      }
      return 0;
  }
  
  
/* if the register is valid we return its value , if not we return -1*/
int check_reg(const char *line , int *pos)
  {
    int val;
    val = 0;

    if(line[*pos]!='$')
      {
        return -1;
      }
    (*pos)++;
    if(line[*pos]<'0'||line[*pos]>'9')
      {
        return -1;
      }
      
    if(line[*pos] == '0' && line[*pos+1] >= '0' && line[*pos+1] <= '9')
      {
        return -1;
      }
      
    val = line[*pos]-'0';
    (*pos)++;
    if(line[*pos]>='0'&&line[*pos]<='9')
      {
        val = val * 10 + (line[*pos] - '0');
        (*pos)++;
      }
    if(val>31)
      {
        return -1;
      }
    return val;
  }

/* if the immed is valid we return its value , if not we return 32768 */
long check_imm(const char *line , int *pos)
  {
    long val;
    int s;
    int curr;
    
    val =0;
    s=1;
    curr =0;
    if(line[*pos]=='-'|| line[*pos] == '+')
      {
        if(line[*pos]=='-')
          {
             s=-1;
          }
        (*pos)++;
      }
    if(line[*pos] < '0' || line[*pos] > '9')
      {
        return IMM_FAIL;
      }
    while(line[*pos]>='0' &&  line[*pos]<= '9')
      {
        curr = line[*pos]-'0';
        val =val *10 +curr;
        (*pos)++;
        if(val>32768)
          {
            return IMM_FAIL;
          }
      }
      if(line[*pos] != ' ' && line[*pos] != '\t' && line[*pos] != ',' && line[*pos] != '\n' && line[*pos] != '\0')
        {
          return IMM_FAIL;
        }
      val= val * s;
      if(val<IMM_MIN||val>IMM_MAX)
        {
          return IMM_FAIL;
        }
      return val;
  }
  
/* checks for 1 label used ido's function from "symbols.h" */
int check_label(const char *line, int *pos ) /* we also promote pos because ido only check valid*/
  {
  
   char name[MAX_LABEL_LENGTH+2];
   const char *message;
   int name_pos;
   int label;
   
   name_pos=0;
   
   while(line[*pos] != ' ' && line[*pos] != '\t' && line[*pos] != '\n' && line[*pos] != '\0')
    {
      if(name_pos < MAX_LABEL_LENGTH+1)
        {
          name[name_pos] = line[*pos];
          name_pos++;
        }
      (*pos)++;
    }
    
  name[name_pos]='\0';
  
  label = valid_label_name(name, &message);
   
   if(label==0)
    {
      return 0;
    }
   return 1;
  }
  
/* checks for 3 valid registers in the line*/
int check_REG_REG_REG(const char *line)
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
    if(reg1==-1)
      {
        return 0;
      }
   
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
    if(line[pos] != ',')
      {
        return 0;
      }
    pos++;
    
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
    reg2 =check_reg(line,&pos);
    if(reg2==-1)
      {
        return 0;
      }
   
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
    if(line[pos] != ',')
      {
        return 0;
      }
    pos++;
    
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
    reg3= check_reg(line,&pos);
    if(reg3==-1)
      {
        return 0;
      }
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
    if(line[pos]=='\0' || line[pos]=='\n')
        {
          return 1;
        }
    return 0;
  }

/* checks for 2 valid registers in the line*/
int check_REG_REG(const char *line)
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
    if(reg1==-1)
      {
        return 0;
      }
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
    if(line[pos] != ',')
      {
        return 0;
      }
    pos++;
    
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
    reg2 =check_reg(line,&pos);
    if(reg2==-1)
      {
        return 0;
      }
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
    if(line[pos]=='\0' || line[pos]=='\n')
        {
          return 1;
        }
    return 0;
  }
  
  /* checks for 2 valid registers in the line and 1 immediate beetwin them */
int check_REG_IMM_REG(const char *line )
  {
    int pos;
    int reg1;
    long im1;
    int reg2;
    
    pos=0;
    
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
    reg1 =check_reg(line,&pos);
    if(reg1==-1)
      {
        return 0;
      }
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
    if(line[pos] != ',')
      {
        return 0;
      }
    pos++;
    
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
    im1 = check_imm(line,&pos);
    if(im1== IMM_FAIL)
      {
        return 0;
      }
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
    if(line[pos] != ',')
      {
        return 0;
      }
    pos++;
    
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
    reg2= check_reg(line,&pos);
    if(reg2==-1)
      {
        return 0;
      }
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
    if(line[pos]=='\0' || line[pos]=='\n')
        {
          return 1;
        }
    return 0;
  }
  
  /* checks for 2 valid registers in the line and a label */
int check_REG_REG_LABEL(const char *line)
  {
    int pos ;
    int reg1;
    int reg2;
    int label;
    
    pos =0;
    
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
    reg1 =check_reg(line,&pos);
    if(reg1==-1)
      {
        return 0;
      }
   
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
    if(line[pos] != ',')
      {
        return 0;
      }
    pos++;
    
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
    reg2 =check_reg(line,&pos);
    if(reg2==-1)
      {
        return 0;
      }
   
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
    if(line[pos] != ',')
      {
        return 0;
      }
    pos++;
    
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
      label= check_label(line,&pos);
      if(label==0)
        {
          return 0;  
        }
      while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
    if(line[pos]=='\0' || line[pos]=='\n')
        {
          return 1;
        }
    return 0;
  }
  
  /* checks for 1 label or 1 register */
int check_LABEL_OR_REG(const char *line)
  {
    int pos;
    int reg1;
    int label;
    
    pos=0;
    
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
    if(line[pos]=='$')
      {
        reg1 =check_reg(line,&pos);
        if(reg1==-1)
          {
            return 0;
          }
        while(line[pos] == ' ' || line[pos] == '\t')
          {
            pos++;
          }
        if(line[pos]=='\0' || line[pos]=='\n')
          {
            return 1;
          }
        return 0;
      }
      
    if(line[pos]!='$')
      {
        label = check_label(line,&pos);
        
        if(label==0)
          {
            return 0;
          }
        while(line[pos] == ' ' || line[pos] == '\t')
          {
            pos++;
          }
        if(line[pos]=='\0' || line[pos]=='\n')
          {
            return 1;
          }
      }
      return 0;
  }




int check_LABEL(const char *line)
  {
    int pos;
    int label;
    
    pos =0;
    
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
    label = check_label(line,&pos);
    if(label==0) 
      {
        return 0;
      }
    while(line[pos] == ' ' || line[pos] == '\t')
      {
        pos++;
      }
    if(line[pos]=='\0' || line[pos]=='\n')
      {
        return 1;
      }
    return 0;
  }



int check_NONE(const char *line)
  {
    int pos;
    
    pos = 0;
    
    while(line[pos]==' '||line[pos]=='\t')
      {
        pos++;
      }

    if(line[pos]=='\0' || line[pos]=='\n')
      {
        return 1;
      }
    return 0;
  }
  
  
int store_ins_name(const char *line , char *name)
  {
    int l_pos;
    int n_pos;
    
    l_pos =0;
    n_pos=0;
    while(line[l_pos] == ' ' || line[l_pos] == '\t')
      {
        l_pos++;
      }
      
    while(line[l_pos] != ' ' && line[l_pos] != '\t' && line[l_pos] != '\n' && line[l_pos] != '\0')
      {
        name[n_pos] = line[l_pos];
        n_pos++;
        l_pos++;
      }
    name[n_pos]='\0';
    
    return l_pos;
  }
