#ifndef __CALENDAR_H__
#define __CALENDAR_H__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cday.h"
#include "data.h"
  
#include "maya.h"
#include "shire.h"
#include "numcnvrt.h"
#include "sdncal.h"
  
#include "scaldate.h"
unsigned int Moon_Phase (YEAR year, int diy);
int checkdate (unsigned yr, unsigned mo, unsigned day);
int french_dow (int mday);

/* L2ROMAN.H */ 
char *long2roman (long val, char *buf, size_t buflen);

#define SHOWFMT "%-15s"
void show_days (void);

#endif /*  */
