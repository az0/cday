/*
 * Copyright (C) 2003 by Andrew Ziem.  All rights reserved.
 * http://cday.sourceforge.net
 * 
 */

#ifndef __MAYA_H__
#define __MAYA_H__
 
/* -- structures ----------------------------------------------------- */ 
  
typedef unsigned long MAYA_JDN;

typedef struct 
{
  int baktun;			/* 1 to 13, 144000 days */
   int katun;			/* 0 to 19, 7200 days */
   int tun;			/* 0 to 19, 360 days */
   int unial;			/* 0 to 17, 20 days */
   int kin;			/* 0 to 19, each one day */
 }
 MAYALONGCOUNT;

/* -- definitions ---------------------------------------------------- */ 
  
/* #define MAYA_FIRST_JDN    584285 */
#define MAYA_FIRST_JDN    584283  
#define MAYA_FULL_ERA     13 * 144000
  
/* -- prototypes ----------------------------------------------------- */ 

#ifdef __cplusplus
extern "C" {
#endif

extern char *MayaTzolkinDays[];
extern char *MayaHaabMonths[];
extern char *SdnToMayaLongcountStr (MAYA_JDN jdn, char *retstr);
extern int SdnToTzolkin13 (MAYA_JDN jdn);
extern int SdnToTzolkin20 (MAYA_JDN jdn);
extern void SdnToHaab (MAYA_JDN jdn, int *pMonth, int *pDay);

#ifdef __cplusplus
}
#endif


#ifdef __cplusplus
}
#endif


#endif	/* __MAYA_H__ */
