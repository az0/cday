#ifndef __CALENDAR_H__
#define __CALENDAR_H__

#include <string.h>

#include "cday.h"
#include "data.h"

#include "figure.h"
#include "dateconv.h"  /* GLC package */
#include "jusano.h"
#include "lunconv.h"
#include "maya.h"
#include "numcnvrt.h"
#include "sdncal.h"
#include "poee.h"


/* L2ROMAN.H */
char *long2roman(long val, char *buf, size_t buflen);


#define SHOWFMT "%-15s"


typedef Date glcdate;


void show_days(void);


#endif
