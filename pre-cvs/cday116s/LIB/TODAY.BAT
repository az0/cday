@echo off
REM 
REM For use with CDAY and Telegard.
REM
REM MENU D-c:\util\pday.exe -f$DD$$MM$ > $TEMPPATH$today.msg
if exist %1 del %1

REM for debugging
echo 1 (file)   = %1
echo 2 (day)    = %2
echo 3 (month)  = %3
echo 4 (year)   = %3

c:
cd \bbs\pday

if "%2" == "" goto today

pday.exe -f%2%3%4 -basedir=c:\bbs\pday\ > %1
goto exit

:today
pday.exe -basedir=c:\bbs\pday\ > %1

:exit


