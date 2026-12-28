; example1.nsi
;
; This script is perhaps one of the simplest NSIs you can make. All of the
; optional settings are left to their default settings. The installer simply 
; prompts the user asking them where to install, and drops a copy of example1.nsi
; there. 

;--------------------------------

; The name of the installer
Name "CDAY"

; The file to write
OutFile "cday-setup.exe"

; The default installation directory
InstallDir $PROGRAMFILES\CDAY

;--------------------------------

; Pages

page license
Page directory
Page instfiles


;--------------------------------

LoadLanguageFile "${NSISDIR}\Contrib\Language files\English.nlf"

LicenseText "This program is Licensed under the GNU General Public License (GPL)."
LicenseData "COPYING"

;--------------------------------

; The stuff to install
Section "" ;No components page, name is not important

  ; Set output path to the installation directory.
  SetOutPath $INSTDIR
  
  ; Put file there
  File cdaywx.exe
  File mingwm10.dll  



  
SectionEnd ; end the section
