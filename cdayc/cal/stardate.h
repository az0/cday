#ifndef __STARDATE_H_
#define __STARDATE_H_


#include <time.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef unsigned int uint16;

typedef unsigned long uint32;
#define UINT32_HIGH 0xffffffffUL

typedef struct {
  uint32 high; /* multiples of 2^32 */
  uint32 low; /* range 0-(2^32-1) */
} uint64;

/* Internal date format: an extended Unix-style date format.
 * This consists of the number of seconds since 0001=01=01 stored in a
 * 64 bit type, plus an additional 32 bit fraction of a second.
 * Each of the date formats used for I/O has a pair of functions,
 * used for converting from/to the internal format.
 */

typedef struct {
  uint64 sec; /* seconds since 0001=01=01; unlimited range */
  uint32 frac; /* range 0-(2^32-1) */
} intdate;

		    
float sd_fraction_of_day(const struct tm *gmt_now);

/* Returns NULL for invalid dates or times outside the four-digit year format. */
char const *greg_to_sdate(int year, unsigned int month, unsigned int day,
		    unsigned int hour, unsigned int minute, unsigned int second);

uint16 unixin(char const *date, intdate *dt);
char const *sdout(intdate const *);
		    
#ifdef __cplusplus
}
#endif


#endif /* __STARDATE_H_ */

