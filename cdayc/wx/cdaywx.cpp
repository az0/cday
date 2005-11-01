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
 * Y3B3Bou should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 *
 */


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

#include <iostream>		//for debugging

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
	wxTextCtrl *GetTextCtrl() const {
		return m_textctrl;
	} 
	void Refresh();
	void OnChar(wxKeyEvent & event);

	Library library;

      private:
	wxTextCtrl * m_textctrl;

DECLARE_EVENT_TABLE()
};

BEGIN_EVENT_TABLE(MyPanel, wxPanel)
EVT_CHAR(MyPanel::OnChar) 
END_EVENT_TABLE()
    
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
	DECLARE_EVENT_TABLE()bool b_lib_modified;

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

};

class MyFrame: public wxFrame {
      public:
	// ctor(s)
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


      private:

	MyPanel * m_panel;
	ConfigurationDialog *m_configuration_dialog;

DECLARE_EVENT_TABLE()};


class MyApp: public wxApp {
     public:
	virtual bool OnInit();
	virtual int OnExit();

     private:

	MyFrame * m_frame;
};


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
	Help_About = wxID_ABOUT,
	// configuration dialog
	ID_CONFIG_LIBRARY_ADD_DIRECTORY,
	ID_CONFIG_LIBRARY_ADD_FILE,
	ID_CONFIG_LIBRARY_DELETE,
	ID_CONFIG_CALENDAR_CALENDARS
};

// ----------------------------------------------------------------------------
// event tables and other macros for wxWindows
// ----------------------------------------------------------------------------

// the event tables connect the wxWindows events with the functions (event
// handlers) which process them. It can be also done at run-time, but for the
// simple menu events like this the static method is much simpler.
BEGIN_EVENT_TABLE(MyFrame, wxFrame)
    EVT_MENU(File_Quit, MyFrame::OnQuit)
    EVT_MENU(Edit_Copy, MyFrame::OnEditCopy)
    EVT_MENU(Options_Edit, MyFrame::OnOptionsEdit)
    EVT_MENU(Options_Jump, MyFrame::OnOptionsJump)
    EVT_MENU(Options_Yesterday, MyFrame::OnOptionsYesterday)
    EVT_MENU(Options_Today, MyFrame::OnOptionsToday)
    EVT_MENU(Options_Tomorrow, MyFrame::OnOptionsTomorrow)
    EVT_MENU(Help_About, MyFrame::OnHelpAbout)
    END_EVENT_TABLE()BEGIN_EVENT_TABLE(ConfigurationDialog, wxDialog)
    EVT_BUTTON(ID_CONFIG_LIBRARY_ADD_DIRECTORY,
	   ConfigurationDialog::
	   OnLibraryAddDirectory) EVT_BUTTON(ID_CONFIG_LIBRARY_ADD_FILE,
					     ConfigurationDialog::
					     OnLibraryAddFile)
    EVT_BUTTON(ID_CONFIG_LIBRARY_DELETE,
	   ConfigurationDialog::
	   OnLibraryDelete) EVT_CHECKBOX(ID_CONFIG_CALENDAR_CALENDARS,
					 ConfigurationDialog::
					 OnCalendarCalendars)
 END_EVENT_TABLE()


// Create a new application object: this macro will allow wxWindows to create
// the application object during program execution (it's better than using a
// static object for many reasons) and also implements the accessor function
// wxGetApp() which will return the reference of the right type (i.e. MyApp and
// not wxApp)

IMPLEMENT_APP(MyApp)


// ============================================================================
// implementation
// ============================================================================


// ----------------------------------------------------------------------------
// the application class
// ----------------------------------------------------------------------------

bool MyApp::OnInit()
{
	SetAppName(_T("cdaywx"));

	m_frame = new MyFrame(_T("CDAY Calendar Almanac"),
			      wxPoint(50, 50), wxSize(450, 340));

	m_frame->Show(TRUE);

	return TRUE;
}

