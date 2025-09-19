#ifndef PASS_TWO_H
#define PASS_TWO_H
#include "pass.h"

/*
 * This is the second pass over the code.
 * Parameters: FILE *fp - pointer to the file to read.
 * 			   char *file_name - the name of the file.
 * 			   binary_code_table *head_code - the head of the code list.
 * 			   extern_table *head_extern - the head of the extern list.
 * 			   sym_table *head_sym - the head of the symbol list.
 * Returns: int 0 if finished successfully, 1 otherwise.
 */
int pass_two(FILE *fp,char* file_name,binary_code_table *head_code,extern_table *head_extern, sym_table *head_sym);
#endif
