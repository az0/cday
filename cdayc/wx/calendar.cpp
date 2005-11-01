/*
 *  CDAY Calendar-Almanac
 *  Copyright (c) 2003-2005 by Andrew Ziem.  All rights reserved.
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
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 *
 */

#include "wx/wxprec.h"

#ifdef __BORLANDC__
//    #pragma hdrstop
#endif

// for all others, include the necessary headers (this file is usually all you
// need because it includes almost all "standard" wxWindows headers)
#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif


#include "configuration.h"

#include "datetime.h"
#include "scaldate.h"
#include "numcnvrt.h"

#include "cal.h"
#include "maya.h"
#include "sdncal.h"
#include "shire.h"
#include "stardate.h"

#include <iostream>		//debug

wxString calendarData()
{
	wxString result;
	bool b;

	m_config->Storage()->Read(wxT("/calendars/french"), &b, TRUE);
	if (b) {
		int fyear, fmonth, fday;

		SdnToFrench((long) m_config->dt.GetJDN(), &fyear, &fmonth,
			    &fday);

		if (fyear != 0) {
			result.Printf(wxT("French Republican: %s, %s %i, %i"),
				      FrenchWeekDays[french_dow(fday)],
				      FrenchMonthName[fmonth], fday,
				      fyear);
		}

		/*
		   1. Jour de la vertu (Virtue Day)
		   2. Jour du genie (Genius Day)
		   3. Jour du travail (Labour Day)
		   4. Jour de l'opinion (Reason Day)
		   5. Jour des recompenses (Rewards Day)
		   6. Jour de la revolution (Revolution Day)  (the leap day)
		 */
	}
	/* French Republican */
	m_config->Storage()->Read(wxT("/calendars/gue"), &b, TRUE);
	if (b) {
		wxString result2;

		result2.Printf(wxT("Great Underground Empire: %s, %s %i, %i"),
			       gue_days[m_config->GetWeekDay()],
			       gue_months[m_config->GetMonth() - 1],
			       m_config->dt.GetDay(),
			       abs(m_config->dt.GetYear() - 1027));

		if (!result.IsEmpty()) {
			result.Append(wxT("\n"));
		}
		result.Append(result2);
	}
	/* Great Underground Empire */
	m_config->Storage()->Read(wxT("/calendars/gregorian"), &b, TRUE);
	if (b) {
		wxString result2;

		result2.Printf(wxT("Gregorian: %s, %s %i, %s%i%s"),
			       gregorian_days[m_config->GetWeekDay()],
			       gregorian_months[m_config->GetMonth() - 1],
			       m_config->dt.GetDay(),
			       m_config->dt.GetYear() > 0 ? wxT("AD ") : wxEmptyString,
			       abs(m_config->dt.GetYear()),
			       m_config->dt.GetYear() < 0 ? wxT(" BC") : wxEmptyString);
		if (!result.IsEmpty()) {
			result.Append(wxT("\n"));
		}

		result.Append(result2);
	}

	m_config->Storage()->Read(wxT("/calendars/hebrew"), &b, TRUE);
	if (b) {
		wxString result2;

		int jday, jmonth, jyear;
		SdnToJewish((long) m_config->dt.GetJDN(), &jyear, &jmonth,
			    &jday);

		result2.Printf(wxT("Hebrew: %s %i, AM %i"),
			       JewishMonthName[jmonth], jday, jyear);

		if (!result.IsEmpty()) {
			result.Append(wxT("\n"));
		}

		result.Append(result2);
	}


	m_config->Storage()->Read(wxT("/calendars/julian"), &b, TRUE);
	if (b) {
		wxString result2;
		int jday, jmonth, jyear;

		SdnToJulian((long) m_config->dt.GetJDN(), &jyear, &jmonth,
			    &jday);
		result2.Printf(wxT("Julian: %s %i, %i"),
			       gregorian_months[jmonth - 1], jday, jyear);
		if (!result.IsEmpty()) {
			result.Append(wxT("\n"));
		}

		result.Append(result2);
	}

	m_config->Storage()->Read(wxT("/calendars/jdn"), &b, TRUE);
	if (b) {
		wxString result2;
		char szJDN[10];

		commafmt(szJDN, 10, (long) m_config->dt.GetJDN());
		result2.Printf(wxT("Julian Day Number: %s"), szJDN);
		if (!result.IsEmpty()) {
			result.Append(wxT("\n"));
		}

		result.Append(result2);
	}

	m_config->Storage()->Read(wxT("/calendars/mayan"), &b, TRUE);
	if (b) {
		char lc[30];
		int hm, hd;
		wxString result2;

		SdnToHaab((long) m_config->dt.GetJDN(), &hm, &hd);
		SdnToMayaLongcountStr((long) m_config->dt.GetJDN(), lc);
		result2.Printf(wxT("Mayan: %s, %i %s, %i %s"), lc,
			       SdnToTzolkin13((long) m_config->dt.
					      GetJDN()),
			       MayaTzolkinDays[SdnToTzolkin20
					       ((long) m_config->dt.
						GetJDN())], hd,
			       MayaHaabMonths[hm]);
		if (!result.IsEmpty()) {
			result.Append(wxT("\n"));
		}
		result.Append(result2);
	}

	m_config->Storage()->Read(wxT("/calendars/moon"), &b, TRUE);
	if (b) {
		wxString result2;

		result2.Printf(wxT("Moon: %s"),
			       MoonPhaseText[gregorian_moon_phase
					     (m_config->dt.GetYear(),
					      m_config->dt.
					      GetDayOfYear())]);
		if (!result.IsEmpty()) {
			result.Append(wxT("\n"));
		}

		result.Append(result2);
	}

	m_config->Storage()->Read(wxT("/calendars/shire"), &b, TRUE);
	if (b) {
		wxString result2;
		struct shire_tm *my_shire_tm;

		my_shire_tm =
		    shire_date(m_config->dt.GetYear(),
			       m_config->GetMonth(), m_config->dt.GetDay(),
			       m_config->dt.GetDayOfYear() - 1);
		// todo: check on -1

		if (my_shire_tm->sh_holiday > 0) {
			/* no months and days for holidays */
			if (my_shire_tm->sh_wday) {
				result2.Printf(wxT("Shire: %s %s %i"),
					       shire_days_archaic
					       [my_shire_tm->sh_wday],
					       shire_holidays[my_shire_tm->
							      sh_holiday],
					       my_shire_tm->sh_year);

			} else {
				result2.Printf(wxT("Shire: %s %i"),
					       shire_holidays[my_shire_tm->
							      sh_holiday],
					       my_shire_tm->sh_year);
			}
		} else {
			result2.Printf(wxT("Shire: %s %i %s %i"),
				       shire_days_archaic[my_shire_tm->
							  sh_wday],
				       my_shire_tm->sh_mday,
				       shire_months[my_shire_tm->sh_mon],
				       my_shire_tm->sh_year);
		}

		if (!result.IsEmpty()) {
			result.Append(wxT("\n"));
		}
		result.Append(result2);
	}

	m_config->Storage()->Read(wxT("/calendars/stardate"), &b, TRUE);
	if (b
	    && m_config->dt.
	    IsLaterThan(wxDateTime(1, wxDateTime::Jan, 1970))) {
		char sz_unixdate[64];
		intdate dt;

		snprintf(sz_unixdate, 63, "U%u", m_config->dt.GetTicks());
		if (1 == unixin(sz_unixdate, &dt)) {
			wxString result2;
			result2.Printf(wxT("Stardate: %s\n"), sdout(&dt));
			if (!result.IsEmpty()) {
				result.Append(wxT("\n"));
			}
			result.Append(result2);
		}


	}

	return result;
}
