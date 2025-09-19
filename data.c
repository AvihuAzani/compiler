#include "data.h"
#include "code.h"

/*
 * this function get the head of the extern_table list and returns the tail.
 * parameters: extern_table *head - the head of the list.
 * Returns: extern_table *temp - pointer to the tail of the list.
 */
static extern_table *get_tail_ext(extern_table *head);
/*
 * This function adds label to the extern_tabel list.
 * Parameters: extern_table *head - the head of the list.
 * 			   char *name - the name of the label.
 * 			   int ic - the address of the label in the binary_code_table.
 * Returns:int 0 if finished successfully, 1 otherwise.
 */
int add_to_extern_table(extern_table *head,char *name,int ic){
	extern_table *tail_extern=get_tail_ext(head);
	extern_table *temp;
	if(!strcmp(tail_extern->name,"head")){
		strcpy(tail_extern->name,name);
		tail_extern->ic=ic;
	}
	else{
		if(!(temp=(extern_table*)malloc(sizeof(extern_table)))){
			printf("ERROR: couldn't allocate memory");
			return EXIT_FAILURE;
		}
		strcpy(temp->name,name);
		temp->ic=ic;
		tail_extern->next = temp;
		temp->next = NULL;
	}
	return EXIT_SUCCESS;
}
/*
 * this function get the head of the extern_table list and returns the tail.
 * parameters: extern_table *head - the head of the list.
 * Returns: extern_table *temp - pointer to the tail of the list.
 */
static extern_table *get_tail_ext(extern_table *head){
	extern_table *temp = head;
	while(temp->next)
		temp = temp->next;
	return temp;
}
