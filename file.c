#include "file.h"
/*
 * This function checks if the input file ending is legal. it adds
 * 		to the file a legal ending and if the file can be opened its a legal file
 * 		and returns the name of the file with the legal ending.
 * Parameters: char *file_name - the name of the file without the legal ending.
 * 			   char *ending - the legal ending to the file.
 * Returns: char* the name of the file with the legal ending.
 */
char *check_file_ending(char *file_name, char *ending){
	char *file_full_name;
	FILE *fp;
	if(!(file_full_name = (char*)malloc(sizeof(char*)*(strlen(file_name)+strlen(ending))))){
		printf("ERROR: couldn't allocate memory");
		return NULL;
	}
	strcpy(file_full_name,file_name);
	strcat(file_full_name,ending);
	if(!(fp = fopen(file_full_name,"r"))){
		printf("cannot open file %s \n", file_full_name);
		free(file_full_name);
		return NULL;
	}
	fclose(fp);
	return file_full_name;
}
/*
 * This function adds to a file name its ending and returns it.
 * Parameters: char *file_name - the name of the file without the ending.
 * 			   char *ending - ending to the file.
 * Returns: char* file_full_name the name of the file with the ending.
 */
char *new_name(char *file_name, char *ending){
	char *file_full_name;
	if(!(file_full_name = (char*)malloc(sizeof(char*)*(strlen(file_name)+strlen(ending))))){
			printf("ERROR: couldn't allocate memory");
			return NULL;
		}
	strcpy(file_full_name,file_name);
	strcat(file_full_name,ending);
	return file_full_name;
}



