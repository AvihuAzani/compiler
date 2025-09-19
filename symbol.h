#ifndef SYMBOL_H
#define SYMBOL_H
#include "macro.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/*
 * the table of the symbols in the code.
 */
typedef struct sym_table sym_table;
struct sym_table{
	char sym_name[MAX_LABEL_LENGTH];
	int address;
	char is_instruction;
	char is_extern;
	sym_table *next;
};
/*
 * This function checks if the label is legal.
 * Parameters: char *str - the label that needs to be checked.
 * Return: 1 if the label is legal 0 otherwise.
 */
int check_if_label_legal(char *str);
/*
 * This function get the head of the sym_table list and returns the tail.
 * Parameters: sym_table *head - the head of the list.
 * Returns: sym_table *temp - pointer to the tail of the list.
 */
sym_table *get_tail_sym(sym_table *head);
/*
 * This function adds label to the sym_table list.
 * Parameters: int *ic - pointer to  the address of the label in the binary_code_table.
 *  		   int *dc - pointer to the data counter.
 *  		   char *label - the label we are adding.
 *  		   sym_table *head_sym - the head of the sym_table list.
 * Returns: int 0 if finished successfully, 1 otherwise.
 */
int add_sym(int *ic,int *dc, char *label, sym_table *head_sym);
/*
 * This function checks if the first word in the line is a legal label.
 * Prameters: char *word - the label we check.
 * Returns: int 1 if the word is a legal label, 0 otherwise.
 */
int is_label(char *word);
/*
 * This function checks if the word is one of the registers.
 * Parameters: char *word - the word we check.
 * Returns: 1 if it`s a register, 0 otherwise.
 */
int is_register(char *word);
#endif
