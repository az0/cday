#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{

    //printf("__tzname = %s\n", __tzname);
    //printf("tzname = %s\n", tzname);    
    
    tzset();

    printf("__tzname = %s\n", __tzname);
    printf("tzname = %s\n", tzname);    

    printf("daylight = %i\n", daylight);
    printf("timezone = %i\n", timezone);    
    printf("timezone2 = %i\n", timezone/60/60);    



    return 0;
    
}
