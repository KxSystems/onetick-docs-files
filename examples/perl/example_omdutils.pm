package example_omdutils::Time;

sub convert_date_and_time_to_calendar_time {
    # converts YYYYMMDD or YYYYMMDDHHMMSS into calendar time

    my ($date_and_time, $calendar_time_ref) = @_;
    my ($sec, $min, $hour, $day, $mon, $year);
    my ($mktime_first_year_const) = 1900;

    if (($date_and_time>=10000000) &&
        ($date_and_time <= 99999999))
    {
        $sec = 0;
        $min = 0;
        $hour = 0;
        $day = $date_and_time % 100;
        $date_and_time = ($date_and_time - $day)/100;
        $mon = $date_and_time % 100;
        $date_and_time = ($date_and_time - $mon)/100;
        $mon--;
        $year = $date_and_time-$mktime_first_year_const;
        if (($sec<0) || ($sec>=60) ||
            ($min<0) || ($min>=60) ||
            ($hour<0) || ($hour>=24) ||
            ($day<0) || ($day>=31) ||
            ($mon<0) || ($mon>=12) ||
            ($year<1950-$mktime_first_year_const) ||
            ($year>2050-$mktime_first_year_const))
        {
            print "Error: Invalid datetime\n";
            return 0;
        } else
        {
            $$calendar_time_ref = POSIX::mktime($sec,$min,$hour,$day,$mon,$year,0,0,-1);
        }
     } elsif (($date_and_time>=10000000000000) &&
              ($date_and_time <= 99999999999999))
     {
        $sec = $date_and_time % 100;
        $date_and_time = ($date_and_time - $sec)/100;
        $min = $date_and_time % 100;
        $date_and_time = ($date_and_time - $min)/100;
        $hour = $date_and_time % 100;
        $date_and_time = ($date_and_time - $hour)/100;
        $day = $date_and_time % 100;
        $date_and_time = ($date_and_time - $day)/100;
        $mon = $date_and_time % 100;
        $date_and_time = ($date_and_time - $mon)/100;
        $mon--;
        $year = $date_and_time-$mktime_first_year_const;
        if (($sec<0) || ($sec>=60) ||
            ($min<0) || ($min>=60) ||
            ($hour<0) || ($hour>=24) ||
            ($day<0) || ($day>=31) ||
            ($mon<0) || ($mon>=12) ||
            ($year<1950-$mktime_first_year_const) ||
            ($year>2050-$mktime_first_year_const))
        {
            print "Error: Invalid datetime\n";
            return 0;
        } else
        {
            $$calendar_time_ref = POSIX::mktime($sec,$min,$hour,$day,$mon,$year,0,0,-1);
        }
    } else
    {
        print "Error: Invalid datetime\n";
        return 0;
    }
	
# print "$sec\t$min\t$hour\t$day\t$mon\t$year\n";
# print "STRFTIME ", POSIX::strftime( "%Y%m%d%H%M%S", 
#	                 $sec, $min, $hour, $day, $mon, $year, 2 ), "\n";
# print "MKTIME ", $$calendar_time_ref, "\n";
#
    return 1;
}

package example_omdutils::Misc;

sub clean_up {
	my ($conn_disconnect_flag, $conn,
		$lib_destroy_flag, $lib) = @_;
	
	if ($conn_disconnect_flag) {
		$conn->disconnect();
	}
	if ($lib_destroy_flag) {
        $lib->DESTROY;
	}
}

1;
