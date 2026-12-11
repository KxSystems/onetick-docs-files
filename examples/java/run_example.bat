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
SET params=%%b
)


@echo on

@IF "%file%" ==""  GOTO Noinputfile

javac -classpath .;../../bin/jomd.jar %file%.java

@IF ERRORLEVEL   1 GOTO CompilationError

java -classpath .;../../bin/jomd.jar %file% %params%
@GOTO End




:CompilationError
@ECHO *#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#
@ECHO *#*#*# COMPILATION FAILED *#*#*#
@ECHO *#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#
@GOTO End



:Noinputfile
@ECHO ... Missing argument, please specify a name of a java example (without the .java extension)
@ECHO     Example:  run_example.bat OneTickJdbcExample

:End