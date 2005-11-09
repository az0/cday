%define ver 0.5.2
Summary: An application that shows multiple calendars and an almanac
Name: cdaywx 
Version: %{ver}
Release: 2 
License: GPL 
Url: http://cday.sourceforge.net
Vendor: Andrew Ziem
Group: Applications/Databases 
Source: cdaywx-%{ver}.tar.bz2 
#BuildRequires: wx-config
BuildRoot: %{_tmppath}/%{name}-%{version}-buildroot


%description
CDAY Calendar Almanac displays today's day in multiple
calendars and displays events that happened on this day in history.

%prep
%setup

%build
make
cd wx;make

%install
rm -rf $RPM_BUILD_ROOT
cd wx;make prefix=$RPM_BUILD_ROOT bindir=$RPM_BUILD_ROOT%{_bindir} datadir=$RPM_BUILD_ROOT%{_datadir} install


%clean
[ ${RPM_BUILD_ROOT} != "/" ] && rm -rf ${RPM_BUILD_ROOT}

%files
%defattr(-,root,root)
%doc COPYING
%{_bindir}/*
%{_datadir}/applications/*


%changelog
* Tue Nov  8 2005 Andrew Ziem <andrewziem> 0.5.2-1
 - cleanup
 - update
* Sat May 15 2004 Andrew Ziem <andrewziem> 0.5.1-1
 - first RPM attempt
 - first cdaywx release