int MyApp::OnExit()
{
	delete m_config;
	return 1;
}

// ----------------------------------------------------------------------------
// main frame
// ----------------------------------------------------------------------------

// frame constructor
MyFrame::MyFrame(const wxString & title, const wxPoint & pos, const wxSize & size, long style):wxFrame(NULL, -1, title, pos, size,
	style)
{
#if wxUSE_MENUS
	wxMenu *menuFile = new wxMenu;
	wxMenu *menuHelp = new wxMenu;
	wxMenu *menuOptions = new wxMenu;

	wxMenu *menuEdit = new wxMenu;

//todo: search database
//todo: edit database
	menuFile->Append(File_Quit, _T("E&xit\tAlt-X"),
			 _T("Quit this program"));
	menuEdit->Append(Edit_Copy, _T("&Copy\tCtrl-C"),
			 _("Copy text to clipboard"));
	menuOptions->Append(Options_Edit, _T("&Edit"), _("Edit options"));
	menuOptions->AppendSeparator();
	menuOptions->Append(Options_Jump, _T("&Jump"),
			    _("Go to any date"));
	menuOptions->Append(Options_Yesterday, _T("&Previous day"));
	menuOptions->Append(Options_Today, _T("&Today"), _("Today"));
	menuOptions->Append(Options_Tomorrow, _T("&Next day"));
	menuHelp->Append(Help_About, _T("&About...\tF1"),
			 _T("Show about dialog"));

	wxMenuBar *menuBar = new wxMenuBar();
	menuBar->Append(menuFile, _T("&File"));
	menuBar->Append(menuEdit, _T("&Edit"));
	menuBar->Append(menuOptions, _T("&Options"));
	menuBar->Append(menuHelp, _T("&Help"));

	SetMenuBar(menuBar);
#endif				// wxUSE_MENUS

	m_panel = new MyPanel(this, 10, 10, 300, 300);

#if wxUSE_STATUSBAR
	// create a status bar just for fun (by default with 1 pane only)
//    CreateStatusBar(2);
//    SetStatusText(_T("Welcome to wxWindows!"));
#endif				// wxUSE_STATUSBAR3A

	m_configuration_dialog = new ConfigurationDialog(this);

}


MyFrame::~MyFrame()
//overload?
{
	delete m_panel;
}

// event handlers

void
 MyFrame::OnQuit(wxCommandEvent & WXUNUSED(event))
{
	// TRUE is to force the frame to close
	Close(TRUE);
}


void ConfigurationDialog::
OnLibraryAddFile(wxCommandEvent & WXUNUSED(event))
{
	wxFileDialog dialog(this,
			    wxT("Choose a CDAY library to scan for events"),
			    m_config->
			    Storage()-> Read("/library/last_file_add_file",
					     wxFileName::GetHomeDir()), "",
			    "*.*", wxOPEN);

	// todo: check valid, no duplicates
	if (wxID_OK == dialog.ShowModal()) {
		wxFileName fn(dialog.GetPath());
		if (!fn.FileExists()) {
			//possible?
			wxMessageDialog msg(this,
					    _T
					    ("You must choose a file that exists."),
					    _T("Error"),
					    wxOK | wxICON_ERROR);
		} else {
			m_config->Storage()->
			    Write("/library/last_file_add_file",
				  fn.GetPath());
			m_libraries_listbox->Append(dialog.GetPath());
			b_lib_modified = TRUE;
		}
	}
}

void ConfigurationDialog::
OnLibraryAddDirectory(wxCommandEvent & WXUNUSED(event))
{
	wxDirDialog dialog(this,
			   _T
			   ("Choose a directory to scan for CDAY library files"),
			   m_config->Storage()->
			   Read("/library/last_file_add_directory",
				wxFileName::GetHomeDir()));

	if (wxID_OK == dialog.ShowModal()) {
		// todo: check exists, check valid
		m_config->Storage()->
		    Write("/library/last_file_add_directory",
			  dialog.GetPath());
		m_libraries_listbox->Append(dialog.GetPath());
		b_lib_modified = TRUE;
	}
}


