/*
 *  CDAY Calendar-Almanac
 *  Copyright (c) 2003-2006 by Andrew Ziem.  All rights reserved.
 *  http://cday.sourceforge.net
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


#include <cppunit/BriefTestProgressListener.h>
#include <cppunit/CompilerOutputter.h>
#include <cppunit/extensions/TestFactoryRegistry.h>
#include <cppunit/TestResult.h>
#include <cppunit/TestResultCollector.h>
#include <cppunit/TestRunner.h>

#include <climits>
#include <string>

#include "datetime.h"
#include "fnsplit.h"
#include "lls.h"
#include "numcnvrt.h"
#include "unittest.h"
#include "maya.h"
#include "scaldate.h"
#include "shire.h"
#include "stardate.h"


CPPUNIT_TEST_SUITE_REGISTRATION( DaynumTestCase );


void DaynumTestCase::valiDate()
{
	// leap year
	CPPUNIT_ASSERT( False_ == ::valiDate(1900, 2, 29) );	
	CPPUNIT_ASSERT( True_ == ::valiDate(2000, 2, 29) );		
	CPPUNIT_ASSERT( False_ == ::valiDate(2100, 2, 29) );			
	CPPUNIT_ASSERT( True_ == ::valiDate(2400, 2, 29) );			
	
	// last day of month
	CPPUNIT_ASSERT( True_ == ::valiDate(2005, 1, 31) );
	CPPUNIT_ASSERT( False_ == ::valiDate(2005, 1, 32) );
	CPPUNIT_ASSERT( True_ == ::valiDate(2005, 2, 28) );						
	CPPUNIT_ASSERT( False_ == ::valiDate(2005, 2, 29) );						
	CPPUNIT_ASSERT( True_ == ::valiDate(2005, 3, 31) );
	CPPUNIT_ASSERT( False_ == ::valiDate(2005, 3, 32) );												
	CPPUNIT_ASSERT( True_ == ::valiDate(2005, 4, 30) );
	CPPUNIT_ASSERT( False_ == ::valiDate(2005, 4, 31) );							
	CPPUNIT_ASSERT( True_ == ::valiDate(2005, 5, 31) );
	CPPUNIT_ASSERT( False_ == ::valiDate(2005, 3, 32) );							
	CPPUNIT_ASSERT( True_ == ::valiDate(2005, 6, 30) );
	CPPUNIT_ASSERT( False_ == ::valiDate(2005, 6, 31) );							
	CPPUNIT_ASSERT( True_ == ::valiDate(2005, 7, 31) );
	CPPUNIT_ASSERT( False_ == ::valiDate(2005, 7, 32) );							
	CPPUNIT_ASSERT( True_ == ::valiDate(2005, 8, 31) );
	CPPUNIT_ASSERT( False_ == ::valiDate(2005, 8, 32) );							
	CPPUNIT_ASSERT( True_ == ::valiDate(2005, 9, 30) );
	CPPUNIT_ASSERT( False_ == ::valiDate(2005, 9, 31) );							
	CPPUNIT_ASSERT( True_ == ::valiDate(2005, 10, 31) );
	CPPUNIT_ASSERT( False_ == ::valiDate(2005, 10, 32) );							
	CPPUNIT_ASSERT( True_ == ::valiDate(2005, 11, 30) );
	CPPUNIT_ASSERT( False_ == ::valiDate(2005, 11, 31) );							
	CPPUNIT_ASSERT( True_ == ::valiDate(2005, 12, 31) );
	CPPUNIT_ASSERT( False_ == ::valiDate(2005, 12, 32) );							

}

void DaynumTestCase::dow()
{
#if (!ISO_CAL)   
	CPPUNIT_ASSERT_EQUAL((unsigned)0, ::dow(2005, 10, 16));		
	CPPUNIT_ASSERT_EQUAL((unsigned)1, ::dow(2005, 10, 17));			
	CPPUNIT_ASSERT_EQUAL((unsigned)2, ::dow(2005, 10, 18));				
	CPPUNIT_ASSERT_EQUAL((unsigned)3, ::dow(2005, 10, 19));					
	CPPUNIT_ASSERT_EQUAL((unsigned)4, ::dow(2005, 10, 20));						
	CPPUNIT_ASSERT_EQUAL((unsigned)5, ::dow(2005, 10, 21));							
	CPPUNIT_ASSERT_EQUAL((unsigned)6, ::dow(2005, 10, 22));								
#endif
}

void DaynumTestCase::daynum()
{
	CPPUNIT_ASSERT_EQUAL(1, ::daynum(2000, 1, 1));	
	CPPUNIT_ASSERT_EQUAL(2, ::daynum(2000, 1, 2));		
	CPPUNIT_ASSERT_EQUAL(366, ::daynum(2000, 12, 31));		
	CPPUNIT_ASSERT_EQUAL(365, ::daynum(2005, 12, 31));	
}


CPPUNIT_TEST_SUITE_REGISTRATION( JDNLTestCase );

void JDNLTestCase::ymd_to_jdnl()
{
	CPPUNIT_ASSERT_EQUAL((long)2453664, ::ymd_to_jdnl(2005, 10, 20, 0));		
}



CPPUNIT_TEST_SUITE_REGISTRATION( ScaldateTestCase );


void ScaldateTestCase::scalar()
{
	unsigned int year, month, day;
	long scalar;

	scalar = ymd_to_scalar(2005, 10, 21);
	scalar_to_ymd(scalar, &year, &month, &day);
	CPPUNIT_ASSERT_EQUAL((unsigned int)2005, year);		
	CPPUNIT_ASSERT_EQUAL((unsigned int)10, month);			
	CPPUNIT_ASSERT_EQUAL((unsigned int)21, day);				
}

void ScaldateTestCase::isleap()
{
	CPPUNIT_ASSERT_EQUAL(1, ::isleap(1600));	
	CPPUNIT_ASSERT_EQUAL(0, ::isleap(1700));		
	CPPUNIT_ASSERT_EQUAL(0, ::isleap(1800));			
	CPPUNIT_ASSERT_EQUAL(0, ::isleap(1900));				
	CPPUNIT_ASSERT_EQUAL(1, ::isleap(1996));	
	CPPUNIT_ASSERT_EQUAL(0, ::isleap(1999));	
	CPPUNIT_ASSERT_EQUAL(1, ::isleap(2000));	
	CPPUNIT_ASSERT_EQUAL(0, ::isleap(2001));		
	CPPUNIT_ASSERT_EQUAL(1, ::isleap(2004));			
	CPPUNIT_ASSERT_EQUAL(0, ::isleap(2100));				
	CPPUNIT_ASSERT_EQUAL(1, ::isleap(2400));						
}


CPPUNIT_TEST_SUITE_REGISTRATION( CalendarsTestCase );

void CalendarsTestCase::maya()
{
	MAYA_JDN jdn = 2451283;		/* apr-14-1999 */
	int hm, hd;
	SdnToHaab(jdn, &hm, &hd);	
	CPPUNIT_ASSERT_EQUAL(9, SdnToTzolkin13(jdn));
	CPPUNIT_ASSERT_EQUAL(0, SdnToTzolkin20(jdn));		
	CPPUNIT_ASSERT_EQUAL(1, hm);				
	CPPUNIT_ASSERT_EQUAL(8, hd);		
	
	char str[100];	
	std::string s;
	SdnToMayaLongcountStr(MAYA_FIRST_JDN, str);
	s = str;
	CPPUNIT_ASSERT_EQUAL(std::string("13.0.0.0.0"), s);
	SdnToMayaLongcountStr(2456283, str);
	s = str;	
	CPPUNIT_ASSERT_EQUAL(std::string("13.0.0.0.0"), s);	

}

