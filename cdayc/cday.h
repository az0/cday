/*
 *  CDAY Calendar-Almanac
 *  Copyright (C) 2003 by Andrew Ziem. All Rights Resreved.
 *
 *
 */
 
/*
 * From <http://www.openbsd.org/porting.html>
 *  - Avoid include files that include other includes that
 */

#ifndef __CDAY_H__
#define __CDAY_H__


/* -- some #definitions ---------------------------------------------- */

#define MAX_FGETS_READ       1024

#define PROG_NAME            "CDAY Calendar-Almanac"
#define PROG_VER             "1.21 alpha"

#define PROG_DATE            __DATE__

#define FALSE 0	
#define TRUE 1


/* -- variables ------------------------------------------------------ */
typedef unsigned int bit;	/* shorthand for C bit fields */
typedef int TYPE;
typedef int YEAR;
typedef long JDN;
typedef struct			/* command line options */
{
  bit sort:1;
  bit showmoon:1;
  bit showfrench:1;
  bit showgue:1;
  bit showgregorian:1;
  bit showjewish:1;
  bit showjulian:1;
  bit showjdn:1;
  bit showmaya:1;
  bit showshire:1;
  bit showevents:1;
  bit showbirthdays:1;
  bit showreminders:1;
}
OPTS;

enum {
 DISPLAY_TEXT,
 DISPLAY_HTML,
 DISPLAY_XML 
};

typedef struct
{
  int debug;
  int quiet;
  int is_cgi;
  int display_mode;
  int once_daily;
}
MOPTS;

/*
#define GREGORIAN       1
#define JULIAN          2
#define FRENCH          3
#define MOON            8
*/
typedef struct
{
  unsigned int mday,		/* day of month (1-31) */
    month;			/* month of year (1-12) */
  YEAR year;			/* year (anything but 0) */
  unsigned int yday;		/* day of year (1-366) */
  unsigned int wday;		/* day of week (1-7, 1 = Sunday) */
  JDN jdn;			/* full Julian Day Number wo/ time of day */
}
GREG;

#define T_UNDEFINED 0
#define T_EVENT 1
#define T_REMINDER 2
#define T_BIRTHDAY 3
typedef struct
{
  TYPE type;			/* T_... (above) */
  YEAR year;			/* zero means year unknown or n/a */
  int m1, d1, m2, d2, wday;
  char *pszCategory;    
  char *pszCharset;  
  char *pszLanguage;  
  char *pszMessage;
}
EVENT;

typedef struct
{
  char *fname;
}
LIBRARY;

extern GREG greg;
extern OPTS opts;
extern MOPTS mopts;


/* -- prototypes ----------------------------------------------------- */
extern void criterr (char const *errmsg, ...);

int get_terminal_width (void);


#endif /* __CDAY_H__ */