void ConfigurationDialog::
OnCalendarCalendars(wxCommandEvent & WXUNUSED(event))
{
	m_calendar_cb_french->Enable(m_calendar_cb_calendars->IsChecked());
	m_calendar_cb_gue->Enable(m_calendar_cb_calendars->IsChecked());
	m_calendar_cb_hebrew->Enable(m_calendar_cb_calendars->IsChecked());
	m_calendar_cb_gregorian->Enable(m_calendar_cb_calendars->
					IsChecked());
	m_calendar_cb_julian->Enable(m_calendar_cb_calendars->IsChecked());
	m_calendar_cb_jdn->Enable(m_calendar_cb_calendars->IsChecked());
	m_calendar_cb_mayan->Enable(m_calendar_cb_calendars->IsChecked());
	m_calendar_cb_moon->Enable(m_calendar_cb_calendars->IsChecked());
	m_calendar_cb_shire->Enable(m_calendar_cb_calendars->IsChecked());
	m_calendar_cb_stardate->Enable(m_calendar_cb_calendars->
				       IsChecked());
}


void ConfigurationDialog::Go(bool * b_lib_refresh)
{
	bool b;

	m_config->Storage()->Read("/calendars/any", &b, TRUE);
	m_calendar_cb_calendars->SetValue(b);

	m_config->Storage()->Read("/calendars/french", &b, TRUE);
	m_calendar_cb_french->SetValue(b);

	m_config->Storage()->Read("/calendars/gue", &b, TRUE);
	m_calendar_cb_gue->SetValue(b);

	m_config->Storage()->Read("/calendars/hebrew", &b, TRUE);
	m_calendar_cb_hebrew->SetValue(b);

	m_config->Storage()->Read("/calendars/gregorian", &b, TRUE);
	m_calendar_cb_gregorian->SetValue(b);

	m_config->Storage()->Read("/calendars/julian", &b, TRUE);
	m_calendar_cb_julian->SetValue(b);

	m_config->Storage()->Read("/calendars/jdn", &b, TRUE);
	m_calendar_cb_jdn->SetValue(b);

	m_config->Storage()->Read("/calendars/mayan", &b, TRUE);
	m_calendar_cb_mayan->SetValue(b);

	m_config->Storage()->Read("/calendars/moon", &b, TRUE);
	m_calendar_cb_moon->SetValue(b);

	m_config->Storage()->Read("/calendars/shire", &b, TRUE);
	m_calendar_cb_shire->SetValue(b);

	m_config->Storage()->Read("/calendars/stardate", &b, TRUE);
	m_calendar_cb_stardate->SetValue(b);


	m_config->Storage()->SetPath("/libraries/load");

	// todo: could be improved here
	wxCommandEvent e;
	OnCalendarCalendars(e);

	long dummy;
	wxString s, s2;

	m_libraries_listbox->Clear();
	b = m_config->Storage()->GetFirstEntry(s, dummy);

	while (b) {
		if (m_config->Storage()->Read(s, &s2)) {
			m_libraries_listbox->Append(s2);
		}
		b = m_config->Storage()->GetNextEntry(s, dummy);
	}


	b_lib_modified = false;

	if (wxID_OK == ShowModal()) {
		// commit settings to persistent storage
		m_config->Storage()->Write("/calendars/any",
					   m_calendar_cb_calendars->
					   GetValue());
		m_config->Storage()->Write("/calendars/french",
					   m_calendar_cb_french->
					   GetValue());
		m_config->Storage()->Write("/calendars/gue",
					   m_calendar_cb_gue->GetValue());
		m_config->Storage()->Write("/calendars/hebrew",
					   m_calendar_cb_hebrew->
					   GetValue());
		m_config->Storage()->Write("/calendars/gregorian",
					   m_calendar_cb_gregorian->
					   GetValue());
		m_config->Storage()->Write("/calendars/julian",
					   m_calendar_cb_julian->
					   GetValue());
		m_config->Storage()->Write("/calendars/jdn",
					   m_calendar_cb_jdn->GetValue());
		m_config->Storage()->Write("/calendars/mayan",
					   m_calendar_cb_mayan->
					   GetValue());
		m_config->Storage()->Write("/calendars/moon",
					   m_calendar_cb_moon->GetValue());
		m_config->Storage()->Write("/calendars/shire",
					   m_calendar_cb_shire->
					   GetValue());
		m_config->Storage()->Write("/calendars/stardate",
					   m_calendar_cb_stardate->
					   GetValue());

		m_config->Storage()->DeleteGroup("/libraries/load");

		for (int i = 0; i < m_libraries_listbox->GetCount(); i++) {
			wxString k;

			k.Printf("/libraries/load/%i", i);

			m_config->Storage()->Write(k,
						   m_libraries_listbox->
						   GetString(i));
		}
	}

	*b_lib_refresh = b_lib_modified;
}

