#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>


int main()
{
    DIR *my_dir;
    struct dirent *my_dirent;
    
    my_dir = opendir("..");
    
    if (NULL == my_dir)
    {
	printf("Error\n");
    }
    
    while (my_dirent = readdir(my_dir))
    {
	printf("file: %s\n", my_dirent->d_name);
    }
    
    if (0 != closedir(my_dir))
    {
	printf("Error closing directory\n");
    }
    
    return 0;
    
}
