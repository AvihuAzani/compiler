#ifndef OP_CODE_H
#define OP_CODE_H
#include "macro.h"
#include <string.h>

/*
 *This is enum of the legal sources and addresses.
 */
typedef enum legal_address_methodes{
	NONE, IMMEDIATE, DIRECT, INDIRECT_REG = 4,DIRECT_REG = 8
}legal_address_methodes;
/*
 * This is enum of the A R E ending of the code in instruction or operand line.
 */
typedef enum A_R_E{
	 EXTERN=1, RELOCATABLE, ABSOLUT = 4
}A_R_E;
/*
 * This is the struct of the op codes list.
 */
typedef struct op_code{
	char name[MAX_OPCODE_NAME];
	int num_of_ops;
	int legal_source;
	int legal_address;
}op_code;
/*
 * This function check if a string is an op code name and if it is it
 * 			returns the index of the op code in the table.
 * Parameters: char *word - the string to check.
 * Returns: if it is an op code name it returns the index of the op code
 * 			in the table, -1 otherwise.
 */
int opcode_index(char *word);
/*
 * This function returns the name of the op code by the index give it.
 * Parameters: ind - the index of the opcode.
 * Returns: char* the name of the op_code in the specific index.
 */
char *get_op_code_name(int ind);
/*
 * This function returns the number of the operands of the op code by the index give it.
 * Parameters: ind - the index of the opcode.
 * Returns: int the number of the operands of the op code that in the specific index should have.
 */
int get_op_code_num_of_ops(int ind);
/*
 * This function returns the types of legal source operands of the op code by the index give it.
 * Parameters: ind - the index of the opcode.
 * Returns: int the types of legal source operands of op code in the specific index should have.
 */
int get_op_code_legal_source(int ind);
/*
 * This function returns the types of legal address operands of the op code by the index give it.
 * Parameters: ind - the index of the opcode.
 * Returns: int the types of legal address operands of op code in the specific index should have.
 */
int get_op_code_legal_address(int ind);
#endif