void ConfigurationDialog::OnLibraryDelete(wxCommandEvent & WXUNUSED(event))
{
	if (-1 == m_libraries_listbox->GetSelection()) {
		wxMessageBox(wxT("Please select an item from the list."),
			     wxT("Error"), wxOK | wxICON_ERROR, this);
	} else {
		//todo multiple choices
		m_libraries_listbox->Delete(m_libraries_listbox->
					    GetSelection());
		b_lib_modified = TRUE;
	}
}

ConfigurationDialog::ConfigurationDialog(wxWindow * parent):wxDialog(parent, -1, wxString(wxT("cday configuration")),
	 wxDefaultPosition, wxSize(600,
				   450))
{
//    wxDialog *m_dialog = new wxDialog(parent,1, _("Configuration"), wxDefaultPosition, wxSize(600,450), wxRESIZE_BORDER);

	wxNotebook *m_notebook =
	    new wxNotebook(this, -1, wxDefaultPosition, wxSize(550, 400));
//    wxNotebookSizer *m_nbs = new wxNotebookSizer(m_notebook);

	wxBoxSizer *topsizer = new wxBoxSizer(wxVERTICAL);
	topsizer->Add(m_notebook, 1, 0, 10);


	// LIBRARIES NOTEBOOK

	wxPanel *m_libraries = new wxPanel(m_notebook);

	wxBoxSizer *m_libraries_sizer = new wxBoxSizer(wxHORIZONTAL);

	m_libraries_listbox =
	    new wxListBox(m_libraries, -1, wxPoint(10, 10),
			  wxSize(400, 70));

	m_libraries_sizer->Add(m_libraries_listbox, 0, wxEXPAND | wxALL,
			       10);

	wxBoxSizer *m_libraries_buttons_sizer = new wxBoxSizer(wxVERTICAL);

	m_libraries_buttons_sizer->
	    Add(new
		wxButton(m_libraries, ID_CONFIG_LIBRARY_ADD_DIRECTORY,
			 _T("Add directory")), 0, wxALL, 10);
	m_libraries_buttons_sizer->
	    Add(new
		wxButton(m_libraries, ID_CONFIG_LIBRARY_ADD_FILE,
			 _T("Add file")), 0, wxALL, 10);
	m_libraries_buttons_sizer->
	    Add(new
		wxButton(m_libraries, ID_CONFIG_LIBRARY_DELETE,
			 wxT("Delete")), 0, wxALL, 10);

	m_libraries_sizer->Add(m_libraries_buttons_sizer, 1, wxEXPAND);

	m_libraries->SetAutoLayout(TRUE);
	m_libraries->SetSizer(m_libraries_sizer);

	m_libraries_sizer->SetSizeHints(m_libraries);

	m_notebook->AddPage(m_libraries, wxT("Libraries"), TRUE);

	// END LIBRARIES NOTEBOOK

	// CALENDAR NOTEBOOK

	wxPanel *m_calendar = new wxPanel(m_notebook);

	wxBoxSizer *m_calendar_sizer = new wxBoxSizer(wxVERTICAL);

	m_calendar_cb_calendars =
	    new wxCheckBox(m_calendar, ID_CONFIG_CALENDAR_CALENDARS,
			   wxT("Enable calendars"));
	m_calendar_sizer->Add(m_calendar_cb_calendars, 0, wxALL, 5);
	m_calendar_cb_calendars->
	    SetToolTip(wxT("Uncheck to disable all calendars."));

	m_calendar_cb_french =
	    new wxCheckBox(m_calendar, -1, wxT("French Revolutionary"));
	m_calendar_sizer->Add(m_calendar_cb_french, 0, wxALL, 5);

	m_calendar_cb_gregorian =
	    new wxCheckBox(m_calendar, -1, wxT("Gregorian"));
	m_calendar_sizer->Add(m_calendar_cb_gregorian, 0, wxALL, 5);
	m_calendar_cb_gregorian->
	    SetToolTip(wxT("The most popular calendar in use"));

	m_calendar_cb_gue =
	    new wxCheckBox(m_calendar, -1, _T("Great Underground Empire"));
	m_calendar_sizer->Add(m_calendar_cb_gue, 0, wxALL, 5);
	m_calendar_cb_gue->SetToolTip(_T("Used in Zork"));

	m_calendar_cb_hebrew =
	    new wxCheckBox(m_calendar, -1, wxT("Hebrew"));
	m_calendar_sizer->Add(m_calendar_cb_hebrew, 0, wxALL, 5);

	m_calendar_cb_julian =
	    new wxCheckBox(m_calendar, -1, wxT("Julian"));
	m_calendar_sizer->Add(m_calendar_cb_julian, 0, wxALL, 5);
	m_calendar_cb_julian->
	    SetToolTip(wxT("The father of the Gregorian calendar"));

	m_calendar_cb_jdn =
	    new wxCheckBox(m_calendar, -1, wxT("Julian Day Numbers"));
	m_calendar_sizer->Add(m_calendar_cb_jdn, 0, wxALL, 5);
	m_calendar_cb_jdn->
	    SetToolTip(_T
		       ("A serial date system popular in astronomy; not related to the Julian calendar"));

	m_calendar_cb_mayan = new wxCheckBox(m_calendar, -1, _T("Mayan"));
	m_calendar_sizer->Add(m_calendar_cb_mayan, 0, wxALL, 5);

	m_calendar_cb_moon =
	    new wxCheckBox(m_calendar, -1, _T("Moon phase"));
	m_calendar_sizer->Add(m_calendar_cb_moon, 0, wxALL, 5);

	m_calendar_cb_shire = new wxCheckBox(m_calendar, -1, _T("Shire"));
	m_calendar_sizer->Add(m_calendar_cb_shire, 0, wxALL, 5);

	m_calendar_cb_shire->
	    SetToolTip(_T("Used in Tolkein's Lord of the Rings"));

	m_calendar_cb_stardate =
	    new wxCheckBox(m_calendar, -1, _T("Star date"));
	m_calendar_sizer->Add(m_calendar_cb_stardate, 0, wxALL, 5);

	m_calendar_sizer->SetSizeHints(m_calendar);
	m_calendar->SetSizer(m_calendar_sizer);

	m_notebook->AddPage(m_calendar, wxT("Calendars"), FALSE);

	// END CALENDAR NOTEBOOK    

//todo: pick a default button

	wxBoxSizer *button_sizer = new wxBoxSizer(wxHORIZONTAL);

	wxButton *m_button_ok = new wxButton(this, wxID_OK, wxT("Save"));
	m_button_ok->
	    SetToolTip(_T("Save configuration changes and close"));
	button_sizer->Add(m_button_ok, 0, wxALL, 10);

	wxButton *m_button_cancel =
	    new wxButton(this, wxID_CANCEL, wxT("Discard"));
	m_button_cancel->SetToolTip(_T("Close without saving changes"));
	button_sizer->Add(m_button_cancel, 0, wxALL, 10);

	//todo: defaults for this page
	//todo: help

	topsizer->Add(button_sizer, 0, wxALIGN_RIGHT);
	SetSizer(topsizer);
	topsizer->SetSizeHints(this);
}

