#include<stdio.h>
#include<string.h>
#include <stdlib.h>
#include "Pre_assembler.h"
#define MAX_LINE 82

struct Macro/* storing the full mcros in structs*/
{
  char name[MAX_LINE];
  char *text;
  int text_size;
};

/*-----prototypes---------*/

int find_mcro(const char *line);
void store_mcro(Macro *mac, const char *line, int name_pos);
int find_mcroend(const char *line);
int store_mcrotxt(Macro *mac, const char *line);
char *o_fname(const char *fname);
void free_mcros(Macro *mcros, int count);
int check_mcname(const char *name);
int fmcro_call (const Macro *mcros , int mcros_count , const char *line);
int mcro_already_exists(const Macro *mcros, int current_index, const char *name);

/* MAIN FUNCION*/
char *pre_assembler(const char *input_filename , Macro **mcros_out, int *mcros_count_out)
{
  int mc_index;/* storing mcro index inside the line and , when =-1 theres no mcro*/
  FILE *input;
  Macro *mcros;
  Macro *temp; /*for realloc*/
  int file_error;/*1= found at least one error and we delete , 0 = okay*/ 
  int mcros_count;
  const char *filename;
  char *output_fname;
  FILE *output;
  char line[MAX_LINE];
  int copy_mcro;/*did we finish mcro? if not we copy 1=we copy=mcroend not found , 0= mcroend found dont finish copy , -1= bad mcroend */
  int fmcro;/*are we inside a mcro? 1=yes , 0=no*/
  int l_check;/*checks the rest of the line to make sure we only get txt after '\n'*/
  int line_num;
    
  mcros = NULL;
  mcros_count=-1;
  copy_mcro =0;
  fmcro=0;
  file_error=0;
  line_num =0;
  
  *mcros_out= NULL;
  *mcros_count_out = 0;
  
  
  filename = input_filename;/* pointing to the curr file*/
  input = fopen(input_filename,"r");
  if(input==NULL)
    {
      printf("PRE ASSEMBLER--> Failed to to open file %s\n",filename);
      return NULL;
    }
  else
    {
      output_fname=o_fname(input_filename);
      if(output_fname == NULL)
        {
          printf("PRE ASSEMBLER--> Failed to get memory for output filename\n");
          fclose(input);
          return NULL;
        }
      output = fopen(output_fname,"w");
      if(output== NULL)
        {
          printf("PRE ASSEMBLER--> Failed to open output file %s\n", output_fname);
          free(output_fname);
          fclose(input);
          return NULL;
        }
      while(fgets(line,sizeof(line),input)!=NULL) /* Running the File line by line*/
        {
          line_num++;
          if(strlen(line) == MAX_LINE - 1 &&strchr(line, '\n') == NULL )
            {
              printf("PRE ASSEMBLER--> ERROR input file line %d with more then 80 chars \n",line_num);
              file_error =1;
                
              l_check= fgetc(input);
              while(l_check!='\n' && l_check != EOF)
                {
                  l_check = fgetc(input);
                }
              continue;
            }
              
          copy_mcro =find_mcroend(line);
          mc_index = find_mcro(line);
          
          /* if we are not in a mcro and there no "mcro" in that line we copy the whole line or using mcro */
          if(fmcro==0&&mc_index==-1)
            {
              int mcro_num;
              mcro_num = fmcro_call(mcros,mcros_count+1,line);
              if(mcro_num== -1)
                {
                  if(fputs(line,output)==EOF)
                    {
                      printf("PRE ASSEMBLER--> Failed to write macro \n");
                      file_error =1;
                      break;
                    }
                  continue;
                }
              if(mcros[mcro_num].text != NULL)
                {
                  if(fputs(mcros[mcro_num].text,output)==EOF)
                    {
                      printf("PRE ASSEMBLER--> Failed to write macro \n");
                      file_error =1;
                      break;
                    }
                }
              continue;
              }
                
          /*if we are insied a mcro and didnt fine a "mcroend" we store all the txt till we get to mcroend*/      
          if(fmcro==1)
            {
              if(copy_mcro ==-1)
                {
                  printf("PRE ASSEMBLER--> invalid mcroend was found in line %d \n",line_num);
                  file_error=1;
                  continue;
                }
              if(copy_mcro ==1)
                {
                  if (store_mcrotxt(&mcros[mcros_count], line) == 0)
                    {
                      printf("PRE ASSEMBLER--> Failed to get memory for macro text\n");
                      file_error=1;
                      break;
                    }
                }
              else
                {
                  fmcro=0;
                }
            }
            
           /* we are not inside a mcro copy loop and we found a new mcro se we copy the name while checking it*/ 
          else if(mc_index>-1) 
            {
              mcros_count++;
              temp = realloc(mcros,(mcros_count +1) * sizeof(Macro));
          
              if(temp==NULL)
                {
                  printf("PRE ASSEMBLER--> Failed to get memory for mcro\n");
                  mcros_count--;
                  file_error =1;
                
                  break;
                }
              
              mcros = temp;
              mcros[mcros_count].text = NULL;
              mcros[mcros_count].text_size = 0;
              store_mcro(&mcros[mcros_count], line, mc_index);
              
              if(mcros[mcros_count].name[0] == '\0')
                {
                  printf("PRE ASSEMBLER--> mcro has no name line %d \n", line_num);
                  file_error =1;
                  fmcro =0;
                  mcros_count--;
                  continue;
                }
              if(check_mcname(mcros[mcros_count].name)==1)
                {
                  printf("PRE ASSEMBLER--> Bad macro name found line %d \n",line_num);
                  file_error=1;
                  fmcro=0;
                  mcros_count--;
                  continue;
                }
                if(mcro_already_exists(mcros, mcros_count, mcros[mcros_count].name) == 1)
                  {
                    printf("PRE ASSEMBLER--> mcro %s is already defined in line %d\n",mcros[mcros_count].name, line_num);
                    file_error = 1;
                    mcros_count--;
                    continue;
                  }
              fmcro=1;
              copy_mcro =1;
            }
        }
        
        fclose(output); 
        fclose(input);
        if(file_error ==1)
          {
            free_mcros(mcros, mcros_count+1);
            remove(output_fname);
            free(output_fname);
            return NULL;
          }
          *mcros_out = mcros;
          *mcros_count_out = mcros_count +1;
          return output_fname;
        }
}

