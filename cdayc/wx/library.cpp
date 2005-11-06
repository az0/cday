/*
 *  CDAY Calendar-Almanac
 *  Copyright (c) 2003-2005 by Andrew Ziem.  All rights reserved.
 *  http://cday.sourceforge.net
 *
 *     LIBRARY.cpp -- library access routines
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
 *    - handle leap day
 *    - Day of Week (DoW) mishandled
 *    - '!' mishandled (not handled)
 *    - convert character set or decode HTML entities
 *
 *
 */


//#define TEST

#include "wx/wxprec.h"

#ifdef __BORLANDC__
//    #pragma hdrstop
#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif


#include <string.h>
#include <fstream>
#include <wx/filename.h>
#include <wx/regex.h>
#include <wx/datetime.h>
#include <wx/dir.h>
#include <wx/busyinfo.h>

#ifdef TEST_LIBRARY
#include <iostream>
#endif

#include <iostream>		//test

#include "library.h"

#include <wx/listimpl.cpp>
WX_DEFINE_LIST(Events);

#include <wx/listimpl.cpp>
WX_DEFINE_LIST(FilesToScan);

Library::Library()
{
	DeleteContents(TRUE);
	filestoscan.DeleteContents(TRUE);
}

Library::~Library()
{
	Clear();
	filestoscan.Clear();
}


void
 Library::QueueFile(wxString filename)
{
	wxFileName fn(filename);
	if (fn.DirExists()) {
		wxDir dir(filename);
		if (!dir.IsOpened()) {
			// error, todo
			return;
		}

		wxString f;

		bool c = dir.GetFirst(&f, wxEmptyString, wxDIR_FILES);

		while (c) {
			wxFileName fn2(f);
			fn2.PrependDir(filename);
			wxRegEx
			    re(wxT("(all|own|jan|feb|mar|apr|may|jun|jul|aug|sep|oct|nov|dec)"));
			if (!re.IsValid()) {
				//todo, oops
				return;
			}
			if (re.Matches(fn2.GetExt())) {
				wxString *s = new wxString(fn2.GetFullPath());
				filestoscan.Append(s);
			}
			c = dir.GetNext(&f);
		}
		//todo
	} else if (fn.FileExists()) {
		wxString *s = new wxString(filename);
		filestoscan.Append(s);
//      filestoscan.Append(filename);    
	}
}



void Library::AddEvent(int t, int y, int w, int m1, int d1, int m2, int d2,
		       wxString description, wxString language,
		       wxString character_set, wxString category)
{

	Event *event = new Event();

	event->type = t;
	event->year = y;
	event->m1 = m1;
	event->d1 = d1;
	event->m2 = m2;
	event->d2 = d2;
	event->wday = w;
	event->category = category;
	event->language = language;
	event->description = description;

	Append(event);

}

void strip_crlf(char *line)
{
	/* remove trailing CR/LF */

	if (strchr(line, 0x0D)) {
		char *pszline;
		pszline = strchr(line, 0x0D);
		pszline[0] = '\0';
	}

	if (strchr(line, 0x0A)) {
		char *pszline;
		pszline = strchr(line, 0x0A);
		pszline[0] = '\0';
	}
}



void Library::Metadata(std::string line)
{
	wxString wxline(line.c_str(), wxConvUTF8);

	// metadata/configuration?
	wxRegEx re_config(_T("^[xX](\\w+)=([[:alnum:]\\-]+)"));
	assert(re_config.IsValid());
	if (re_config.Matches(wxline)) {
		if (re_config.GetMatch(wxline, 1).IsSameAs(wxT("language"))) {
			language = re_config.GetMatch(wxline, 2);
		} else if (re_config.GetMatch(wxline, 1).IsSameAs(wxT("charset"))) {
			character_set = re_config.GetMatch(wxline, 2);
		} else if (re_config.GetMatch(wxline, 1).IsSameAs(wxT("category"))) {
			category = re_config.GetMatch(wxline, 2);
		} else {
			// fprintf (stderr, "cday: %s line %i: bad code %s for X\n",
			//         fname, c, &line[1]);
		}
	}

}

