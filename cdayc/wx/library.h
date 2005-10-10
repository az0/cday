
#ifndef __LIBRARY_H__
#define __LIBRARY_H__


class Event {
      public:
	int type;
	int year;
	int m1;
	int m2;
	int d1;
	int d2;
	int wday;		// -1 if undefined, 1=Monday...7=Sunday
	wxString category;
	wxString language;
	wchar_t *description;

	~Event() {
		if (description)
			free(description);
}};

WX_DECLARE_LIST(Event, Events);

WX_DECLARE_LIST(wxString, FilesToScan);

class Library:public Events {
      public:
	Library();
	~Library();
	void QueueFile(wxString filename);
	void ReadQueued(wxWindow * parent);
//    void Sort(void);
	void AddEvent(int t, int y, int w, int m1, int d1, int m2, int d2,
		      wxString description, wxString language,
		      wxString character_set, wxString category);
	wxString Show(int const category, int m = 0, int d = 0, int wday =
		      0);
	FilesToScan filestoscan;

      private:
	 bool bStoreAll;
	void ReadFile(wxString fname);
};

enum {
	EVENT_GENERAL = 1,
	EVENT_BIRTHDAY,
	EVENT_REMINDER
};

#endif