/*
=======================================================================================================
||                                                                                                   ||
||                                                                                                   ||
||                                                                                                   ||
||                             F   U   N   C    T   I   O    N   S                                   ||
||                                                                                                   ||
||                                                                                                   ||
=======================================================================================================
*/

/*mcro search function - return -1 if no mcro in line - else return mcro index ----------------------------------------------*/
int find_mcro(const char *line)
{
  const char *pos = line;
  while (*pos == ' '|| *pos == '\t')
    {
      pos++;
    }
    if(strncmp(pos,"mcro",4)!=0)
      {
        return -1;
      }
    if(pos[4]==' ' || pos[4]=='\t' ||pos[4]=='\n' || pos[4]=='\0')
      {
        return (int)(pos - line) + 4;
      }
    return -1;
}

/*mcroend search function - return 0 if mcroend was found, otherwise return 1 and -1 if mcroend was bad---------------------*/
int find_mcroend(const char *line)
{
  while (*line == ' '|| *line == '\t')
    {
      line++;
    }
    if(strncmp(line,"mcroend",7)!=0)
      {
        return 1;
      }
      
    line+=7;
      
    while(*line == ' '|| *line == '\t')
      {
        line++;
      }
   if(*line=='\n'||*line== '\0')
    {
      return 0;
    }
  return -1;
}
    
    
/*getting index&struct and copying the name to sctruct--------------------------------*/
void store_mcro(Macro *mac ,const char *line,int name_pos)
{
  int mcname_index;/* in the struct name*/
  mcname_index = 0;
  while(line[name_pos] == ' ' || line[name_pos] == '\t')
    {
      name_pos++;
    }
    while(line[name_pos]!='\0'&&line[name_pos]!='\n'&&line[name_pos]!=' '&&line[name_pos]!='\t'&&mcname_index<MAX_LINE -1)
      {
        mac->name[mcname_index] = line[name_pos];
        mcname_index ++;
        name_pos++;
      }
    while(line[name_pos]== ' ' || line[name_pos] == '\t')/* from here we check for another letters in the same line*/
      {
        name_pos++;
      }
    if(line[name_pos]=='\n'||line[name_pos]== '\0')
      {
        mac->name[mcname_index] ='\0';
      }
      else
        {
          mac->name[0]='\0';
        }
        
    
}

