/*
 * CDAY's header for
 *  program standardizing names and version numbers
 *
 */

/* standardize name */

#if defined(__OS2__)
#define PROG_NAME            PROG_BASENAME "/2"     /* OS/2 */
#elif defined(__AMIGA__)
#define PROG_NAME            "Ami" PROG_BASENAME    /* Amiga */
#elif defined(__WIN32__)
#define PROG_NAME            PROG_BASENAME " 95"    /* Windows'95 (or '98) */
#elif defined(__WINNT__) 
#define PROG_NAME            PROG_BASENAME "/NT"    /* Windows/NT */
#elif defined(__DOS__) && defined(__32__)
#define PROG_NAME            PROG_BASENAME "/32"    /* 32-bit DOS */
#else
#define PROG_NAME            PROG_BASENAME         
#endif

/* standardize version number */

#if defined(__ALPHA__)
#define PROG_VER             PROG_BASEVER "à"     /* "0.5.1à" or "2.63à" */
#elif defined(__BETA__)
#define PROG_VER             PROG_BASEVER "á"     /* "0.5.1á" or "2.63á" */
#else
#define PROG_VER             PROG_BASEVER         /* "0.5.1"  or "2.63" */
#endif


/* end of file "NAME.H" */
