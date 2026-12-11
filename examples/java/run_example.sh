#!/bin/ksh

export PATH=../../bin:../../lib:${PATH}

if [ `uname` = "Darwin" ]
then
export DYLD_LIBRARY_PATH=../../bin:../../lib:${DYLD_LIBRARY_PATH}
else
export LD_LIBRARY_PATH=../../bin:../../lib:${LD_LIBRARY_PATH}
fi

if [ x$ONE_TICK_CONFIG = "x" ]
then
cd ../../../../
export ONE_TICK_CONFIG=$PWD/client_data/config/one_tick_config.txt
cd -
fi
filename=$1
shift

javac -classpath ".:../../bin/jomd.jar" $filename.java
java -classpath ".:../../bin/jomd.jar" $filename $*
