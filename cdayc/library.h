#ifndef __LIBRARY_H__
#define __LIBRARY_H__

#include "cday.h"
#ifdef INC_DIRPORT
#include "dirport.h"
#endif	/* INC_DIRPORT */
#include "lls.h"
#include "w_wrap.h"

extern int ListLibraries;
extern int libraries;
extern int ListEvents;
extern int events;
extern int CompareResult;


void library_file_add (char *fname, int force);
void library_file_read (char *fname, int force);
void library_file_queue (char *fname);
void library_file_read_queued (void);
void library_show (TYPE showtype);
int library_sort (void);

#endif	/* __LIBRARY_H__ */

