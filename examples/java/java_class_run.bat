@echo off

set classname=%1
set PATH=../../bin;%PATH%

@echo on 
javac -classpath .;../../bin/jomd.jar %classname%.java

set tmp_var=%2 %3 %4 %5 %6 %7 %8 %9

shift 
shift
shift
shift
shift
shift
shift
shift
shift

java -classpath .;../../bin/jomd.jar %classname% %tmp_var% %1 %2 %3 %4 %5 %6 %7 %8 %9