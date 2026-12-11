#!/bin/sh
$1 ${@:2} 
ONETICK_EXIT_CODE=$?
if [[ $OMD_DEBUG_SLEEP_AFTER_EXIT == "TRUE" ]] ; then
    sleep infinity
fi
exit $ONETICK_EXIT_CODE