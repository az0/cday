#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>


int main()
{

#if defined(__linux__)
    printf("__linux__\n");
#endif


    return 0;
    
}
