#!/bin/ksh

export PATH=../../bin:../../lib:${PATH}
export PERLLIB=../../bin:${PERLLIB}
export PERL5LIB=../../bin:${PERL5LIB}

if [ `uname` = "Darwin" ]
then
export DYLD_LIBRARY_PATH=../../bin:${DYLD_LIBRARY_PATH}
else
export LD_LIBRARY_PATH=../../bin:${LD_LIBRARY_PATH}
fi

if [ -z "$ONE_TICK_CONFIG" ]
then
cd ../../../../
export ONE_TICK_CONFIG=$PWD/client_data/config/one_tick_config.txt
cd -
fi
filename=$1
shift
perl $filename.pl $*