void CalendarsTestCase::shire()
{
	struct shire_tm *my_shire_tm;

	my_shire_tm = shire_date(2005, daynum(2005, 10, 21) - 1);	
	CPPUNIT_ASSERT_EQUAL(7469, my_shire_tm->sh_year);						
	CPPUNIT_ASSERT_EQUAL(10, my_shire_tm->sh_mon);							
	CPPUNIT_ASSERT_EQUAL(29, my_shire_tm->sh_mday);								
	CPPUNIT_ASSERT_EQUAL(1, my_shire_tm->sh_wday);										
	CPPUNIT_ASSERT_EQUAL(0, my_shire_tm->sh_holiday);									
	
	my_shire_tm = shire_date(2003, daynum(2003, 2, 20) - 1);	
	CPPUNIT_ASSERT_EQUAL(7467, my_shire_tm->sh_year);						
	CPPUNIT_ASSERT_EQUAL(2, my_shire_tm->sh_mon);							
	CPPUNIT_ASSERT_EQUAL(29, my_shire_tm->sh_mday);								
	CPPUNIT_ASSERT_EQUAL(4, my_shire_tm->sh_wday);										
	CPPUNIT_ASSERT_EQUAL(0, my_shire_tm->sh_holiday);									
}

void CalendarsTestCase::stardate()
{
	std::string s;
	
	s = std::string(greg_to_sdate(1964,11,18,0,0,0));
	CPPUNIT_ASSERT_EQUAL(std::string("[-36]0000"), s);									
	s = std::string(greg_to_sdate(2167,6,27,0,0,0));
	CPPUNIT_ASSERT_EQUAL(std::string("[1]0000"), s);	
	s = std::string(greg_to_sdate(2292,12,19,0,0,0));
	CPPUNIT_ASSERT_EQUAL(std::string("[19]9521"), s);										

	CPPUNIT_ASSERT(!greg_to_sdate(2023, 2, 29, 0, 0, 0));
	CPPUNIT_ASSERT(!greg_to_sdate(2024, 2, 29, 24, 0, 0));
	CPPUNIT_ASSERT(!greg_to_sdate(10000, 1, 1, 0, 0, 0));
	CPPUNIT_ASSERT(greg_to_sdate(2024, 2, 29, 23, 59, 59));

	struct tm utc = {};
	CPPUNIT_ASSERT_DOUBLES_EQUAL(0.0, sd_fraction_of_day(&utc), 1e-6);
	utc.tm_hour = 12;
	CPPUNIT_ASSERT_DOUBLES_EQUAL(0.5, sd_fraction_of_day(&utc), 1e-6);
	utc.tm_min = 30;
	utc.tm_sec = 15;
	CPPUNIT_ASSERT_DOUBLES_EQUAL(45015.0 / 86400, sd_fraction_of_day(&utc), 1e-6);
}


