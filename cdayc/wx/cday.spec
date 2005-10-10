% define ver 0.50 Summary: An application that shows multiple calendars and an almanac.Name: cdaywx Version:%
{
ver}

Release: 2 License: GPL Url: http:	//cday.sourceforge.net
Group: Applications / Databases Source:cdaywx - % {
ver} -src.tar.bz2 BuildRequires: wxwin BuildRoot:% {
_tmppath} /% {
name} -% {
version} -buildroot
    % description
    CDAY Calendar Almanac displays today 's day in multiple
calendars and displays events that happened on this day in history.

%prep
%setup

%build
%make
cd wx;make

%install
rm -rf $RPM_BUILD_ROOT
mkdir -p $RPM_BUILD_ROOT%{_bindir}
mkdir -p $RPM_BUILD_ROOT/usr/share/cday

install -s -m 755 wx/cdaywx $RPM_BUILD_ROOT%{_bindir}/cdaywx

%clean
rm -rf $RPM_BUILD_ROOT

%files
%defattr(-,root,root,0775)
%doc COPYING.GPL
/usr/bin/cdaywx

%changelog
* Sat May 15 2004 Andrew Ziem <andrewziem>
 - first RPM attempt
 - first cdaywx release

