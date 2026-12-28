//  LUNCONV.H
//  Header file for LUNCONV.C
//  Last mod.: 1996-08-17

#include "dateconv.h"

int leap_year(long year);
int glc_year_length(long year);
void set_month_lengths(long year);
int lunar_month_length(int month);
int goddess_date_valid(Date *dt);
long goddess_date_to_jdn(Date *dt);
long jdn_to_goddess_date(Date *dt);

