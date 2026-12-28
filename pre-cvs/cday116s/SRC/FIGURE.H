
#ifndef __FIGURE_H__
#define __FIGURE_H__

#include "cday.h"
#include "data.h"

#include "scaldate.h"



unsigned int Moon_Phase(YEAR year, int diy);
int checkdate(unsigned yr, unsigned mo, unsigned day);
int french_dow(int mday);


#endif /* #define __FIGURE_H__ */
