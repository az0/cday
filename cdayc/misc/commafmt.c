/*
**  COMMAFMT.C
**
**  Public domain by Bob Stout, bug fixes by Mark Kamradt
**
**  Notes:  1. Use static buffer to eliminate error checks on buffer overflow
**             and reduce code size.
**          2. By making the numeric argument a long and prototyping it before
**             use, passed numeric arguments will be implicitly cast to longs
**             thereby avoiding int overflow.
**          3. Use the thousands grouping and thousands separator from the
**             ANSI locale to make this more robust.
*/

#include <string.h>
#include "numcnvrt.h"

size_t commafmt(char   *buf,            /* Buffer for formatted string  */
                int     bufsize,        /* Size of buffer               */
                long    N)              /* Number to convert            */
{
      char digits[3 * sizeof(long) + 2];
      unsigned long magnitude;
      size_t digit_count = 0, digit_index = 0, len, pos;
      int negative = 0L > N;

      if (1 > bufsize)
            return 0;

      magnitude = (unsigned long)N;
      if (negative)
            magnitude = 0UL - magnitude;

      do
      {
            digits[digit_count++] = (char)((magnitude % 10L) + '0');
            magnitude /= 10L;
      } while (0UL != magnitude);

      len = digit_count + (digit_count - 1) / 3 + negative;
      if ((int)len >= bufsize)
      {
            *buf = NUL;
            return 0;
      }

      pos = len;
      buf[pos] = NUL;
      while (digit_index < digit_count)
      {
            int group;

            for (group = 0; group < 3 && digit_index < digit_count; ++group)
                  buf[--pos] = digits[digit_index++];
            if (digit_index < digit_count)
                  buf[--pos] = ',';
      }
      if (negative)
            buf[--pos] = '-';

      return len;
}

#ifdef TEST

#include <stdio.h>
#include <stdlib.h>

#ifdef __WATCOMC__
 #pragma off (unreferenced);
#endif
#ifdef __TURBOC__
 #pragma argsused
#endif

main(int argc, char *argv[])
{
      size_t len;
      char buf[20];
      long N;

      N = strtol(argv[1], NULL, 10);
      len = commafmt(buf, 20, N);
      printf("%s converts to %s and returned %d\n", argv[1], buf, len);
      return EXIT_SUCCESS;
}

#endif /* TEST */


