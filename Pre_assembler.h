#ifndef PRE_ASSEMBLER_H
#define PRE_ASSEMBLER_H

typedef struct Macro Macro;

char *pre_assembler(const char *input_filename , Macro **mcros_out, int *mcros_count_out);
int mcro_already_exists(const Macro *mcros, int count , const char *name);
void free_mcros(Macro *mcros ,int count);

#endif
