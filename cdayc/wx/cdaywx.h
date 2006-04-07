
#ifndef __CDAYWX_H__
#define __CDAYWX_H__

// ============================================================================
// declarations
// ============================================================================

// ----------------------------------------------------------------------------
// headers
// ----------------------------------------------------------------------------

#include "wx/wxprec.h"

#ifdef __BORLANDC__
//    #pragma hdrstop
#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

#include <wx/calctrl.h>
#include <wx/checkbox.h>
#include <wx/clipbrd.h>
#include <wx/datetime.h>
#include <wx/dirdlg.h>
#include <wx/filename.h>
#include <wx/notebook.h>
#include <wx/textctrl.h>

#include "calendar.h"
#include "configuration.h"
#include "general.h"
#include "library.h"


// ----------------------------------------------------------------------------
// private classes
// ----------------------------------------------------------------------------




class MyPanel: public wxPanel {
      public:
	MyPanel(wxFrame * frame, int x, int y, int w, int h);
	~MyPanel() {
		//todo: why doesn't this happen otherwise?
		library.Clear();
	};
	wxTextCtrl * GetTextCtrl() {
		return m_textctrl;
	}
	void Refresh();
	void OnChar(wxKeyEvent & event);

	Library library;

      private:
	wxTextCtrl * m_textctrl;

DECLARE_EVENT_TABLE()
};

    
class ConfigurationDialog: public wxDialog
{
      public:
	ConfigurationDialog(wxWindow * parent);
	~ConfigurationDialog();
	void OnLibraryAddDirectory(wxCommandEvent & WXUNUSED(event));
	void OnLibraryAddFile(wxCommandEvent & WXUNUSED(event));
	void OnLibraryDelete(wxCommandEvent & WXUNUSED(event));
	void OnCalendarCalendars(wxCommandEvent & WXUNUSED(event));
	void Go(bool * b_lib_refresh);

      private:	
	bool b_lib_modified;
	wxListBox *m_libraries_listbox;
	wxCheckBox *m_calendar_cb_calendars;
	wxCheckBox *m_calendar_cb_french;
	wxCheckBox *m_calendar_cb_gregorian;
	wxCheckBox *m_calendar_cb_gue;
	wxCheckBox *m_calendar_cb_hebrew;
	wxCheckBox *m_calendar_cb_julian;
	wxCheckBox *m_calendar_cb_jdn;
	wxCheckBox *m_calendar_cb_mayan;
	wxCheckBox *m_calendar_cb_moon;
	wxCheckBox *m_calendar_cb_shire;
	wxCheckBox *m_calendar_cb_stardate;

	DECLARE_EVENT_TABLE()
};

class MyFrame: public wxFrame {
      public:
      
	MyFrame(const wxString & title, const wxPoint & pos,
		const wxSize & size, long style = wxDEFAULT_FRAME_STYLE);
	~MyFrame();

	void OnQuit(wxCommandEvent & event);
	void OnEditCopy(wxCommandEvent & event);
	void OnOptionsEdit(wxCommandEvent & event);
	void OnOptionsJump(wxCommandEvent & event);
	void OnOptionsToday(wxCommandEvent & event);
	void OnOptionsYesterday(wxCommandEvent & event);
	void OnOptionsTomorrow(wxCommandEvent & event);
	void OnHelpAbout(wxCommandEvent & event);
	void OnHelpWebsite(wxCommandEvent & event);	


      private:

	MyPanel * m_panel;
	ConfigurationDialog *m_configuration_dialog;

	DECLARE_EVENT_TABLE()
};


class MyApp: public wxApp {
     public:
	virtual bool OnInit();
	virtual int OnExit();

     private:

	MyFrame * m_frame;
};

DECLARE_APP(MyApp)


// ----------------------------------------------------------------------------
// constants
// ----------------------------------------------------------------------------

// IDs for the controls and the menu commands
enum {
	// menu items
	File_Quit = 1,
	Edit_Copy,
	Options_Edit,
	Options_Jump,
	Options_Tomorrow,
	Options_Today,
	Options_Yesterday,
	Help_Website,			
	Help_About = wxID_ABOUT,
	// configuration dialog
	ID_CONFIG_LIBRARY_ADD_DIRECTORY,
	ID_CONFIG_LIBRARY_ADD_FILE,
	ID_CONFIG_LIBRARY_DELETE,
	ID_CONFIG_CALENDAR_CALENDARS
};


#endif


