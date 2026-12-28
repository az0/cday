#ifndef __FNSPLIT_H__
#define __FNSPLIT_H__

int fnSplit(char *spec,             /* Original file spec       a */
            char *drive,            /* Drive spec               b */
            char *pname,            /* Path w/ drive spec         */
            char *path,             /* Path spec                c */
            char *fname,            /* File name + extension      */
            char *name,             /* File name                d */
            char *ext);             /* File extension           e */

char *fnMerge(char *spec,                 /* File spec buffer      a */
              char *drive,                /* Drive spec            b */
              char *pname,                /* Path w/ drive spec      */
              char *path,                 /* Path spec             c */
              char *fname,                /* File name + extension   */
              char *name,                 /* File name             d */
              char *ext);                 /* File extension        e */


#endif /* __FNSPLIT_H__ */
