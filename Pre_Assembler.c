#include<stdio.h>
#include<string.h>
#include <stdlib.h>
#define MAX_LINE 81
typedef struct /* storing the full mcros in structs*/
{
char name[MAX_LINE];
char *text;
size_t text_size;
}Macro;

/*-----prototypes---------*/
int find_mcro(const char *line);
void store_mcro(Macro *mac, const char *line, int name_pos);

/*---------------------------------------------_-M A I N _------------------------------------------------*/
int main(int argc,char *argv[])
{
int i;
int m;
FILE *input;

/*checking if there was any input file*/
if (argc<2)
  {
  printf("There was no input files\n");
  return 1;
  }
/* --------------------- start of opening AS files -------------------------------*/
for(i=1;i<argc;i++)
  {
  Macro *mcros;
  Macro *temp; /*for realloc*/
  size_t mcros_count;
  char *filename;
  FILE *output;
  char line[MAX_LINE];
  
  mcros = NULL;
  mcros_count=0;
  
  filename = argv[i];/* pointing to the curr file*/
  input = fopen(argv[i],"r");
  if(input==NULL)
    {
    printf("Failed to to open file %s\n",filename);
    }
    else
      {
      output = fopen("output.am","w");
      while(fgets(line,sizeof(line),input)!=NULL)
      {
        if(strlen(line)>MAX_LINE)
          {
            printf("EROR input file has more then 80 chars");
            return 0;
          }
          m = find_mcro(line);
          if(m>-1)
            {
            temp = realloc(mcros,(mcros_count +1) * sizeof(Macro));
            if(temp==NULL)
            {
              free(mcros);
              fclose(input);
              fclose(output);
              printf("Failed to get memory");
              return 1;
            }
            mcros = temp;
            mcros[mcros_count].text = NULL;
            mcros[mcros_count].text_size = 0;
            store_mcro(&mcros[mcros_count], line, m);
            mcros_count++;
            }
      }
        fclose(input);
        }
    }
    return 0;
}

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
    if(pos[4]==' ' || pos[4]=='\t')
      {
        return (int)(pos - line) + 4;
      }
    return -1;
}
    
/*getting index&struct and copying the name to sctruct--------------------------------*/
void store_mcro(Macro *mac ,const char *line,int name_pos)
{
  int name_index;/* in the struct name*/
  name_index = 0;
  while(line[name_pos] == ' ' || line[name_pos] == '\t')
    {
      name_pos++;
    }
    while(line[name_pos]!='\0'&&line[name_pos]!='\n'&&line[name_pos]!=' '&&line[name_pos]!='\t'&&name_index<MAX_LINE -1)
      {
        mac->name[name_index] = line[name_pos];
        name_index ++;
        name_pos++;
      }
        mac->name[name_index] ='\0';
}
