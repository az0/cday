/*
 *  CDAY Calendar-Almanac
 *  Copyright (c) 2003-2006 by Andrew Ziem.  All rights reserved.
 *  http://cday.sourceforge.net
 *
 *     LIBRARY.C -- library access routines
 *
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 *
 */

/*
 *  Problems and Concerns:
 *    - '!' mishandled (not handled)
 *    - convert character set or decode HTML entities
 *
 *
 */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include "scaldate.h"
#include "event_date.h"
#ifdef INC_DIRPORT
#include "dirport.h"
#endif				/* INC_DIRPORT */
#include "lls.h"
#include "library.h"


int ListLibraries;
int libraries;
int ListEvents;
int events;
static int CompareResult;

int file_exists(char *fname)
{
	struct stat stat_buf;
	int rc;

	rc = stat(fname, &stat_buf);

	if (0 != rc) {
		return 0;
	}

	/* return if file is not a standard file */

	return (S_ISREG(stat_buf.st_mode) || S_ISLNK(stat_buf.st_mode));
}


int resource_exists(char *rname)
{
	struct stat stat_buf;
	int rc;

	rc = stat(rname, &stat_buf);

	return (0 == rc);
}


/*
 * events_compare()
 * Compare two events for sorting.
 */
static int events_compare(const void *C1, const void *C2)
{
	int RetVal;
	RetVal = 0;

	/* events with years */
	if (0 == ((EVENT *) C1)->year && 0 != ((EVENT *) C2)->year) {
		RetVal = ((EVENT *) C2)->year;
	} else if (0 != ((EVENT *) C1)->year) {
		RetVal = ((EVENT *) C2)->year - ((EVENT *) C1)->year;
	}

	if (0 == RetVal)
		RetVal =
		    strcasecmp(((EVENT *) C2)->pszMessage,
			       ((EVENT *) C1)->pszMessage);
	CompareResult = RetVal;
	return RetVal >= 0 ? 0 : 1;
}				/* events_compare() */

int library_sort(void)
{
	EVENT e;
	int ListSort;

	if (!LLSnodePtr2First(ListEvents))
		return 1;
	ListSort = LLScreate(sizeof(EVENT));
	if (ERR_MEMORY == ListSort)
		return 0;

	do {
		int rc;
		LLSnodeDataTo(ListEvents, &e);
		LLSnodePtr2First(ListSort);
		LLSnodeFind(ListSort, events_compare, &e);
		if (0 <= CompareResult)
			rc = LLSnodeInsertFrom(ListSort, &e);
		else
			rc = LLSnodeAddFrom(ListSort, &e);

		if (ERR_MEMORY == rc) {
			/* The original list still owns all the strings. */
			LLSdelete(ListSort);
			return 0;
		}
	} while (LLSnodePtr2Next(ListEvents));
	LLSdelete(ListEvents);
	ListEvents = ListSort;
	return 1;
}				/* library_sort() */


#include <glob.h>
#include <fnmatch.h>
#ifdef FNM_CASEFOLD
#define GLOB_FLAG FNM_CASEFOLD	/* FNM_CASEFOLD = case insensitive match */
#else
#define GLOB_FLAG 0
#endif
static int filename_matches(char *fname, int force)
{
	char *library_extensions[] =
	    { "*.own", "*.all", "*.jan", "*.feb", "*.mar", "*.apr",
		"*.may", "*.jun", "*.jul", "*.aug", "*.sep",
		"*.oct", "*.nov", "*.dec"
	};
	unsigned int i;

	for (i = 0; i <= 13; i++) {
		if (0 == fnmatch(library_extensions[i], fname, GLOB_FLAG)) {
			/* matches one extension */
			if (force || i <= 1)
				return 1;
			/* month? */
			if (2 <= i && (i - 1) == greg.month)
				return 1;
		}
	}

	return 0;

}


/* queue file to scan later */
static void library_file_queue(char *fname)
{
	LIBRARY l;

	l.fname = malloc(strlen(fname) + 1);

	if (NULL == l.fname) {
		fprintf(stderr,
			"error: unable to allocate memory (%i bytes)\n",
			(int) strlen(fname) + 1);
		return;
	}

	strcpy(l.fname, fname);

	if (ERR_MEMORY == LLSnodeAddFrom(ListLibraries, &l)) {
		free(l.fname);
		return;
	}
	libraries++;

}				/* library_file_queue () */




/* read files previously queued */
void library_file_read_queued(void)
{
	LIBRARY l;

	if (!LLSnodePtr2First(ListLibraries))
		return;

	do {
		LLSnodeDataTo(ListLibraries, &l);
		library_file_read(l.fname, 0);
	}
	while (LLSnodePtr2Next(ListLibraries));




}				/* library_file_queue () */


/* search for library files to scan */
void library_file_add(char *fname, int force)
{
	glob_t globbuf;
	size_t i;
	int rc;


#ifdef GLOB_TILDE
	rc = glob(fname, GLOB_TILDE, NULL, &globbuf);
#else
	rc = glob(fname, 0, NULL, &globbuf);
#endif

	if (0 == rc) {
		for (i = 0; i < globbuf.gl_pathc; i++) {
			if (filename_matches(globbuf.gl_pathv[i], force)) {
				library_file_queue(globbuf.gl_pathv[i]);
			}
		}
	}
	globfree(&globbuf);


}				/* library_file_add() */


