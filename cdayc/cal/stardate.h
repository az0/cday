#ifndef __STARDATE_H_
#define __STARDATE_H_


#ifdef __cplusplus
extern "C" {
#endif

char const *greg_to_sdate(int year, unsigned int month, unsigned int day,
		    unsigned int hour, unsigned int minute, unsigned int second);
		    
#ifdef __cplusplus
}
#endif


#endif /* __STARDATE_H_ */

