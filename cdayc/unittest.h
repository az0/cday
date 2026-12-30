
#ifndef __UNITTEST_H__
#define __UNITTEST_H__


#include <cppunit/extensions/HelperMacros.h>



class DaynumTestCase : public CPPUNIT_NS::TestFixture 
{
	CPPUNIT_TEST_SUITE( DaynumTestCase );
	CPPUNIT_TEST( valiDate );
	CPPUNIT_TEST( dow );			
	CPPUNIT_TEST( daynum );	
	CPPUNIT_TEST_SUITE_END();
	
protected:
	void valiDate();
	void dow();		
	void daynum();	
};

class JDNLTestCase : public CPPUNIT_NS::TestFixture 
{
	CPPUNIT_TEST_SUITE( JDNLTestCase );
	CPPUNIT_TEST( ymd_to_jdnl );
	CPPUNIT_TEST_SUITE_END();
	
protected:
	void  ymd_to_jdnl();	
};

class ScaldateTestCase : public CPPUNIT_NS::TestFixture 
{
	CPPUNIT_TEST_SUITE( ScaldateTestCase );
	CPPUNIT_TEST( isleap );
	CPPUNIT_TEST( scalar );	
	CPPUNIT_TEST_SUITE_END();
	
protected:
	void isleap();	
	void scalar();		
};


class CalendarsTestCase : public CPPUNIT_NS::TestFixture 
{
	CPPUNIT_TEST_SUITE( CalendarsTestCase );
	CPPUNIT_TEST( maya );		
	CPPUNIT_TEST( shire );
	CPPUNIT_TEST( stardate );	
	CPPUNIT_TEST_SUITE_END();
	
protected:
	void maya();			
	void shire();		
	void stardate();		
};

class FilenameTestCase : public CPPUNIT_NS::TestFixture
{
	CPPUNIT_TEST_SUITE( FilenameTestCase );
	CPPUNIT_TEST( split );
	CPPUNIT_TEST_SUITE_END();

protected:
	void split();
};

class UtilityTestCase : public CPPUNIT_NS::TestFixture
{
	CPPUNIT_TEST_SUITE( UtilityTestCase );
	CPPUNIT_TEST( formatting );
	CPPUNIT_TEST( lists );
	CPPUNIT_TEST_SUITE_END();

protected:
	void formatting();
	void lists();
};

#endif

