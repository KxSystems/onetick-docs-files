@ECHO off
SETLOCAL

SET PATH=../../bin;../../lib;%PATH%

IF NOT "%ONE_TICK_CONFIG%" == "" GOTO L1
SET cur_dir=%CD%
cd ../../../../
SET ONE_TICK_CONFIG=%CD%/client_data/config/one_tick_config.txt
cd %cur_dir%

:L1
FOR /F "tokens=1* delims=, " %%a in ("%*") do (SET file=%%~na
set params=%%b
)

if EXIST csomd.dll GOTO build
COPY ..\..\bin\csomd.dll .
 
:build
Csc /reference:csomd.dll /target:exe /out:%file%.exe %file%.cs InfoCallback.cs ExampleUtil.cs

@echo on
%file%.exe %params%

