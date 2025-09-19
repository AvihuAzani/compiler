#include "code.h"
/*
 * This function fills the data inside the line we are adding to the
 * 		binary_code_table and if its the first or the second operand from
 * 		its changing their instruction line connected to them accordingly
 * Parameters: char *operand - the operands the op_code gets.
 *  		   int ind - the index of the op code in the op_code table.
 *  		   int i - num of operands the op_code works with.
 *  		   binary_line temp[3] - the lines we are adding to the list.
 * Returns: 0 if finished successfully, 1 otherwise.
 */
static int get_data_line(char *operand, int ind ,int i, binary_line temp[MAX_WORDS_FROM_LINE]);
/*
 * this function adds a instruction line in the end of the binary_code_table list.
 * Parameters: binary_code_table *head_code - the head of the binary_code_table.
 * 			   binary_line *line - the binary_code line we add to the end of the binary_code_table.
 * Returns: int - 0 if finished successfully, 1 otherwise.
 */
static int add_to_code_table(binary_code_table *tail, binary_line *line);
/*
 * This function checks if we are working with source or with an address
 * 		and returns the op_code source or address we need.
 * Parameters: int i - num of operands the op_code works with.
 * 				int ind - the index inside the op_code_table we need.
 * Returns: int - the op_code source or address we need from the op_code_table list.
 */
static int which_legal(int i, int ind);
/*
 * This function checks if the integer data is legal.
 * Parameters: char *data - a string that sould represent an integer.
 * Returns: int 0 if finished successfully, 1 otherwise.
 */
static int not_legal_data(char *data);
/*
 * This function adds binary_line to the list binary_code_table.
 * Parameters: int args - how many operands the op code requires.
 * 			   int *ic - pointer the address of the label in the binary_code_table.
 * 			   binary_code_table *head - the head of the list binary_code_table.
 * 			   int ind - the index of the op code in the op_code table.
 * 			   char *operand - the operands the op_code gets.
 * Returns: int - 0 if finished successfully, 1 otherwise.
 */
int add_to_binary_code_table(int args,int *ic,binary_code_table *head,int ind,...){
	va_list p;
	binary_line temp[MAX_WORDS_FROM_LINE];
	int i;
	char *operand;
	va_start(p,ind);
	operand=va_arg(p,char *);
	temp[INSTRUCTION_WORD].code.op_code=ind;
	temp[INSTRUCTION_WORD].code.encoding_type=ABSOLUT;
	temp[INSTRUCTION_WORD].code.address=NONE;
	temp[INSTRUCTION_WORD].code.source=NONE;
	if(args == MIN_WORDS_FROM_LINE){
		if(get_data_line(operand,ind,MIN_WORDS_FROM_LINE,temp))
			return EXIT_FAILURE;
	}
	if(args == MID_WORDS_FROM_LINE){
		if(get_data_line(operand,ind,MAX_WORDS_FROM_LINE,temp))
			return EXIT_FAILURE;
		temp[INSTRUCTION_WORD].code.source=temp[INSTRUCTION_WORD].code.address;
		operand=va_arg(p,char *);
		if(get_data_line(operand,ind,MID_WORDS_FROM_LINE,temp))
			return EXIT_FAILURE;
		/* check if you can minimize two words of code into one word in case it`s two registers
		 * 		or registers with pointers*/
		if(temp[INSTRUCTION_WORD].code.source>NOT_REGISTER){
			temp[FIRST_WORD].data.info<<=SOURCE_TO_ADDRESS;
			if(temp[INSTRUCTION_WORD].code.address > MID_WORDS_FROM_LINE){
				temp[FIRST_WORD].data.info += temp[SECOND_WORD].data.info;
				temp[SECOND_WORD].data.encoding_type = DEFAULT_DATA;
				*ic-=1;
			}
		}
	}
	for(i=0;i<=args;i++){
		if(temp[i].data.encoding_type!=DEFAULT_DATA)
			if(add_to_code_table(head,&temp[i]))
				return EXIT_FAILURE;
	}
	va_end(p);
	return EXIT_SUCCESS;
}
/*
 * This function checks if we are working with source or with an address
 * 		and returns the op_code source or address we need.
 * Parameters: int i - num of operands the op_code works with.
 * 				int ind - the index inside the op_code_table we need.
 * Returns: int - the op_code source or address we need from the op_code_table list.
 */
