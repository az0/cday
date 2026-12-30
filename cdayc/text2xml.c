/*
 *  CDAY Calendar-Almanac
 *  Copyright (c) 2003-2006 by Andrew Ziem.  All rights reserved.
 *  http://cday.sourceforge.net  
 *
 *     TEXT2XML.C -- converts old text data files into XML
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

#include <stdint.h>
#include <errno.h>
#include <iconv.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lls.h"
#include "library.h"
#include "sniptype.h"

#define T2X_ERR "text2xml: "

GREG greg;

OPTS opts;

MOPTS mopts;


void show_usage()
{
	printf
	    ("text2xml Copyright (C) 2003 by Andrew Ziem.  All rights reserved.\n");
	printf("Converts a simple event data file to XML.\n");
	printf("\n");
	printf("text2xml [in file] [out file]\n");
}				/* show_usage() */


static int write_escaped(FILE *out, const char *text)
{
	for (; *text; ++text) {
		switch (*text) {
		case '&': fputs("&amp;", out); break;
		case '<': fputs("&lt;", out); break;
		case '>': fputs("&gt;", out); break;
		case '"': fputs("&quot;", out); break;
		default:
			if ((unsigned char)*text < 32 && !strchr("\t\r\n", *text)) {
				fprintf(stderr, T2X_ERR "invalid XML control character\n");
				return 0;
			}
			fputc(*text, out);
		}
	}
	return !ferror(out);
}

static char *convert_text(char *input, const char *charset)
{
	size_t left = strlen(input);
	size_t space;
	char *message, *output;
	iconv_t cd;

	if (left > (SIZE_MAX - 1) / 4) {
		fprintf(stderr, T2X_ERR "message too long\n");
		return NULL;
	}
	cd = iconv_open("UTF-8", charset);
	if (cd == (iconv_t)-1) {
		fprintf(stderr, T2X_ERR "cannot convert from %s: %s\n",
			charset, strerror(errno));
		return NULL;
	}
	space = 4 * left;
	message = output = malloc(space + 1);
	if (!message) {
		perror("malloc");
	} else if (iconv(cd, &input, &left, &output, &space) == (size_t)-1) {
		perror("iconv");
		free(message);
		message = NULL;
	} else {
		*output = '\0';
	}
	iconv_close(cd);
	return message;
}

static int library_write_xml(char *out_file)
{
	FILE *f_out;
	EVENT e;
	int status = EXIT_SUCCESS;

	if (!LLSnodePtr2First(ListEvents)) {
		fprintf(stderr, T2X_ERR "no events\n");
		return EXIT_FAILURE;
	}

	f_out = fopen(out_file, "w");
	if (!f_out) {
		perror(out_file);
		return EXIT_FAILURE;
	}

	fputs("<?xml version=\"1.0\"?>\n", f_out);
	fputs(" <cdaylib>\n", f_out);

	do {
		char *pszMessage, *language;
		LLSnodeDataTo(ListEvents, &e);
		pszMessage = convert_text(e.pszMessage, e.pszCharset);
		language = convert_text(e.pszLanguage, e.pszCharset);
		if (!pszMessage || !language) {
			free(pszMessage);
			free(language);
			status = EXIT_FAILURE;
			break;
		}

		/* write */

		switch (e.type) {
		case T_EVENT:
			fprintf(f_out, "  <event type=\"general\">\n");
			fprintf(f_out, "    <date type=\"single\"");
			if (0 != e.year)
				fprintf(f_out, " year=\"%i\"", e.year);
			fprintf(f_out, " month=\"%i\" day=\"%i\"", e.m1,
				e.d1);
			if (-1 != e.wday)
				fprintf(f_out, " wday=\"%i\"", e.wday);
			fprintf(f_out, "/>\n");

			break;

		case T_BIRTHDAY:
			fprintf(f_out, "  <event type=\"birthday\">\n");
			fprintf(f_out, "    <date type=\"single\"");
			if (0 != e.year)
				fprintf(f_out, " year=\"%i\"", e.year);
			fprintf(f_out, " month=\"%i\" day=\"%i\" />\n",
				e.m1, e.d1);
			break;

		case T_REMINDER:
			fprintf(f_out, "  <event type=\"reminder\">\n");
			if (e.m2 > -1 && e.d2 > -1) {
				fprintf(f_out,
					"    <date type=\"beginning\" month=\"%i\" day=\"%i\" />\n",
					e.m1, e.d1);
				fprintf(f_out,
					"    <date type=\"end\" month=\"%i\" day=\"%i\" />\n",
					e.m2, e.d2);
			} else {
				fprintf(f_out,
					"    <date type=\"single\" month=\"%i\" day=\"%i\"",
					e.m1, e.d1);
				if (-1 != e.wday)
					fprintf(f_out, " wday=\"%i\"",
						e.wday);
				fprintf(f_out, "/>\n");

			}

			break;

		default:
			fprintf(stderr, T2X_ERR "bad type %i\n", e.type);
			free(pszMessage);
			free(language);
			status = EXIT_FAILURE;
			break;
		}
		if (status != EXIT_SUCCESS)
			break;

		fputs("   <message language=\"", f_out);
		if (!write_escaped(f_out, language) ||
		    fputs("\">", f_out) == EOF || !write_escaped(f_out, pszMessage))
			status = EXIT_FAILURE;
		free(pszMessage);
		free(language);
		fputs("</message>\n   </event>\n", f_out);
	} while (status == EXIT_SUCCESS && LLSnodePtr2Next(ListEvents));

	fputs(" </cdaylib>\n", f_out);
	int failed = ferror(f_out);
	if (fclose(f_out) != 0 || failed) {
		fprintf(stderr, T2X_ERR "failed to write %s\n", out_file);
		return EXIT_FAILURE;
	}
	return status;
}

int main(int argc, char *argv[])
{
	int status = EXIT_FAILURE;

	if (ERR_MEMORY == LLSsystemInit(3)) {
		fprintf(stderr, T2X_ERR "insufficient memory for linked lists\n");
		return EXIT_FAILURE;
	}
	ListEvents = LLScreate(sizeof(EVENT));
	if (ERR_MEMORY == ListEvents) {
		fprintf(stderr, T2X_ERR "insufficient memory for events\n");
		return EXIT_FAILURE;
	}

	if (3 != argc) {
		show_usage();
		exit(EXIT_FAILURE);
	}

	if (!file_exists(argv[1])) {
		fprintf(stderr, T2X_ERR "input file does not exist: %s\n",
			argv[1]);
		return 1;
	}

	if (library_file_read(argv[1], 1))
		status = library_write_xml(argv[2]);

	if (events && LLSnodePtr2First(ListEvents)) {
		EVENT event;

		do {
			LLSnodeDataTo(ListEvents, &event);
			FREE(event.pszCategory);
			FREE(event.pszCharset);
			FREE(event.pszLanguage);
			FREE(event.pszMessage);
		}
		while (LLSnodePtr2Next(ListEvents));
		events = 0;
	}

	LLSdelete(ListEvents);
	return status;

}				/* main() */