ConfigurationDialog::~ConfigurationDialog()
{
	m_libraries_listbox->Destroy();
}

void LoadLibraries(Library * library, wxWindow * parent)
{
	m_config->Storage()->SetPath("/libraries/load");

	bool b;
	long dummy;
	wxString s, s2;

	b = m_config->Storage()->GetFirstEntry(s, dummy);

	while (b) {
		if (m_config->Storage()->Read(s, &s2)) {
			library->QueueFile(s2);
		}
		b = m_config->Storage()->GetNextEntry(s, dummy);
	}

	library->ReadQueued(parent);
}

void MyFrame::OnEditCopy(wxCommandEvent & WXUNUSED(event))
{
	long l1, l2;
	m_panel->GetTextCtrl()->GetSelection(&l1, &l2);
	if (l1 == l2) {
		// if nothing selected, copy everything
		if (wxTheClipboard->Open()) {
			wxTheClipboard->
			    SetData(new
				    wxTextDataObject(m_panel->
						     GetTextCtrl()->
						     GetValue()));
			wxTheClipboard->Close();
		}
	} else {
		// copy selection
		m_panel->GetTextCtrl()->Copy();
	}

}


void MyFrame::OnOptionsEdit(wxCommandEvent & WXUNUSED(event))
{
	bool b_lib_refresh;

	m_configuration_dialog->Go(&b_lib_refresh);
	if (b_lib_refresh) {
		m_panel->library.Clear();
		m_panel->library.filestoscan.Clear();
		LoadLibraries(&m_panel->library, this);
	}
	m_panel->Refresh();	// todo: conditionally, optimially
}