static int which_legal(int i, int ind){
	if(i==MAX_WORDS_FROM_LINE)
		return get_op_code_legal_source(ind);
	else
		return get_op_code_legal_address(ind);
}
/*
 * This function fills the data inside the line we are adding to the
 * 		binary_code_table and if its the first or the second operand from
 * 		its changing their instruction line connected to them accordingly
 * Parameters: char *operand - the operands the op_code gets.
 *  		   int ind - the index of the op code in the op_code table.
 *  		   int i - num of operands the op_code works with.
 *  		   binary_line temp[3] - the lines we are adding to the list.
 * Returns: 0 if finished successfully, 1 otherwise.
 */
static int get_data_line(char *operand, int ind ,int i, binary_line temp[MAX_WORDS_FROM_LINE]){
	if(operand[0]=='#' && ((which_legal(i,ind)&IMMEDIATE) != OFF)){
		i= (i==MAX_WORDS_FROM_LINE)? MIN_WORDS_FROM_LINE:i;
		operand++;
		temp[INSTRUCTION_WORD].code.address=IMMEDIATE;
		temp[i].data.info=atoi(operand);
		temp[i].data.encoding_type=ABSOLUT;
		return EXIT_SUCCESS;
	}else if(operand[0]=='r' && ((which_legal(i,ind)&DIRECT_REG) != OFF) && is_register(operand)){
		i= (i==MAX_WORDS_FROM_LINE)? MIN_WORDS_FROM_LINE:i;
		operand++;
		temp[INSTRUCTION_WORD].code.address=DIRECT_REG;
		temp[i].data.encoding_type = ABSOLUT;
		temp[i].data.info=atoi(operand);
		return EXIT_SUCCESS;
	}else if(operand[0] == '*'&& ((which_legal(i,ind)&INDIRECT_REG) != OFF)){
		i= (i==MAX_WORDS_FROM_LINE)? MIN_WORDS_FROM_LINE:i;
		operand++;
		if(operand[0]=='r'){
			if(is_register(operand)){
				operand++;
				temp[INSTRUCTION_WORD].code.address=INDIRECT_REG;
				temp[i].data.info=atoi(operand);
				temp[i].data.encoding_type=ABSOLUT;
				return EXIT_SUCCESS;
			}
		}
	}else if((which_legal(i,ind)&DIRECT) && (check_if_label_legal(operand))){
		i= (i==MAX_WORDS_FROM_LINE)? MIN_WORDS_FROM_LINE:i;
		temp[INSTRUCTION_WORD].code.address = DIRECT;
		temp[i].str_num.info = EMPTY;
		return EXIT_SUCCESS;
	}
	printf("ERROR: illegal operand");
	return EXIT_FAILURE;
}
/*
 * this function adds a instruction line in the end of the binary_code_table list.
 * Parameters: binary_code_table *head_code - the head of the binary_code_table.
 * 			   binary_line *line - the binary_code line we add to the end of the binary_code_table.
 * Returns: int - 0 if finished successfully, 1 otherwise.
 */
static int add_to_code_table(binary_code_table *head_code, binary_line *line){
	binary_code_table *temp;
	if(head_code->line->str_num.info==DEFAULT_DATA){
		memcpy(head_code->line,line,sizeof(binary_line));
		return  EXIT_SUCCESS;
	}
	if(!(temp=(binary_code_table*)malloc(sizeof(binary_code_table)))){
		printf("error allocating memory");
		return EXIT_FAILURE;
	}
	if(!(temp->line=(binary_line*)malloc(sizeof(binary_line)))){
		printf("error allocating memory");
		return EXIT_FAILURE;
	}
	temp->edit = EDIT;
	get_tail_code(head_code)->next=temp;
	memcpy(temp->line,line,sizeof(binary_line));
	temp->next = NULL;
	return EXIT_SUCCESS;
}
/*
 * This function adds data line in the of the binary_code_table list.
 * Parameters: char *str - the data that needs to be added.
 * 			   char sign - identifier if the data is integer or a string('d' or 's')
 * 			   binary_code_table *tail - the last tail of the binary_code_table.
 * 			   int *dc - pointer to the data counter.
 * Returns: int 1 if finished successfully, 0 otherwise.
 */
