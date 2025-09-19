#ifndef PASS_H
#define PASS_H

#include "data.h"
#include "symbol.h"
#include "code.h"
#include "macro.h"

/*
 * This function checks if the line is only white characters/empty/NULL.
 * Parameters: char *line - the line that needs to be checked.
 * Returns: 0 if finished successfully, 1 otherwise.
 */
int is_empty_line(char *line);

#endif
