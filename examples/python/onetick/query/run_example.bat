@ECHO off
SETLOCAL

SET PATH=../../../../bin;../../../../bin/python;../../../../lib;%PATH%
SET PYTHONPATH=%CD%;../../../../bin;../../../../bin/python;%PYTHONPATH%

IF NOT "%ONE_TICK_CONFIG%" == "" GOTO L1
SET cur_dir=%CD%
cd ../../../../../../
SET ONE_TICK_CONFIG=%CD%/client_data/config/one_tick_config.txt
cd %cur_dir%
:L1
FOR /F "tokens=1* delims=, " %%a in ("%*") do (SET file=%%~na
SET params=%%b
)
@echo on
python %file%.py %params%