int add_data_to_code_table(char *str, char sign, binary_code_table *tail, int *dc){
	binary_code_table *new_code_line;
	if(sign == SIGN_STRING){
		int i,end_of_string_flag = OFF;
		while(isspace(str[0]))
			str++;
		if(str[0] != '\"'){
			printf("ERROR: %s is not a legal string",str);
			return EXIT_FAILURE;
		}
		for(i = 1;i<strlen(str);i++){
			if(str[i] == '\"'){
				if(end_of_string_flag){
					printf("ERROR: %s is not a legal string",str);
					return EXIT_FAILURE;
				}
				end_of_string_flag = ON;
				continue;
			}
			if((!isspace(str[i]))&&(end_of_string_flag)){
				printf("ERROR: %s is not a legal string",str);
				return EXIT_FAILURE;
			}
			if((isspace(str[i]))&&(end_of_string_flag))
				continue;
			*dc+=1;
			if(!(new_code_line=(binary_code_table*)malloc(sizeof(binary_code_table)))){
				printf("ERROR: couldn't allocate memory");
				return EXIT_FAILURE;
			}
			if(!(new_code_line->line=(binary_line*)malloc(sizeof(binary_line)))){
				printf("ERROR: couldn't allocate memory");
				return EXIT_FAILURE;
			}
			new_code_line->line->str_num.info=str[i];
			tail->next=new_code_line;
			tail=tail->next;
			tail->edit = DONT_EDIT;
		}
		*dc+=1;
		if(!(new_code_line=(binary_code_table*)malloc(sizeof(binary_code_table)))){
			printf("ERROR: couldn't allocate memory");
			return EXIT_FAILURE;
		}
		if(!(new_code_line->line=(binary_line*)malloc(sizeof(binary_line)))){
			printf("ERROR: couldn't allocate memory");
			return EXIT_FAILURE;
		}
		new_code_line->line->str_num.info='\0';
		tail->next=new_code_line;
		tail = tail->next;
		tail->edit = DONT_EDIT;
		new_code_line->next = NULL;
	}
	else if(sign == SIGN_DATA){
		str = strtok(str,",");
		while(str){
			*dc+=1;
			if(!(new_code_line=(binary_code_table*)malloc(sizeof(binary_code_table)))){
				printf("ERROR: couldn't allocate memory");
				return EXIT_FAILURE;
			}
			if(!(new_code_line->line=(binary_line*)malloc(sizeof(binary_line)))){
				printf("ERROR: couldn't allocate memory");
				return EXIT_FAILURE;
			}
			if(not_legal_data(str))
				return EXIT_FAILURE;
			new_code_line->line->str_num.info=atoi(str);
			tail->next=new_code_line;
			tail=tail->next;
			tail->edit = DONT_EDIT;
			str = strtok(NULL,",");
		}
		new_code_line->next = NULL;
	}
	else
		return EXIT_FAILURE;
	return EXIT_SUCCESS;
}
/*
 * this function get the head of the binary_code_table list and returns the tail.
 * parameters: binary_code_table *head - the head of the list.
 * Returns: binary_code_table *temp - pointer to the tail of the list.
 */
binary_code_table *get_tail_code(binary_code_table *head){
	binary_code_table *temp = head;
	while(temp->next){
		temp = temp->next;
	}
	return temp;
}
/*
 * This function checks if the integer data is legal.
 * Parameters: char *data - a string that sould represent an integer.
 * Returns: int 0 if finished successfully, 1 otherwise.
 */
static int not_legal_data(char *data){
	int i,space_flag = OFF;
	while(isspace(data[0]))
		data++;
	if(!((data[0]=='-')||(data[0]=='+')||(isdigit(data[0])))){
		printf("ERROR: %s is not a number",data);
		return EXIT_FAILURE;
	}
	space_flag = OFF;
	for(i=1;i<strlen(data);i++){
		if(isspace(data[i])){
			space_flag = ON;
			continue;
		}
		if((!isspace(data[i]))&&space_flag){
			printf("ERROR: %s is not a number",data);
			return EXIT_FAILURE;
		}
		if(!(isdigit(data[i]))){
			printf("ERROR: %s is not a number",data);
			return EXIT_FAILURE;
		}
	}
	return EXIT_SUCCESS;
}


