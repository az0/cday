#ifndef __LIBRARY_H__
#define __LIBRARY_H__

#include "cday.h"
#include "data.h"
#ifdef INC_DIRPOR
#include "dirport.h"
#endif	/* INC_DIRPORT */
#include "lls.h"
#include "w_wrap.h"

extern int ListEvents;
extern int events;
extern int CompareResult;


void library_file_add (char *fname);
void library_file_read (char *fname);
void library_show (TYPE showtype);
int library_sort (void);

#endif	/* __LIBRARY_H__ */

