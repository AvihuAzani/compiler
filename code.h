#ifndef CODE_H
#define CODE_H
#include <stdarg.h>
#include "op_code.h"
#include "symbol.h"
#include "macro.h"
/*
 * This struct is a line of instruction code.
 */
typedef struct code{
	unsigned int encoding_type : ARE;
	unsigned int address : METHOD;
	unsigned int source : METHOD;
	unsigned int op_code : OPCODE;
}code_line;
/*
 * This struct is a line of char/integer code operand.
 */
typedef struct data_line{
	unsigned int encoding_type : ARE;
	unsigned int info : CONTENT;
}data_line;
/*
 * This struct is a line of data(.string/.data) code.
 */
typedef struct str_num{
	unsigned int info : BINARY_LINE_SIZE;
}str_num_line;
/*
 * This union represent data/operand/instruction line.
 */
typedef union binary_line{
	code_line code;
	data_line data;
	str_num_line str_num;
}binary_line;
/*
 * This struct is a code line of any kind.
 */
typedef struct binary_code_table binary_code_table;
struct binary_code_table{
	char edit;
	binary_line *line;
	binary_code_table *next;
};

/*
 * This function adds binary_line to the list binary_code_table.
 * Parameters: int args - how many operands the op code requires.
 * 			   int *ic - pointer the address of the label in the binary_code_table.
 * 			   binary_code_table *head - the head of the list binary_code_table.
 * 			   int ind - the index of the op code in the op_code table.
 * 			   char *operand - the operands the op_code gets.
 * Returns: int - 0 if finished successfully, 1 otherwise.
 */
int add_to_binary_code_table(int args,int *ic,binary_code_table *tail,int ind,...);
/*
 * This function adds data line in the of the binary_code_table list.
 * Parameters: char *str - the data that needs to be added.
 * 			   char sign - identifier if the data is integer or a string('d' or 's')
 * 			   binary_code_table *tail - the last tail of the binary_code_table.
 * 			   int *dc - pointer to the data counter.
 * Returns: int 1 if finished successfully, 0 otherwise.
 */
int add_data_to_code_table(char *str, char sign, binary_code_table *tail, int *dc);
/*
 * this function get the head of the binary_code_table list and returns the tail.
 * parameters: binary_code_table *head - the head of the list.
 * Returns: binary_code_table *temp - pointer to the tail of the list.
 */
binary_code_table *get_tail_code(binary_code_table *head);
#endif
