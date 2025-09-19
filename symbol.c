#include "op_code.h"
#include "symbol.h"

/*
 * This function checks if the word is one of the reserved words.
 * Parameters: char *word - the word we check.
 * Returns: 1 if it`s a reserved word, 0 otherwise.
 */
static int is_reserved_word(char *word);
/*
 * This function checks if the word is one of the directive words.
 * Parameters: char *word - the word we check.
 * Returns: 1 if it`s a reserved word, 0 otherwise.
 */
static int is_directive_word(char *word);
/*
 * This function checks if the label is already exists in our sym_table.
 * Parameters: char *label - the label we need to check if exist already.
 *  		   sym_table *head_sym - the head of the sym_table list.
 * Returns: int 0 if exist, 1 otherwise.
 */
static int check_not_exist(char *label, sym_table *head_sym);
static char directive_words[NUM_OF_DIRECTIVE_WORDS][LENGTH_OF_LONGEST_WORD] = {
		{".string"},
		{".data"},
		{".entry"},
		{".extern"}
};
/*
 * This function checks if the label is legal.
 * Parameters: char *str - the label that needs to be checked.
 * Return: 1 if the label is legal 0 otherwise.
 */
int check_if_label_legal(char *str){
	int i = 0;
	if(is_reserved_word(str))
		return FALSE;
	if(!(isalpha(str[i])))
		return FALSE;
	i++;
	for(;i<(strlen(str));i++){
		if(!(isalnum(str[i])))
			return FALSE;
	}
	/*strlen doesn`t count the '\0' char*/
	if(strlen(str)>MAX_LABEL_LENGTH-1)
		return FALSE;
	return TRUE;
}
/*
 * This function checks if the label is already exists in our sym_table.
 * Parameters: char *label - the label we need to check if exist already.
 *  		   sym_table *head_sym - the head of the sym_table list.
 * Returns: int 0 if exist, 1 otherwise.
 */
static int check_not_exist(char *label, sym_table *head_sym){
	sym_table *temp = head_sym;
	if(!head_sym)
		return TRUE;
	while(temp){
		if(!strcmp(label,temp->sym_name))
			return FALSE;
		temp = temp->next;
	}
	return TRUE;
}
/*
 * This function adds label to the sym_table list.
 * Parameters: int *ic - pointer to  the address of the label in the binary_code_table.
 *  		   int *dc - pointer to the data counter.
 *  		   char *label - the label we are adding.
 *  		   sym_table *head_sym - the head of the sym_table list.
 * Returns: int 0 if finished successfully, 1 otherwise.
 */
int add_sym(int *ic, int *dc, char *label, sym_table *head_sym){
	sym_table *temp;
	if(label[strlen(label)-1]==':')
		label[strlen(label)-1]='\0';
	if(!check_not_exist(label, head_sym)){
		printf("ERROR: the symbol already exist");
		return EXIT_FAILURE;
	}
	if(!strcmp(head_sym->sym_name,"head")){
		strcpy(head_sym->sym_name,label);
		head_sym->address=*ic+*dc+IC_START;
		head_sym->is_extern = ' ';
		head_sym->is_instruction = ' ';
		return EXIT_SUCCESS;
	}
	if(!(temp=(sym_table*)malloc(sizeof(sym_table)))){
		printf("ERROR: couldn't allocate memory");
		return EXIT_FAILURE;
	}
	temp->is_extern = SPACE;
	temp->is_instruction = SPACE;
	get_tail_sym(head_sym)->next = temp;
	strcpy(temp->sym_name,label);
	temp->address=*ic+*dc+IC_START;
	temp->next = NULL;
	return EXIT_SUCCESS;
}

/*
 * This function get the head of the sym_table list and returns the tail.
 * Parameters: sym_table *head - the head of the list.
 * Returns: sym_table *temp - pointer to the tail of the list.
 */
sym_table *get_tail_sym(sym_table *head){
	sym_table *temp = head;
	while(temp->next)
		temp = temp->next;
	return temp;
}
/*
 * This function checks if the first word in the line is a legal label.
 * Prameters: char *word - the label we check.
 * Returns: int 1 if the word is a legal label, 0 otherwise.
 */
int is_label(char *word){
	int word_length = strlen(word);
	if(word[word_length-1]==':'){
		word[word_length-1] ='\0';
		if(check_if_label_legal(word))
			return TRUE;
	}
	return FALSE;
}
/*
 * This function checks if the word is one of the reserved words.
 * Parameters: char *word - the word we check.
 * Returns: 1 if it`s a reserved word, 0 otherwise.
 */
static int is_reserved_word(char *word){
	if(opcode_index(word) != NO_INDEX_FOUND)
		return TRUE;
	if(is_directive_word(word))
		return TRUE;
	if(is_register(word))
		return TRUE;
	return FALSE;
}
/*
 * This function checks if the word is one of the directive words.
 * Parameters: char *word - the word we check.
 * Returns: 1 if it`s a reserved word, 0 otherwise.
 */
static int is_directive_word(char *word){
	int i;
	for(i = 0; i<NUM_OF_DIRECTIVE_WORDS;i++){
		if(!strcmp(word,directive_words[i]))
			return TRUE;
	}
	return FALSE;
}
/*
 * This function checks if the word is one of the registers.
 * Parameters: char *word - the word we check.
 * Returns: 1 if it`s a register, 0 otherwise.
 */
int is_register(char *word){
	if(strlen(word)==INDIRECT_REGISTER_NUM_OF_CHARS)
		if(word[0]=='*')
			word++;
	if(strlen(word)==DIRECT_REGISTER_NUM_OF_CHARS)
		if(word[0]=='r'){
			if(word[1]>=REGISTER_MIN_INDEX_CHAR && word[1]<=REGISTER_MAX_INDEX_CHAR)
				return TRUE;
		}
	return FALSE;
}

