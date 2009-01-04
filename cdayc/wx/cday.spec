%define ver 0.5.3

Summary: An application that shows multiple calendars and an almanac
Name: cdaywx
Version: %{ver}
Release: 1%{?dist}
License: GPLv3
Url: http://cday.sourceforge.net
Group: Applications/Databases
Source: cdaywx-%{ver}.tar.bz2
BuildRequires: wxGTK-devel
BuildRequires: gtk2-devel, libjpeg-devel
BuildRoot: %{_tmppath}/%{name}-%{version}-buildroot


%description
CDAY Calendar Almanac displays today's day in multiple
calendars and displays events that happened on this day in history.

%prep
%setup

%build
make %{?_smp_mflags}
make -C wx %{?_smp_mflags}

%install
rm -rf $RPM_BUILD_ROOT
make -C wx prefix=$RPM_BUILD_ROOT bindir=$RPM_BUILD_ROOT%{_bindir} datadir=$RPM_BUILD_ROOT%{_datadir} install


%clean
[ ${RPM_BUILD_ROOT} != "/" ] && rm -rf ${RPM_BUILD_ROOT}

%files
%defattr(-,root,root)
%doc COPYING
%{_bindir}/*
%{_datadir}/applications/*


%changelog
* Sun Jan 04 2009 Andrew Ziem <andrewziem>
 - freshen for Fedora 9
* Sat Feb 11 2006 Andrew Ziem <andrewziem> 0.5.2-1fc4
 - cleanup
 - update
* Sat May 15 2004 Andrew Ziem <andrewziem> 0.5.1-1
 - first RPM attempt
 - first cdaywx release

