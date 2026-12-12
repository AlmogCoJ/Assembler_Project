#ifndef SECONDP_F_H
#define SECONDP_F_H 

#include "symbol_table.h"

typedef struct
{
    char name[ MAX_LABEL_LENGTH +1];
    int address;
} External;

int add_external(External **external, int *external_count , const char *name , int curr_address);

#endif
