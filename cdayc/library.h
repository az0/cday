#ifndef __LIBRARY_H__
#define __LIBRARY_H__

#include "cday.h"
#include "data.h"
#ifdef INC_DIRPOR
#include "dirport.h"
#endif	/*  */
#include "lls.h"
#include "w_wrap.h"
void add_library (char *fname);
void search_datafile (char *fname);
void show_data (TYPE showtype);
int sort_data (void);

#endif	/* __LIBRARY_H__ */
