/*
**  SNIPTYPE.H - Include file for SNIPPETS data types and commonly used macros
*/

/* Public domain from SNIPPETS, see snippets.org */

#ifndef SNIPTYPE__H
#define SNIPTYPE__H

#include <stdlib.h>                             /* For free()           */
#include <string.h>                             /* For NULL & strlen()  */

typedef enum {Error_ = -1, Success_, False_ = 0, True_} Boolean_T;

#define NUL '\0'
#define LAST_CHAR(s) (((char *)s)[strlen(s) - 1])
#define TOBOOL(x) (!(!(x)))
/* #define FREE(p) (free(p),(p)=NULL) */
#define FREE(mem)           free( mem )

#endif /* SNIPTYPE__H */
