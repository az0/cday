#ifndef CDAY_EVENT_DATE_H
#define CDAY_EVENT_DATE_H

#include <string.h>
#include "cal/cal.h"

/* On disk, 1 is Monday and 7 is Sunday. A missing weekday is -1.
 * Missing years and reminder end dates are zero. */
struct event_date {
	int year, m1, d1, m2, d2, wday;
};

static inline int decimal_pair(const char *s)
{
	if (s[0] < '0' || s[0] > '9' || s[1] < '0' || s[1] > '9')
		return -1;
	return 10 * (s[0] - '0') + s[1] - '0';
}

/* Parse BMMDDYYYY, SMMDDYYYY, or RMMDDMMDD plus the weekday column. */
static inline int parse_event_date(const char *line, struct event_date *date)
{
	if (strlen(line) <= 10 || !strchr("BSR", line[0]))
		return 0;

	date->m1 = decimal_pair(line + 1);
	date->d1 = decimal_pair(line + 3);
	date->year = date->m2 = date->d2 = 0;
	date->wday = -1;
	if (line[9] >= '1' && line[9] <= '7') {
		if (line[0] != 'B')
			date->wday = line[9] - '0';
	} else if (line[9] != ' ' && line[9] != '0') {
		return 0;
	}

	if (line[0] == 'R') {
		if (memcmp(line + 5, "    ", 4) != 0) {
			date->m2 = decimal_pair(line + 5);
			date->d2 = decimal_pair(line + 7);
			if (!gregorian_check_date(2000, date->m2, date->d2))
				return 0;
		}
	} else {
		/* Older years can be left-padded with spaces. */
		int i = 5;
		while (i < 9 && line[i] == ' ')
			++i;
		for (; i < 9; ++i) {
			if (line[i] < '0' || line[i] > '9')
				return 0;
			date->year = 10 * date->year + line[i] - '0';
		}
	}
	return gregorian_check_date(date->year ? date->year : 2000,
				    date->m1, date->d1);
}

#endif
