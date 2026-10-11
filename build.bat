@echo off
REM build.bat
REM Author: Justin Thoreson
REM Date: Fall 2026

set msvc=cl.exe
set msvc_flags=/std:c++latest /Wall /WX /EHsc

REM Default compiler errors to suppress
REM C4820: struct padding
REM C5045: Spectre mitigation
REM Suppressed compiler errors when including windows.h and conio.h
REM C4668: certain "WIN" preprocessor macros not defined
REM C4865: underlying type of enum will change when '/Zx:enumTypes' is specified on the command line
REM C5039: pointer/reference to potentially throwing function passed to 'extern "C"'
set msvc_suppressions=/wd4820 /wd5045 /wd4668 /wd4865 /wd5039

set sources=main.cpp alien.cpp bullet.cpp cannon.cpp config.cpp coordinate.cpp player.cpp result.cpp swarm.cpp terminal.cpp

%msvc% %msvc_flags% %msvc_suppressions% %sources%
