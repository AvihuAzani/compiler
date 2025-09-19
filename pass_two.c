#include "pass_two.h"

/*
 * This is the second pass over the code.
 * Parameters: FILE *fp - pointer to the file to read.
 * 			   char *file_name - the name of the file.
 * 			   binary_code_table *head_code - the head of the code list.
 * 			   extern_table *head_extern - the head of the extern list.
 * 			   sym_table *head_sym - the head of the symbol list.
 * Returns: int 0 if finished successfully, 1 otherwise.
 */
int pass_two(FILE *fp,char *file_name,binary_code_table *head_code,extern_table *head_extern, sym_table *head_sym){
	char *line,*temp_line, *word;
	int ic = EMPTY,line_counter = EMPTY;
	binary_code_table *temp_code=head_code;
	sym_table *temp_sym=head_sym;
	if(!(line=(char*)malloc(sizeof(char)*MAX_LINE_LENGTH))){
		printf("ERROR: couldn't allocate memory");
		return EXIT_FAILURE;
	}
	/*
	 * going over each line of the input text in the file.
	 */
	while(fgets(line,MAX_LINE_LENGTH,fp)!=NULL){
		sym_table *temp;
		line_counter++;
		temp_line = line;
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
			word = strtok(NULL," \t\r\n");
		}
		/* check if the word we are at is line for data storage or .extern because we
		 * 		handled it in the first pass over the file.*/
		if(!(strcmp(word,".string")&&strcmp(word,".data")&&strcmp(word,".extern")))
			continue;
		/*if the word is .entry*/
		if(!strcmp(word,".entry")){
			word=strtok(NULL," \t\r\n");
			temp = head_sym;
			while(temp && word){
				if(!strcmp(temp->sym_name,word)){
					temp->is_instruction=SIGN_ENTRY;
					temp=head_sym;
					word=strtok(NULL," \t\r\n");
				}
				else
					temp=temp->next;
			}
			if(!temp){
				printf("ERROR: file %s line %d - %s entry symbol not found\n",file_name,line_counter,word);
				free(line);
				return EXIT_FAILURE;
			}
		}
		/* this is an instruction code. if there is in the line
		 * 		label as operand we are dealing with it now.*/
		else{
			int num_of_args;
			int ind = opcode_index(word);
			if(ind!=NO_INDEX_FOUND){
				temp_sym=head_sym;
				num_of_args=get_op_code_num_of_ops(ind);
				while(num_of_args){
					if(num_of_args==ONE_OPERAND)
						word=strtok(NULL," \t\r\n,");
					else
						word=strtok(NULL," \t,");
					if(check_if_label_legal(word)){
						/*we deal with operand labels*/
						while(temp_code && (temp_code->line->str_num.info!=EMPTY || temp_code->edit == DONT_EDIT)){
							temp_code=temp_code->next;
							ic++;
						}
						while(strcmp(temp_sym->sym_name,word)){
							if(!temp_sym->next){
								printf("ERROR: file %s line %d - %s is undeclared operand\n",file_name,line_counter,word);
								free(line);
								return EXIT_FAILURE;
							}
							temp_sym=temp_sym->next;
							/*deal with extern operand*/
						}
						if(temp_code && temp_sym && temp_sym->is_extern == SIGN_EXTERN){
							temp_code->line->data.encoding_type=EXTERN;
							if(add_to_extern_table(head_extern,temp_sym->sym_name,ic+IC_START)){
								printf("in file %s line %d\n",file_name,line_counter);
								free(line);
								return EXIT_FAILURE;
							}
						}
						/*deal with labels that are not extern*/
						else if(temp_code){
							temp_code->line->data.info=temp_sym->address;
							temp_code->line->data.encoding_type=RELOCATABLE;
						}
					}
					num_of_args--;
				}
			}
		}
	}
	free(line);
	return EXIT_SUCCESS;
}
