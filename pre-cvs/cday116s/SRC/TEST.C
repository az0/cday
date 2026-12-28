#include <stdio.h>
#include <stdlib.h>


/* Borland Borland C v5.0 */
#if defined(__BORLANDC__)
 #if defined(__WIN32__) == 1
 #define COMPILER_NAME     "Borland C v5 (Win32)"
 #else
 #define COMPILER_NAME     "Borland C v5 (DOS)"
 #endif
#elif defined(__TURBOC__) 
#define COMPILER_NAME     "Borland Turbo C v3"
#endif



int main()
{
   printf("Compiler name: " COMPILER_NAME " \n");

   return 0;
}

