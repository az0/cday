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
  bit showmoon:1;		/* cmp */
  bit showfrench:1;		/* cf */
  bit showgue:1;		/* ce */
  bit showgregorian:1;		/* cg */
  bit showjewish:1;		/* cje */
  bit showjulian:1;		/* cju */
  bit showjdn:1;		/* cjd */
  bit showmaya:1;		/* cma */
  bit showshire:1;		/* cs */
  bit showevents:1;		/* le */
  bit showbirthdays:1;		/* lb */
  bit showreminders:1;		/* lr */
}
OPTS;

#define DISPLAY_TEXT 0
#define DISPLAY_HTML 1
#define DISPLAY_XML 2

typedef struct
{
  int debug;
  int quiet;
  int is_cgi;
  int display_mode;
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
  YEAR year;			/* zero means year unknown or n/a */
  TYPE type;			/* T_... (above) */
  char *text;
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
