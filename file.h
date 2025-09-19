#ifndef FILE_H
#define FILE_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * This function checks if the input file ending is legal. it adds
 * 		to the file a legal ending and if the file can be opened its a legal file
 * 		and returns the name of the file with the legal ending.
 * Parameters: char *file_name - the name of the file without the legal ending.
 * 			   char *ending - the legal ending to the file.
 * Returns: char* the name of the file with the legal ending.
 */
char *check_file_ending(char file_name[], char *ending);
/*
 * This function adds to a file name its ending and returns it.
 * Parameters: char *file_name - the name of the file without the ending.
 * 			   char *ending - ending to the file.
 * Returns: char* file_full_name the name of the file with the ending.
 */
char *new_name(char *file_name, char *ending);

#endif
