#!/bin/sh

classname=$1
shift 1
export PATH=../../bin:$PATH
export LD_LIBRARY_PATH=../../bin:$LD_LIBRARY_PATH

javac -classpath .:../../bin/jomd.jar ${classname}.java
java -classpath .:../../bin/jomd.jar ${classname} $*
