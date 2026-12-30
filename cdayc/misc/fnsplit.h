#ifndef __FNSPLIT_H__
#define __FNSPLIT_H__

#include "sniptype.h"

/* File component flags from the original SNIPPETS filnames.h. */
#define Extension_ 1
#define Filename_  2
#define Directory_ 4
#define Drive_     8
#define Wildname_  16
#define Wildpath_  32

#ifdef __cplusplus
extern "C" {
#endif

Boolean_T has_wild(const char *pname);

/* Outputs are optional. Allow 3 bytes for drive, strlen(spec) + 2 for
 * either path (including an optional separator), and strlen(spec) + 1
 * for each remaining output. Use distinct input and output buffers. */
int fnSplit(const char *spec,             /* Original file spec       a */
            char *drive,            /* Drive spec               b */
            char *pname,            /* Path w/ drive spec         */
            char *path,             /* Path spec                c */
            char *fname,            /* File name + extension      */
            char *name,             /* File name                d */
            char *ext);             /* File extension           e */

/* Allow room for the components, two separators, and a terminator. */
char *fnMerge(char *spec,                 /* File spec buffer      a */
              char *drive,                /* Drive spec            b */
              char *pname,                /* Path w/ drive spec      */
              char *path,                 /* Path spec             c */
              char *fname,                /* File name + extension   */
              char *name,                 /* File name             d */
              char *ext);                 /* File extension        e */

#ifdef __cplusplus
}
#endif

#endif /* __FNSPLIT_H__ */
