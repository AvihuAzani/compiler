#include "pass_one.h"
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
int pass_one(FILE *fp, char *file_name,binary_code_table *head_code, sym_table *head_sym,int *ic,int *dc){
	char *line,*temp_line,*operand1, *operand2;
	char *word,*word_label;
	int error_flag = OFF, label_flag, line_counter = EMPTY;
	*ic = EMPTY;
	*dc = EMPTY;
	if(!(line=(char*)malloc(sizeof(char)*MAX_LINE_LENGTH))){
		printf("could not do malloc");
		return EXIT_FAILURE;
	}
	/*
	 * going over each line of the input text in the file.
	 */
	while(fgets(line,MAX_LINE_LENGTH,fp)!=NULL){
		temp_line = line;
		line_counter++;
		label_flag = OFF;
		/*ignore comments*/
		if(temp_line[0]==';')
			continue;
		strtok(temp_line,";");
		if(is_empty_line(temp_line))
			continue;
		while(isspace(temp_line[0]))
			temp_line++;
		word = strtok(temp_line," \t\r\n");
		/*check if the first word we encountered in the line is label*/
		if(is_label(word)){
			label_flag = ON;
			word_label=word;
			word=strtok(NULL," \t\r\n");
			if(is_empty_line(word)){
				printf("ERROR: expecting something after label in file %s at line %d\n",file_name,line_counter);
				error_flag = ON;
				continue;
			}
		}
		/*check if the word we are at is line for data storage*/
		if(!(strcmp(word,".data") && strcmp(word,".string")))
		{
			if(label_flag){
				if(add_sym(ic,dc,word_label,head_sym)){
					printf(" in file %s at line %d\n",file_name,line_counter);
					continue;
				}
				get_tail_sym(head_sym)->is_instruction = strcmp(word,".data")? SIGN_STRING:SIGN_DATA;
			}
			word=strtok(NULL,"\n");
			if(add_data_to_code_table(word,get_tail_sym(head_sym)->is_instruction,get_tail_code(head_code),dc)){
				printf(" in file %s at line %d\n",file_name,line_counter);
				error_flag = ON;
			}
			continue;
		}
		/*check if the word is .entry or .extern*/
		else if(!(strcmp(word,".entry") && strcmp(word,".extern"))){
			if(label_flag)
				printf("WARNING: this symbol will be ignored in file %s at line %d\n",file_name,line_counter);
			/*we deal with entry in second pass*/
			if(!(strcmp(word,".entry")))
				continue;
			word=strtok(NULL," \t\r\n");
			while(word){
				if(add_sym(ic,dc,word,head_sym)){
					printf(" in file %s at line %d\n",file_name,line_counter);
					error_flag = ON;
					continue;
				}
				word=strtok(NULL," \t\r\n");
				get_tail_sym(head_sym)->is_extern=SIGN_EXTERN;
			}
			continue;
		}
		else{
			int num_of_args;
			/*check if the first word in the line is op_code*/
			int ind = opcode_index(word);
			/*
			 * the only option left is that its an instruction line so it should start with
			 * 		op_code.
			 */
			if(ind!=NO_INDEX_FOUND){
				if(label_flag == ON){
					if(add_sym(ic,dc,word_label,head_sym)){
						printf(" in file %s at line %d\n",file_name,line_counter);
						error_flag = ON;
						continue;
					}
					get_tail_sym(head_sym)->is_instruction = SIGN_CODE;
				}
				/*get from op_code_table how many operands the op_code uses*/
				num_of_args=get_op_code_num_of_ops(ind);
				*ic+=(num_of_args+1);
				/*in case the op_code uses 2 operands*/
				if(num_of_args==TWO_OPERANDS){
					word = strtok(NULL,"\n");
					while(isspace(word[0]))
						word++;
					if(!strchr(word,',')){
						printf("ERROR: file %s line %d - there is no comma between the operands\n",file_name,line_counter);
						error_flag = ON;
					}
					word = strtok(word,",");
					operand1 = word;
					if(is_empty_line(word)){
						printf("ERROR: file %s line %d - this opcode required %d operands and there are less\n",file_name,line_counter,num_of_args);
						error_flag = ON;
						continue;
					}
					word = strtok(NULL," \t\r\n");
					operand2 = word;
					if(is_empty_line(word)){
						printf("ERROR: file %s line %d - this opcode required %d operands and there are less\n",file_name,line_counter,num_of_args);
						error_flag = ON;
						continue;
					}
					word = strtok(NULL," \t\r\n");
					if(!is_empty_line(word)){
						printf("ERROR: file %s line %d - this opcode required %d operands and there are more\n",file_name,line_counter,num_of_args);
						error_flag = ON;
						continue;
					}
					/*clear spaces from operands*/
					operand1=strtok(operand1," \t");
					operand2=strtok(operand2," \t");
					if(add_to_binary_code_table(num_of_args,ic,head_code,ind,operand1,operand2)){
						printf(" in file %s line %d - illegal operand\n",file_name,line_counter);
						error_flag = ON;
						continue;
					}
				}
				/*in case the op_code uses 1 operand*/
				else if(num_of_args==ONE_OPERAND){
					word = strtok(NULL," \t\r\n");
					operand1 = word;
					if(is_empty_line(word)){
						printf("ERROR: file %s line %d - this opcode required %d operand and there are none\n",file_name,line_counter,num_of_args);
						error_flag = ON;
						continue;
					}
					word = strtok(NULL," \t\r\n");
					if(!is_empty_line(word)){
						printf("ERROR: file %s line %d - this opcode required %d operand and there are more\n",file_name,line_counter,num_of_args);
						error_flag = ON;
						continue;
					}
					if(add_to_binary_code_table(num_of_args,ic,head_code,ind,operand1)){
						printf(" in file %s line %d\n",file_name,line_counter);
						error_flag = ON;
						continue;
					}
				}
				/*in case the op_code don`t use operands*/
				else if(num_of_args==NO_OPERAND){
					word = strtok(NULL," \t\r\n");
					if(!is_empty_line(word)){
						printf("ERROR: file %s line %d - this opcode doesn`t requires operands\n",file_name,line_counter);
						error_flag = ON;
						continue;
					}
					if(add_to_binary_code_table(num_of_args,ic,head_code,ind)){
						printf(" in file %s line %d\n",file_name,line_counter);
						error_flag = ON;
						continue;
					}
				}
			}
			/*we covered all the legal options so it`s not a legal line*/
			else
			{
				printf("cannot start line with that expression in file %s at line %d\n",file_name,line_counter);
				error_flag = ON;
			}
		}
	}
	free(line);
	if(error_flag)
		return EXIT_FAILURE;
	return EXIT_SUCCESS;
}
/*
 * This function checks if the line is only white characters/empty/NULL.
 * Parameters: char *line - the line that needs to be checked.
 * Returns: 0 if finished successfully, 1 otherwise.
 */
int is_empty_line(char *line){
	int i,str_length;
	if(!line)
		return TRUE;
	str_length= strlen(line);
	for(i=0;isspace(line[0]) && i < str_length;i++,line++);
	if(i == str_length)
		return TRUE;
	return FALSE;
}