CPPUNIT_TEST_SUITE_REGISTRATION( FilenameTestCase );

void FilenameTestCase::split()
{
	char drive[3], path[32], name[32], ext[32], merged[64];
	CPPUNIT_ASSERT_EQUAL(0, fnSplit("", drive, NULL, path, NULL, name, ext));
	CPPUNIT_ASSERT(!*drive && !*path && !*name && !*ext);
	CPPUNIT_ASSERT_EQUAL(Drive_ | Filename_,
			     fnSplit("C:file", NULL, path, NULL, NULL, name, NULL));
	CPPUNIT_ASSERT_EQUAL(std::string("C:"), std::string(path));
	CPPUNIT_ASSERT_EQUAL(std::string("file"), std::string(name));

	const char *spec = "C:\\dir\\*.all";
	CPPUNIT_ASSERT_EQUAL(Drive_ | Directory_ | Filename_ | Extension_ | Wildname_,
			     fnSplit(spec, drive, NULL, path, NULL, name, ext));
	fnMerge(merged, drive, NULL, path, NULL, name, ext);
	CPPUNIT_ASSERT_EQUAL(std::string(spec), std::string(merged));
}

CPPUNIT_TEST_SUITE_REGISTRATION( UtilityTestCase );

void UtilityTestCase::formatting()
{
	char buf[32];
	CPPUNIT_ASSERT_EQUAL(size_t(9), commafmt(buf, 10, 2460370));
	CPPUNIT_ASSERT_EQUAL(std::string("2,460,370"), std::string(buf));
	CPPUNIT_ASSERT_EQUAL(size_t(0), commafmt(buf, 9, 2460370));
	CPPUNIT_ASSERT(!buf[0]);
	CPPUNIT_ASSERT_EQUAL(size_t(0), commafmt(NULL, 0, 0));
	CPPUNIT_ASSERT(commafmt(buf, sizeof(buf), LONG_MIN));
	std::string digits;
	for (const char *p = buf; *p; ++p)
		if (*p != ',')
			digits += *p;
	CPPUNIT_ASSERT_EQUAL(std::to_string(LONG_MIN), digits);
	CPPUNIT_ASSERT_EQUAL(std::string("th"), std::string(ordinal_text(INT_MIN)));
	CPPUNIT_ASSERT_EQUAL(std::string("rd"), std::string(ordinal_text(-23)));
}

void UtilityTestCase::lists()
{
	CPPUNIT_ASSERT_EQUAL(0, LLSsystemInit(1));
	int numbers = LLScreate(sizeof(long));
	long value = LONG_MIN;
	CPPUNIT_ASSERT(numbers >= 0);
	CPPUNIT_ASSERT_EQUAL(0, LLSnodeAddFrom(numbers, &value));

	// Grow the list table while a populated list is still in use.
	int records = LLScreate(1023);
	CPPUNIT_ASSERT(records >= 0);
	CPPUNIT_ASSERT_EQUAL(value, LLSnodeLong(numbers));
	char data[1023], copy[1023];
	memset(data, 'x', sizeof(data));
	CPPUNIT_ASSERT_EQUAL(0, LLSnodeAppendFrom(records, data));
	CPPUNIT_ASSERT_EQUAL(0, LLSnodeInsertFrom(records, data));
	CPPUNIT_ASSERT_EQUAL(0, LLSnodePrependFrom(records, data));
	CPPUNIT_ASSERT(LLSnodePtr2First(records));
	int count = 0;
	do {
		CPPUNIT_ASSERT_EQUAL(1023, LLSnodeDataTo(records, copy));
		CPPUNIT_ASSERT(!memcmp(data, copy, sizeof(data)));
		++count;
	} while (LLSnodePtr2Next(records));
	CPPUNIT_ASSERT_EQUAL(3, count);
	LLSdelete(records);
	LLSdelete(numbers);
}

int main ()
{
	CPPUNIT_NS::TestResult controller;
	
	CPPUNIT_NS::TestResultCollector result;
	controller.addListener( &result );        

	CPPUNIT_NS::BriefTestProgressListener progress;
	controller.addListener( &progress );      

	CPPUNIT_NS::TestRunner runner;
	runner.addTest( CPPUNIT_NS::TestFactoryRegistry::getRegistry().makeTest() );
	runner.run( controller );

	CPPUNIT_NS::CompilerOutputter outputter( &result, std::cerr );
	outputter.write(); 

	return result.wasSuccessful() ? 0 : 1;
}
