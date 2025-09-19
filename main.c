#include "main.h"

/*
 *This function free the allocated memory.
 *Parameters: extern_table *head_extern - the head of the extern table.
 *			  sym_table *head_sym - the head of the symbol table.
 *			  binary_code_table *head_code - the head of the code table.
 *			  char *file_full_name - the current file`s name.
 */
static void free_memory(extern_table *head_extern,sym_table *head_sym,binary_code_table *head_code, char *file_full_name);
/*
 * This function is an assembler that get files as an input
 * 		checks them for errors and if the file is legal it
 * 		creates 3 new files.
 * 		file 1: writes the binary code in octal.
 * 		file 2: writes the entry labels and their address in the code.
 * 		file 3: writes the extern operands and the addresses in the code.
 * Parameters: int argc - number of files including the assembler itself as the first one.
 * 			   char *argv[] - the names of the files without their ending.
 * Returns: 0 if finished successfully, 1 otherwise.
 */


int main(int argc, char *argv[]){
	int ic, dc,i;
	FILE *fp;
	char *file_full_name , *object_file,*entry_file, *extern_file;
	extern_table *head_extern,*temp_extern;
	sym_table *head_sym, *temp_sym;
	binary_code_table *head_code ,*temp_code;
	head_sym = NULL;
	head_extern = NULL;
	head_code = NULL;
	file_full_name = NULL;
	/*if there are no files except of the assembler itself*/
	if(argc==NO_FILES){
		printf("ERROR: couldn`t find file to read\n");
		return EXIT_FAILURE;
	}
	/*going over each file*/
	for(i=1;i<argc;i++){
		/*check if the file is legal*/
		if(!(file_full_name=check_file_ending(argv[i], READING_FILE_ENDING))){
			printf("ERROR: could not open file %s\n", argv[i]);
			continue;
		}
		if(!(head_sym = (sym_table*)malloc(sizeof(sym_table)))){
			printf("ERROR: couldn't allocate memory\n");
			free_memory(head_extern,head_sym,head_code,file_full_name);
			return EXIT_FAILURE;
		}
		/*default value for the first link in the list*/
		strcpy(head_sym->sym_name,"head");
		/*default value*/
		head_sym->next = NULL;
		if(!(head_extern=(extern_table*)malloc(sizeof(extern_table)))){
			printf("ERROR: couldn't allocate memory\n");
			free_memory(head_extern,head_sym,head_code,file_full_name);
			return EXIT_FAILURE;
		}
		/*default value for the first link in the list*/
		strcpy(head_extern->name,"head");
		/*default value*/
		head_extern->next = NULL;
		if(!(head_code=(binary_code_table*)malloc(sizeof(binary_code_table)))){
			printf("ERROR: couldn't allocate memory\n");
			free_memory(head_extern,head_sym,head_code,file_full_name);
			return EXIT_FAILURE;
		}
		/*default value*/
		head_code->edit = EDIT;
		head_code->next = NULL;
		if(!(head_code->line=(binary_line*)malloc(sizeof(binary_line)))){
			printf("ERROR: couldn't allocate memory\n");
			free_memory(head_extern,head_sym,head_code,file_full_name);
			return EXIT_FAILURE;
		}
		/*default value for the first link in the list*/
		head_code->line->str_num.info=DEFAULT_DATA;

		fp = fopen(file_full_name,"r");
		/*first pass over the file*/
		if(pass_one(fp,file_full_name,head_code,head_sym,&ic,&dc)){
			fclose(fp);
			free_memory(head_extern,head_sym,head_code,file_full_name);
			continue;
		}
		rewind(fp);
		/*second pass over the file*/
		if(pass_two(fp,file_full_name,head_code,head_extern,head_sym)){
			fclose(fp);
			free_memory(head_extern,head_sym,head_code,file_full_name);
			continue;
		}
		fclose(fp);
		temp_code=head_code;
		temp_extern=head_extern;
		temp_sym=head_sym;
		/*create the object file*/
		if(temp_code){
			if(!(object_file = new_name(argv[i],OBJECT_FILE_ENDING))){
				printf("ERROR: couldn't allocate memory\n");
				return EXIT_FAILURE;
			}
			fp=fopen(object_file,"w");
			fprintf(fp,"  %d\t%d\n",ic,dc);
			ic=IC_START;
			while(temp_code){
				fprintf(fp,"%04d\t%05o\n",ic++,temp_code->line->str_num.info);
				temp_code=temp_code->next;
			}
		}
		free(object_file);
		fclose(fp);
		/*create extern file*/
		if(head_extern){
			if(!(extern_file = new_name(argv[i],EXTERN_FILE_ENDING))){
				printf("ERROR: couldn't allocate memory\n");
				return EXIT_FAILURE;
			}
			fp=fopen(extern_file,"w");
			while(temp_extern){
				fprintf(fp,"%s  %04d\n",temp_extern->name,temp_extern->ic);
				temp_extern=temp_extern->next;
			}
		}
		free(extern_file);
		fclose(fp);
		/*create entry file*/
		if(temp_sym){
			if(!(entry_file = new_name(argv[i],ENTRY_FILE_ENDING))){
				printf("ERROR: couldn't allocate memory\n");
				return EXIT_FAILURE;
			}
			fp=fopen(entry_file,"w");
			while(temp_sym){
				if(temp_sym->is_instruction=='e')
					fprintf(fp,"%s  %d\n",temp_sym->sym_name,temp_sym->address);
				temp_sym=temp_sym->next;
			}
		}
		free(entry_file);
		fclose(fp);
		printf("finish file %s successfully\n",file_full_name);
		free_memory(head_extern,head_sym,head_code,file_full_name);
	}
	printf("finished reading all the files\n");
	return EXIT_SUCCESS;
}
/*
 *This function free the allocated memory.
 *Parameters: extern_table *head_extern - the head of the extern table.
 *			  sym_table *head_sym - the head of the symbol table.
 *			  binary_code_table *head_code - the head of the code table.
 *			  char *file_full_name - the current file`s name.
 */
static void free_memory(extern_table *head_extern,sym_table *head_sym,binary_code_table *head_code, char *file_full_name){
	extern_table *temp_extern=head_extern;
	sym_table *temp_sym=head_sym;
	binary_code_table *temp_code=head_code;
	if(file_full_name){
		free(file_full_name);
		file_full_name = NULL;
	}
	while(temp_code){
		temp_code=temp_code->next;
		if(head_code->line){
			free(head_code->line);
			head_code->line = NULL;
		}
		free(head_code);
		head_code = NULL;
		head_code=temp_code;
	}
	while(temp_sym){
		temp_sym=temp_sym->next;
		free(head_sym);
		head_sym = NULL;
		head_sym=temp_sym;
	}
	while(temp_extern){
		temp_extern=temp_extern->next;
		free(head_extern);
		head_extern = NULL;
		head_extern=temp_extern;
	}
}


