
#ifndef __CONFIGURATION_H__
#define __CONFIGURATION_H__

#include <wx/config.h>
#include <wx/datetime.h>

class Configuration {
      public:
	Configuration();
	~Configuration();
	void Init();
	unsigned int GetWeekDay(void);
	unsigned int GetMonth(void);
	wxDateTime::Month GetMonth_(void);
	const wxDateTime & GetDateTime();
	void Set(const wxDateTime & date);
	wxConfig *Storage(void);
	wxDateTime dt;

      private:
	 wxConfig * config;
};

extern Configuration *m_config;

#endif
