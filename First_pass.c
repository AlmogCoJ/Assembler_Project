
#define MAX_LINE 82;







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
  unsigned char *code_image;/
  int code_size;
  
  line number = 0;
  IC = 100;
  DC =0;
  error=0;
  code_image= NULL;
  code_size=0;
  
  input = fopen(am_file,"r");
  if(input == NULL)
    {
      printf("Failed to open AM file \n");
      return 0;
    }
  
  while(fgets(line,sizeof(line),input)!=NULL)
    {
      line_number++;
      
      if(empty_line(line)||comment_line)
        {
          continue;
        }
    }
    /* here ido finds instruction command */
    ins = find_ins(name);
    if(ins != NULL)
      {
        ins_valid =ins_check(line , ins );
        if(ins_valid==0)
          {
            printf("Invalid data structure for instruction line %d \n" ,line_number);
          }
      }
}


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
