#include "op_code.h"
#include <stdlib.h>

/*
 * The table of the opcodes which contains how many operands every op code gets
 * 			and what are the legal addresses and legal sources of each operand.
 */
static op_code op_table[NUM_OF_OPCODES] = {
	{"mov",2, IMMEDIATE | DIRECT | INDIRECT_REG | DIRECT_REG, DIRECT | INDIRECT_REG | DIRECT_REG},
	{"cmp",2, IMMEDIATE | DIRECT | INDIRECT_REG | DIRECT_REG, IMMEDIATE | DIRECT | INDIRECT_REG | DIRECT_REG},
	{"add",2, IMMEDIATE | DIRECT | INDIRECT_REG | DIRECT_REG, DIRECT | INDIRECT_REG | DIRECT_REG},
	{"sub",2, IMMEDIATE | DIRECT | INDIRECT_REG | DIRECT_REG, DIRECT | INDIRECT_REG | DIRECT_REG},
	{"lea",2, DIRECT, DIRECT | INDIRECT_REG | DIRECT_REG},
	{"clr",1, NONE, DIRECT | INDIRECT_REG | DIRECT_REG},
	{"not",1, NONE, DIRECT | INDIRECT_REG | DIRECT_REG},
	{"inc",1, NONE, DIRECT | INDIRECT_REG | DIRECT_REG},
	{"dec",1, NONE, DIRECT | INDIRECT_REG | DIRECT_REG},
	{"jmp",1, NONE, DIRECT | INDIRECT_REG},
	{"bne",1, NONE, DIRECT | INDIRECT_REG},
	{"red",1, NONE, DIRECT | INDIRECT_REG | DIRECT_REG},
	{"prn",1, NONE, IMMEDIATE | DIRECT | INDIRECT_REG | DIRECT_REG},
	{"jsr",1, NONE, DIRECT | INDIRECT_REG},
	{"rts",0, NONE, NONE},
	{"stop",0, NONE, NONE}
};
/*
 * This function returns the name of the op code by the index give it.
 * Parameters: ind - the index of the opcode.
 * Returns: char* the name of the op_code in the specific index.
 */
char *get_op_code_name(int ind){
	return op_table[ind].name;
}
/*
 * This function returns the number of the operands of the op code by the index give it.
 * Parameters: ind - the index of the opcode.
 * Returns: int the number of the operands of the op code that in the specific index should have.
 */
int get_op_code_num_of_ops(int ind){
	return op_table[ind].num_of_ops;
}
/*
 * This function returns the types of legal source operands of the op code by the index give it.
 * Parameters: ind - the index of the opcode.
 * Returns: int the types of legal source operands of op code in the specific index should have.
 */
int get_op_code_legal_source(int ind){
	return op_table[ind].legal_source;
}
/*
 * This function returns the types of legal address operands of the op code by the index give it.
 * Parameters: ind - the index of the opcode.
 * Returns: int the types of legal address operands of op code in the specific index should have.
 */
int get_op_code_legal_address(int ind){
	return op_table[ind].legal_address;
}
/*
 * This function check if a string is an op code name and if it is it
 * 			returns the index of the op code in the table.
 * Parameters: char *word - the string to check.
 * Returns: if it is an op code name it returns the index of the op code
 * 			in the table, -1 otherwise.
 */
int opcode_index(char *word){
	int i;
	char *name;
	for(i=0;i<NUM_OF_OPCODES;i++){
		name=get_op_code_name(i);
		if(!strcmp(word,name))
			return i;
	}
	return NO_INDEX_FOUND;
}
