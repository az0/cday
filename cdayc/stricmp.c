/**********************************************

 Copyright (C) 2003 by Andrew Ziem.  All rights reserved.
 
 */
 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TEST_STRICMP

#ifndef stricmp
int stricmp(char *s1, char *s2)
{
    char *my_s1, *my_s2;
    int i;
    int rc;
    
    my_s1 = malloc(strlen(s1)+1);
    my_s2 = malloc(strlen(s2)+1);    
    
    for (i = 0; i < strlen(s1); i++)
    {
	my_s1[i] =  toupper(s1[i]);
    }

    for (i = 0; i < strlen(s2); i++)
    {
	my_s2[i] =  toupper(s2[i]);
    }
    
    rc = strcmp(my_s1,my_s2)
    printf("debug: stricmp(`%s`, `%s`) = %i\n", my_s1, my_s2,  rc);
    free(my_s1);
    free(my_s2);
    
    return rc;

}
#endif

#ifdef TEST_STRICMP

int main()
{
    int i;
    
    i = stricmp("lowercase","LOWERCASE");
    printf("i = %i\n", i);
    
    i = stricmp("lowercase","lowercase");
    printf("i = %i\n", i);
    
    i = stricmp("lowercase","not");
    printf("i = %i\n", i);
    
    
    
}


#endif