static int date_between(unsigned int mon, unsigned int day, unsigned int b_mon, 
	unsigned int b_day, int e_mon, int e_day)
{
	long int b, c, e;

	// use scalar value for current, beginning, and ending
	b = ymd_to_scalar(2000, b_mon, b_day);
	c = ymd_to_scalar(2000, mon, day);

	if (-1 == e_mon || -1 == e_day) {
		/* single day */
		return (b == c);
	}

	e = ymd_to_scalar(2000, e_mon, e_day);

	/* date range */
	if (e >= b) {
		return (b <= c && c <= e);
	} else {
		return (e <= c && c <= b);
	}
}

/*
 *              y	wday	m1	d1	m2	d2
 *  BIRTHDAY    year	n/a	month	day	n/a	n/a
 *  EVENT	year	wday	month	day	n/a	n/a
 *  REMINDER	n/a	wday	b_month	b_day	e_month	e_day
 *
 */
static int
library_entry_add(int e_type, int y, int wday, int m1, int d1, int m2,
		  int d2, char *pszMessage, char *pszLanguage,
		  char *pszCharset, char *pszCategory, int force)
{
	EVENT e;

	if (!force) {
		/* If wday specifies a day of week, compare to current day of week. */
		if (T_BIRTHDAY != e_type && -1 != wday
		    && (unsigned) (wday % 7) != greg.wday) {
			return 0;
		}

		/* Compare library month and day to current month/day */
		if ((T_EVENT == e_type || T_BIRTHDAY == e_type)
		    && ((unsigned) m1 != greg.month || (unsigned) d1 != greg.mday)) {
			return 0;
		}

		if (T_REMINDER == e_type
		    && !date_between(greg.month, greg.mday, m1, d1, m2,
				     d2)) {
			return 0;
		}
	}

	e.m2 = m2;
	e.d2 = d2;
	e.type = e_type;
	e.wday = wday;
	e.year = y;
	e.m1 = m1;
	e.d1 = d1;
	e.pszMessage = strdup(pszMessage);
	e.pszLanguage = strdup(pszLanguage);
	e.pszCharset = strdup(pszCharset);
	e.pszCategory = strdup(pszCategory);

	/* Keep the cursor at the tail for the next insertion. */
	LLSnodePtr2Last(ListEvents);
	if (!e.pszMessage || !e.pszLanguage || !e.pszCharset || !e.pszCategory ||
	    ERR_MEMORY == LLSnodeAddFrom(ListEvents, &e)) {
		free(e.pszMessage);
		free(e.pszLanguage);
		free(e.pszCharset);
		free(e.pszCategory);
		return ERR_MEMORY;
	}
	events++;
	return 1;
}

int library_file_read(char *fname, int force)
{
	FILE *in;
	char *line = NULL, *message = NULL;
	char szLanguage[30], szCharset[30], szCategory[30];
	size_t capacity = 0;
	int c = 0, ok = 0, e_type = T_UNDEFINED;
	struct event_date date = {0};

	/* default values */
	strcpy(szLanguage, "en_US");
	strcpy(szCharset, "ISO-8859-1");
	strcpy(szCategory, "general");

	if (mopts.debug) {
		printf("debug: searching database `%s'...\n", fname);
		printf("debug: raw-date(search) %i-%ui-%ui\n", greg.year,
		       greg.month, greg.mday);
	}

	if (!file_exists(fname))
		return 0;
	in = fopen(fname, "r");
	if (!in) {
		perror(fname);
		return 0;
	}

	for (;;) {
		ssize_t len = getline(&line, &capacity, in);
		if (len >= 0) {
			++c;
			line[strcspn(line, "\r\n")] = '\0';
			if (strlen(line) > 9 && strchr("BSR", line[0]) && line[9] == 'C') {
				if (message && line[10]) {
					size_t used = strlen(message), extra = strlen(line + 10);
					char *joined;
					if (used > SIZE_MAX - extra - 2)
						goto memory_error;
					joined = realloc(message, used + extra + 2);
					if (!joined)
						goto memory_error;
					message = joined;
					message[used] = ' ';
					memcpy(message + used + 1, line + 10, extra + 1);
				}
				continue;
			}
		}

		/* Save the pending event before applying new metadata or EOF. */
		if (message) {
			if (library_entry_add(e_type, date.year, date.wday,
					      date.m1, date.d1,
					      date.m2 ? date.m2 : -1,
					      date.d2 ? date.d2 : -1,
					      message, szLanguage, szCharset,
					      szCategory, force) == ERR_MEMORY)
				goto memory_error;
			free(message);
			message = NULL;
		}
		if (len < 0)
			break;

		if (line[0] == 'X') {
			char *value = strchr(line, '=');
			if (!value)
				continue;
			*value++ = '\0';
			if (strcmp(line + 1, "language") == 0)
				snprintf(szLanguage, sizeof(szLanguage), "%s", value);
			else if (strcmp(line + 1, "charset") == 0)
				snprintf(szCharset, sizeof(szCharset), "%s", value);
			else if (strcmp(line + 1, "category") == 0)
				snprintf(szCategory, sizeof(szCategory), "%s", value);
			else
				fprintf(stderr, "cday: %s line %i: bad code %s for X\n",
					fname, c, line + 1);
		} else if (line[0] && strchr("BSR", line[0])) {
			if (!parse_event_date(line, &date)) {
				fprintf(stderr, "cday: %s line %i: invalid event date: %.10s\n",
					fname, c, line);
				continue;
			}
			e_type = line[0] == 'B' ? T_BIRTHDAY :
				 line[0] == 'R' ? T_REMINDER : T_EVENT;
			message = strdup(line + 10);
			if (!message)
				goto memory_error;
		}
	}
	ok = feof(in) && !ferror(in);
	if (!ok)
		perror(fname);
	goto done;

memory_error:
	fprintf(stderr, "cday: insufficient memory reading %s\n", fname);
done:
	free(message);
	free(line);
	fclose(in);
	return ok;
}
