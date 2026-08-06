
#define MAX_LINE 82;

int first_pass(const char *am_file)
{
  FILE *input;
  char line [MAX_LINE];
  int line_number;
  int IC;
  int DC;
  const Instruction *ins;
  
  line number = 0;
  IC = 100;
  DC =0;
  
  input = fopen(am_file,"r");
  if(input == NULL)
    {
      printf("Failed to open AM file \n");
      return 0;
    }
  
  while(fgets(line,sizeof(line),input)!=NULL)
    {
      line_number++;
    }
    /* here ido finds instruction command */
    ins = find_ins(name)
    if(ins != NULL)
      {
        ins_check(line , ins )
      }
}
