/*
 *  CDAY Calendar-Almanac
 *  Copyright (c) 2003-2006 by Andrew Ziem.  All rights reserved.
 *  http://cday.sourceforge.net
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
 * Y3B3Bou should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 *
 */


#include "cdaywx.h"
#include "configuration.h"
#include "datetime.h"
#include "general.h"

#include <wx/confbase.h>
#include <wx/fileconf.h>
#include <wx/log.h>
#include <wx/stdpaths.h>


Configuration::Configuration()
{
// todo: configuration wizard for libraries on first execution
	dt = wxDateTime::Now();
}



void Configuration::Init()
{
	// this init should be done later than constructor in start-up

	wxStandardPaths &standardpaths = wxStandardPaths::Get();
#if defined(__UNIX__) && !defined(__WXMSW__)		
	standardpaths.SetInstallPrefix(wxT("/usr"));		
#endif
	wxString appname = ::wxGetApp().GetAppName();
	::wxGetApp().SetAppName(wxT("cday"));				
		
#ifdef __WXMSW__
	config = new wxConfig();
#else	
	if (!wxDirExists(standardpaths.GetUserDataDir()))
	{
		const wxString dir = standardpaths.GetUserDataDir();
// todo: in Unicode, dir.fn_str() fails
		if (!wxMkdir(dir, 0700))
		{
			wxLogError(wxT("Could not create directory: ") + standardpaths.GetUserDataDir());
		}
	}


	config = new wxFileConfig(wxT("cday"), wxEmptyString, 
		standardpaths.GetUserDataDir() + wxFileName::GetPathSeparator() + wxT("cdaywx.ini"));
#endif		
	
	// when running first-time
	if (!config->Exists(wxT("/initialized")))
	{

		Storage()->Write(wxT("/libraries/load/0"), standardpaths.GetDataDir());		
		Storage()->Write(wxT("/libraries/load/1"), standardpaths.GetUserDataDir());
		Storage()->Write(wxT("/initialized"), 1);			
	}
	

	
	::wxGetApp().SetAppName(appname);			
	
	

}

wxConfig *Configuration::Storage(void)
{
	return config;
}

Configuration::~Configuration()
{
	delete config;
}

const wxDateTime & Configuration::GetDateTime(void)
{
	return dt;
}

int wxWeekDayToInt(wxDateTime::WeekDay wd)
{
	switch (wd) {

	case wxDateTime::Mon:
		return 1;
	case wxDateTime::Tue:
		return 2;
	case wxDateTime::Wed:
		return 3;
	case wxDateTime::Thu:
		return 4;
	case wxDateTime::Fri:
		return 5;
	case wxDateTime::Sat:
		return 6;
	case wxDateTime::Sun:
		return 0;
	default:
		wxLogError(wxT("invalid value for WeekDay"));	
	}

	return 0;
}


unsigned int Configuration::GetWeekDay()
{
	// todo alignment?
//      return (unsigned int) dt.GetWeekDay() + 1;
	return wxWeekDayToInt(dt.GetWeekDay());
}


unsigned int Configuration::GetMonth()
{
	return (unsigned int) dt.GetMonth() + 1;
}

wxDateTime::Month Configuration::GetMonth_(void)
{
	return dt.GetMonth();
}

void Configuration::Set(const wxDateTime & date)
{
	dt = date;
}


Configuration *m_config = new Configuration();

