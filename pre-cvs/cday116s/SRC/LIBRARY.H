#ifndef __LIBRARY_H__
#define __LIBRARY_H__

#include "cday.h"
#include "data.h"
#include "dirport.h"
#include "lls.h"


void add_library(char *fname);
void search_datafile(char *fname);
void show_data(TYPE showtype);
int sort_data(void);

#endif /* __LIBRARY_H__ */