void MyFrame::OnOptionsJump(wxCommandEvent & WXUNUSED(event))
{
	wxDialog *dlg =
	    new wxDialog(this, -1, _T("Choose a date"), wxPoint(-1, -1),
			 wxSize(-1, -1), wxCAPTION);

	wxDateTime d(m_config->GetDateTime());

	wxBoxSizer *topsizer = new wxBoxSizer(wxVERTICAL);

	wxCalendarCtrl *cal =
	    new wxCalendarCtrl(dlg, -1, wxDefaultDateTime,
			       wxDefaultPosition,
			       wxDefaultSize,
			       wxCAL_SUNDAY_FIRST |
			       wxCAL_SHOW_SURROUNDING_WEEKS,
			       _T("Choose a date"));
	cal->SetDate(d);

	topsizer->Add(cal, 1, wxEXPAND | wxALL, 10);

	wxBoxSizer *buttonsizer = new wxBoxSizer(wxHORIZONTAL);
	buttonsizer->Add(new wxButton(dlg, wxID_OK, _("OK")), 0, wxALL,
			 10);

	buttonsizer->Add(new wxButton(dlg, wxID_CANCEL, _("Cancel")),
			 0, wxALL, 10);

	topsizer->Add(buttonsizer, 0, wxALIGN_CENTER);

	dlg->SetSizer(topsizer);
	topsizer->SetSizeHints(dlg);
	if (wxID_OK == dlg->ShowModal()) {
		m_config->Set(cal->GetDate());
		m_panel->Refresh();
	}
	dlg->Destroy();

}

void MyFrame::OnOptionsYesterday(wxCommandEvent & WXUNUSED(event))
{
	m_config->dt.Subtract(wxTimeSpan::Days(1));
	m_panel->Refresh();
}

