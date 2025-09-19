#ifndef DATA_H
#define DATA_H
#include <string.h>
#include <stdlib.h>
#include "macro.h"
/*
 * This struct is the table of the extern operands.
 */
typedef struct extern_table extern_table;
struct extern_table{
	char name[MAX_LABEL_LENGTH];
	int ic;
	extern_table *next;
};

/*
 * This function adds label to the extern_tabel list.
 * Parameters: extern_table *head - the head of the list.
 * 			   char *name - the name of the label.
 * 			   int ic - the address of the label in the binary_code_table.
 * Returns:int 0 if finished successfully, 1 otherwise.
 */
int add_to_extern_table(extern_table *head,char *name,int ic);
#endif
