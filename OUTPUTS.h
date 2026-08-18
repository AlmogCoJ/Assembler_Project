#ifndef OUTPUTS_H
#define OUTPUTS_H

#include "First_pass.h"
#include "Secondp_f.h"

int w_ob_file(const char *am_file, const First_pass_result *result);

int w_ent_file(const char *am_file, const Symbol *table);

int w_ext_file(const char *am_file, const External *external, int external_count);

#endif
