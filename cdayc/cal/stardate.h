#ifndef __STARDATE_H_
#define __STARDATE_H_


#ifdef __cplusplus
extern "C" {
#endif

typedef unsigned int uint16;

typedef unsigned long uint32;

typedef struct {
  uint32 high; /* multiples of 2^32 */
  uint32 low; /* range 0-(2^32-1) */
} uint64;

typedef struct {
  uint64 sec; /* seconds since 0001=01=01; unlimited range */
  uint32 frac; /* range 0-(2^32-1) */
} intdate;

uint16 unixin(char const *, intdate *);

char const *sdout(intdate const *);

#ifdef __cplusplus
}
#endif


#endif /* __STARDATE_H_ */

