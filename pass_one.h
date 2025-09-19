#ifndef PASS_ONE_H
#define PASS_ONE_H

#include "pass.h"

/*
 * This is the first pass over the code.
 * Parameters: FILE *fp - pointer to the file to read.
 * 			   char *file_name - the name of the file.
 * 			   binary_code_table *head_code - the head of the code list.
 * 			   sym_table *head_sym - the head of the symbol list.
 * 			   int *ic - pointer to the instruction code counter.
 * 			   int *dc - pointer to the data code counter.
 * Returns: int 0 if finished successfully, 1 otherwise.
 */
int pass_one(FILE *fp, char *file_name,binary_code_table *head_code, sym_table *head_sym,int *ic,int *dc);

#endif