/*gettin index and&struct and copying the mcro to the structs text*/
int store_mcrotxt(Macro *mac , const char *line )
{
  int line_pos;
  int mctext_index;
  char *temp;
  int line_length;
  line_length = strlen(line);
  temp= realloc(mac->text,mac->text_size + line_length +1);
  
  if(temp==NULL)
    {
      return 0;
    }
    mac->text = temp;
  line_pos=0;
  mctext_index=mac->text_size;
  while(line[line_pos] != '\0' && line[line_pos]!= '\n')
    {
      mac->text[mctext_index]=line[line_pos];
      mctext_index++;
      line_pos++;
    }
  if(line[line_pos]== '\n')
    {
      mac->text[mctext_index]='\n';
      mctext_index++;
    }
    mac->text[mctext_index] = '\0';
    mac->text_size = mctext_index;
    return 1;
}

/*------------- setting up output filename------------*/
char *o_fname(const char *fname)
{
  char *output_name;
  int len;
  len = strlen(fname);
  
  
  if(len< 3 || fname[len-3] != '.' || fname[len-2] != 'a' || fname[len-1] != 's' )
    {
      return NULL;
    }
  
  output_name = malloc(len+1);
  
  if (output_name == NULL)
    {
      return NULL;
    }
    
  strcpy(output_name,fname);
  
  output_name[len -1 ] = 'm';
  
  return output_name;
}

/*free mcros*/
void free_mcros(Macro *mcros, int count)
  {
    int i;
    for (i = 0; i < count; i++)
      {
        free(mcros[i].text);
      }
    free(mcros);
}

/*--------- we check the mcro name --> 1= mcro name is not good , 0 mcro name is okay */
int check_mcname(const char *name)
{
  int index;
  int length;
  static const char *forbidden_names[] = 
      {
        "add","sub","and","or","nor","move","mvhi","mvlo","addi","subi","andi","ori","nori","bne","beq","blt",
        "bgt","lb","sb","lw","sw","lh","sh","jmp","la","call","hlt",".db",".dw",".dh",".asciz",".entry",".extern",
        "mcro","mcroend","db","dw","dh","asciz","entry","extern",NULL
      };
      
      if(name[0] == '\0')
        {
          return 1;
        }
        
      if(!((name[0]>= 'a' && name[0]<= 'z') || (name[0] >= 'A' && name[0] <= 'Z')))
        {
          return 1;
        }
        
      length =0;
        
      while(name[length] != '\0')
        {
          if(!((name[length] >='a' && name[length]  <= 'z') || (name[length]>= 'A' && name[length] <= 'Z') || 
          (name[length] >= '0' && name[length] <= '9') || name[length]  == '_'))
            {
              return 1;
            }
            
          length++;
          
          if(length > 31)
            {
              return 1;
            }
        }
      
      for (index = 0; forbidden_names[index] != NULL; index++) 
        {
          if (strcmp(name, forbidden_names[index]) == 0) 
            {
              return 1;
            }
        }
    return 0;
}

/*---------- checking if the line has a mcro name in it , -1 = no mcro name , fi theres one we get the index of the mcro */
int fmcro_call (const Macro *mcros , int mcros_count , const char *line)
{ 
  int word_index;
  int word_len;
  int pos;
  int mc_index;
  word_index = 0;
  word_len=0;
  pos = 0;
  mc_index=0;
  
  while(line[pos]== ' '||line[pos]=='\t')
    {
      pos++;
    }
    
    word_index=pos;
    
  while(line[pos]!=' ' && line[pos] != '\t' && line[pos] != '\0' && line[pos] != '\n')
    {
      word_len++;
      pos++;
    }
  while(line[pos]== ' '||line[pos]=='\t')
    {
      pos++;
    }
  if(line[pos]=='\n'||line[pos]=='\0')
    {
      for(mc_index = 0;mc_index<mcros_count;mc_index++)
        {
          if(strlen(mcros[mc_index].name)==word_len && strncmp(line+word_index,mcros[mc_index].name,word_len)==0)
            {
              return mc_index;
            }
        }
    }
  return -1;
}

/* checks if theres mcro with the same name*/
int mcro_already_exists(const Macro *mcros, int current_index, const char *name)
{
  int index;

  for(index = 0; index < current_index; index++)
    {
      if(strcmp(mcros[index].name, name) == 0)
        {
          return 1;
        }
    }

  return 0;
}