void MyFrame::OnOptionsToday(wxCommandEvent & WXUNUSED(event))
{
	m_config->dt = wxDateTime::Now();
	m_panel->Refresh();
}

void MyFrame::OnOptionsTomorrow(wxCommandEvent & WXUNUSED(event))
{
	m_config->dt.Add(wxTimeSpan::Days(1));
	m_panel->Refresh();
}


void MyFrame::OnHelpAbout(wxCommandEvent & WXUNUSED(event))
{
	wxDialog dialog(this, -1, wxT("About cday"), wxDefaultPosition,
			wxSize(300, 200));

	wxBoxSizer *m_sizer = new wxBoxSizer(wxVERTICAL);

	wxStaticText *m_text =
	    new wxStaticText(&dialog, -1,
			     wxT
			     ("cdaywx 0.5.1\nCDAY Calendar Almanac\nCopyright (c) 2003-2005 Andrew Ziem"),
			     wxDefaultPosition, wxDefaultSize,
			     wxALIGN_CENTRE);

	m_sizer->Add(m_text, 1, wxEXPAND | wxALL, 10);

	wxButton *m_button_ok =
	    new wxButton(&dialog, wxID_OK, wxT("&Close"));
	m_button_ok->SetDefault();
	m_button_ok->SetFocus();

	m_sizer->Add(m_button_ok, 0, wxALL, 10);

	dialog.SetSizer(m_sizer);
	m_sizer->SetSizeHints(&dialog);

	dialog.ShowModal();
}



void MyPanel::OnChar(wxKeyEvent & event)
{
	switch (event.GetKeyCode()) {
	case WXK_RIGHT:
	case WXK_NEXT:

		m_config->dt.Add(wxTimeSpan::Days(1));
		Refresh();
		break;

	case WXK_PRIOR:
	case WXK_LEFT:

		m_config->dt.Subtract(wxTimeSpan::Days(1));
		Refresh();
		break;

	case WXK_UP:
	case WXK_HOME:
		m_config->dt = wxDateTime::Now();

		Refresh();

		break;


	default:
		event.Skip();
	}

}


MyPanel::MyPanel(wxFrame * frame, int x, int y, int w,
		 int h):wxPanel(frame, -1, wxPoint(x, y), wxSize(w, h),
				wxWANTS_CHARS)
{
	wxBoxSizer *m_boxsizer = new wxBoxSizer(wxVERTICAL);

	//todo: wants chars doesnt really work    
	//todo: make read only plus clipboard
	m_textctrl =
	    new wxTextCtrl(this, -1, _T(""), wxDefaultPosition,
			   wxDefaultSize,
			   wxTE_MULTILINE | wxWANTS_CHARS | wxTE_READONLY);


	m_boxsizer->Add(m_textctrl, 1, wxEXPAND | wxALL, 10);

	SetSizer(m_boxsizer);
	m_boxsizer->SetSizeHints(this);

	LoadLibraries(&library, NULL);

	Refresh();

//    frame->SetFocus(m_textctrl);
}


void
 MyPanel::Refresh()
{
	wxTextCtrl & textCtrl = *GetTextCtrl();

	wxString data;

	bool b;

	m_config->Storage()->Read("/calendars/any", &b, TRUE);

	if (b) {
		data = calendarData();
		data.Append(_T("\n"));
	}

	data.Append(library.
		    Show(EVENT_GENERAL, m_config->GetMonth(),
			 m_config->dt.GetDay(),
			 m_config->dt.GetWeekDay()));
	data.Append(library.
		    Show(EVENT_BIRTHDAY, m_config->GetMonth(),
			 m_config->dt.GetDay(), m_config->GetWeekDay()));
	data.Append(library.
		    Show(EVENT_REMINDER, m_config->GetMonth(),
			 m_config->dt.GetDay(), m_config->GetWeekDay()));

	textCtrl.SetValue(data);

}