wxString Library::StringToWxString(std::string s)
{
	wxCSConv conv(character_set);
	return wxString(s.c_str(), conv);



}

void Library::BirthdayOrGeneralEvent(std::string line)
{
	int t;

	if ('B' == line[0]) {
		t = EVENT_BIRTHDAY;
	} else {
		t = EVENT_GENERAL;
	}

	long int m, d, y, w;
	int rc;

	rc = scanf(line.substr(2, 8).c_str(), "%02l%02l%04l", &m, &d, &y);

/*
				if (!re_data.GetMatch(wxline, 2).Mid(0, 2).ToLong(&m))
					break;

				if (!re_data.GetMatch(wxline, 2).Mid(2, 2).ToLong(&d))
					break;

				if (!re_data.GetMatch(wxline, 2).Mid(4).ToLong(&y)) {
					y = 0;	
				}
				*/


	if (EVENT_BIRTHDAY == t || (0 == atoi(line.substr(9, 1).c_str()))) {
		w = -1;
	}

	
	AddEvent(t, y, w, m, d, 0, 0, StringToWxString(line).Mid(10), language, character_set, category);

}


void Library::Reminder(std::string line)
{
	long int m1, d1, m2, d2, w;
	int rc;

	rc = scanf(line.substr(2, 8).c_str(), "%02l%02l%02l%02l", &m1, &d1, &m2, &d2);

	if (2 == rc)
	{
		// m2 is optional
		m2 = 0;
		// d2 is optional
		d2 = 0;
	}
	
	if (0 == atoi(line.substr(9,1).c_str())) {
		w = -1;
	}

	AddEvent(EVENT_REMINDER, 0, w, m1, d1, m2,
		 d2, StringToWxString(line).Mid(10), language, character_set, category);

}

void Library::ReadFile(wxString fname)
{
	std::string line;
	int line_number = 0;


	// default values
	language = _T("en_US");
	character_set = _T("ISO-8859-1");
	category = _T("general");

	// open file

	std::ifstream in;
	in.open(fname.fn_str(), std::ios::in);

	if (!in) {
		return;
	}
	// read file
	while (!in.eof()) {
		char raw_line[10000];

		line_number++;
		in.getline(raw_line, 9999);
		strip_crlf(raw_line);
		line = raw_line;

		// metadata?
		Metadata(line);

		// data?
		wxRegEx re_data(_T("^(B|S|R)([0-9]{4,8})"));
		assert(re_data.IsValid());
		if (re_data.Matches(wxString(line.c_str(), wxConvUTF8))) {
			char raw_line2[10000];

			// Continued lines
			do {

				int pos = in.tellg();
				in.getline(raw_line2, 9999);
				strip_crlf(raw_line2);

				if (strlen(raw_line2) > 10 && 'C' == raw_line2[9]) {
					line += " " + raw_line2[10];
				} else {
					in.seekg(pos);
				}
			}
			while (!in.eof() && strlen(raw_line2) > 10 && 'C' == raw_line2[9]);

			switch (line[0]) {

				// birthdays
			case 'B':
				// general events
			case 'S':
				BirthdayOrGeneralEvent(line);
				break;


				// reminders
			case 'R':
				Reminder(line);
				break;
			}
		}
	}
	in.close();
}

wxDateTime::Month IntToMonth(int m)
{
//todo: probably a better way
	switch (m) {
	case 1:
		return wxDateTime::Jan;
	case 2:
		return wxDateTime::Feb;
	case 3:
		return wxDateTime::Mar;
	case 4:
		return wxDateTime::Apr;
	case 5:
		return wxDateTime::May;
	case 6:
		return wxDateTime::Jun;		
	case 7:
		return wxDateTime::Jul;				
	case 8:
		return wxDateTime::Aug;				
	case 9:
		return wxDateTime::Sep;				
	case 10:
		return wxDateTime::Oct;				
	case 11:
		return wxDateTime::Nov;				
	case 12:
		return wxDateTime::Dec;				
	default:
		wxLogError(wxT("IntToMonth; invalid month"));
		return wxDateTime::Inv_Month;
	}
	
	
}

