#!/bin/ksh

export LD_LIBRARY_PATH=../../lib:$LD_LIBRARY_PATH

export PERLLIB=../../bin:$PERLLIB
export PERL5LIB=../../bin:$PERL5LIB

perl sample.pl