#include <iostream>
wxString Library::Show(int const category, int m, int d, int wday)
{
	wxString result;
	int c = 0;

	for (Library::Node * node = GetFirst(); node; node = node->GetNext()) {
		Event *e = node->GetData();
		wxString s;

		if (category == e->type) {

			if (EVENT_REMINDER == e->type) {
				if (0 == e->m2 || 0 == e->d2) {
					// a single date
					if (d > 0 && d != e->d1)
						continue;

					if (m > 0 && m != e->m1)
						continue;
				} else {
					// a range
					wxDateTime d1(e->d1, IntToMonth(e->m1), 2000);
					wxDateTime d2(e->d2, IntToMonth(e->m2), 2000);
					wxDateTime t(d, IntToMonth(m), 2000);

					if (!d1.IsValid()) {
						std::
						    cout <<
						    "error: invalid date d1 (d1="
						    << e->d1 << ",m1=" << e->m1 << ")" << std::endl;
					}

					if (!d2.IsValid()) {
						std::
						    cout <<
						    "error: invalid date d2 (d2="
						    << e->d2 << ",m2=" << e->m2 << ")" << std::endl;
					}

					if (!t.IsValid()) {
						std::cout << "error: invalid date t" << std::endl;
					}

					if (!t.IsBetween(d1, d2))
						continue;
				}
				if (wday > 0 && wday != e->wday && e->wday > 0)
					continue;

			} else {

				if (d > 0 && d != e->d1)
					continue;

				if (m > 0 && m != e->m1)
					continue;

				if (wday > 0 && wday != e->wday && e->wday > 0)
					continue;
			}


			if (0 == c) {
				switch (category) {

				case EVENT_GENERAL:
					result.Append(_T("\nOn this day...\n"));
					break;

				case EVENT_BIRTHDAY:
					result.Append(_T("\nHappy birthday to...\n"));
					break;

				case EVENT_REMINDER:
					result.Append(_T("\nDon't forget...\n"));
					break;
				}
			}

			char bufc[1000];
			if ((size_t)-1 == wxConvLocal.WC2MB(bufc, e->description, WXSIZEOF(bufc) - 1)) {
				std::cout << "conv.WC2MB failed" << std::endl;
			}

			if ((int)0 == e->year) {
				s.Printf(wxT("%s\n"), bufc);
			} else {
				s.Printf(wxT("%04d %s\n"), e->year, bufc);
			}
			result.Append(s);
			c++;
		}
	}

	return result;
}


int EventCompare(const Event ** e1, const Event ** e2)
{
	int r = 0;



	if (0 == (**(Event **) e1).year && 0 != (**(Event **) e2).year) {
		r = (**(Event **) e2).year;
	} else if (0 != (**(Event **) e1).year) {
		r = (**(Event **) e2).year - (**(Event **) e1).year;
//      std::cout << "r = " << r << ", y2 = " <<  (**(Event **) e2).year << ", y1 = "<< (**(Event **) e1).year <<std::endl;
	}

/*
  if (0 == r)
    {
    //todo for wide char
      r =
	(**(Event **) e1).description.CmpNoCase ((**(Event **) e1).
						 description.c_str ());
    }
*/
	return 0 > r;
}

/* read files previously queued */
void Library::ReadQueued(wxWindow * parent)
{
	wxWindowDisabler disableAll;

	wxBusyInfo info(wxT("Activating the time machine, please wait..."), parent);

	for (FilesToScan::Node * node = filestoscan.GetFirst(); node; node = node->GetNext()) {
		wxString *filename = node->GetData();
		ReadFile(*filename);
		wxTheApp->Yield();
	}
	Sort(EventCompare);
}

#ifdef TEST_LIBRARY
int main()
{

	std::cout << "Start " << std::endl;

	Library *library = new Library();

	std::cout << "Queue " << std::endl;


	library->QueueFile(wxT("../it.all"));

	std::cout << "ReadQ " << std::endl;

	library->ReadQueued();

	std::cout << "delete " << std::endl;

	library->Sort(EventCompare);

	std::cout << library->Show().c_str() << std::endl;

	delete library;




	return 0;
}

#endif
