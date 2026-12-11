#################################################################
#
#      OtqQueryExample.cpp
#
# This example illustrates how to construct, modify and evaluate
# the query from the existing OTQ file.
#
# Command line arguments:
#    -otq_file          - Name of one tick query file.
#    -context           - Context name. Database name is looked up in this context.
#    -symbol_file       - Name of file that contain list of symbols to query. Individual symbols can be commented out by #. 
#    -symbol            - Space separated list of symbols to query. 
#    -symbol_date       - Date when queried securities had the specified names in form YYYYMMDD.
#    -start             - Start time of the query in form YYYYMMDDhhmmss.
#    -end               - End time of the query in form YYYYMMDDhhmmss.
#    -timezone          - Timezone of start and end time. Output times also will be shown in this timezone.
#    -apply_times_daily - If 'true', invoke the query multiple times, once for each day. 
#    -running_query     - If 'true', specified that the query is running. 
#    -params            - Space separated list of name/value pairs for otq variables. 
#
#################################################################

use strict;
use Getopt::Long;
#use Time::Local;
#use POSIX;
use InfoCallback;

use omd;

#================================================================
#
# Subroutine OtqQueryExample
# Construct,modify and evaluate the query from the existing OTQ file.
#
# accepts command line options as an argument
#================================================================

sub OtqQueryExample
{
	my %opts = %{$_[0]};

	# ----------  Initialize OneTick API ----------  
	
	my $lib = new omd::OneTickLib(undef);
	
	# ----------  Connect to context as logged in user ----------  
	#    "DEFAULT" context is used if not set in command line.
	
	print "context = $opts{'context'}\n";
	my $connection = new omd::Connection();
	$connection->connect($opts{'context'});
	
	
	# ----------  Receive option timezone from command line ----------  
	#    "GMT" is used if not set in command line. 
	
	my $timezone = $opts{'timezone'};
	print "timezone = $opts{'timezone'}\n";
	
	# ----------  Create user callback object ----------  
	
	my $callback = new InfoCallback(timezone => $timezone);
	
	# ----------  Create object to evaluate query from OTQ file ---------- 
	
	print "otq_file = $opts{'otq_file'}\n";
	my $otq_query=new omd::OtqQuery($opts{'otq_file'});
	
	# ----------  Processing symbols ----------
	
	my $symbols=new omd::StringCollection();
	
	# ----------  From command line ----------
	
	if(scalar(@opts{'symbol'})) {
		print "symbol =";
		print "  @{ $opts{'symbol'} }\n";
		foreach my $item (@{ $opts{'symbol'} }) {
			$symbols->push($item);
		}
	}
	
	# ----------  From symbol file ----------  
	
	if(scalar(@opts{'symbol_file'})) {
		print "symbol_file = $opts{'symbol_file'}\n";
		open (SOURCE, "< $opts{'symbol_file'}")
			or die "Error opening file: $!\n";
		while (my $symbol = <SOURCE>) {
			chomp($symbol);
			if ($symbol !~ /^#/) {
				$symbols->push($symbol);
			}
		}
		close (SOURCE); 
	}
	if (!$symbols->empty() ) {
		$otq_query->set_symbols($symbols);
	}
	
	# ----------  Processing symbol date ----------  
	
	if(length($opts{'symbol_date'})) {
		print "symbol_date = $opts{'symbol_date'}\n";
		$otq_query->set_symbol_date($opts{'symbol_date'});
	}

	# ----------  Processing start and end time ----------  

	if($opts{'start'} != 0) {
		print "start = $opts{'start'}\n";
		my $sec = omd::YYYYMMDDhhmmss_to_gmt_seconds($opts{'start'}, $timezone);
		$otq_query->set_start_time(new omd::timeval_t($sec,0));
	}
	if($opts{'end'} != 0) {
		print "end = $opts{'end'}\n";
		my $sec = omd::YYYYMMDDhhmmss_to_gmt_seconds($opts{'end'}, $timezone);
		$otq_query->set_end_time(new omd::timeval_t($sec,0));
	}
	
	$otq_query->set_apply_times_daily_flag(0, $opts{'timezone'});
	
	# ----------  Processing "apply_times_daily" option ---------- 
	
	if(length($opts{'apply_times_daily'})) {
		if(lc($opts{'apply_times_daily'}) eq "true") {
			print "apply_times_daily = true\n";
			$otq_query->set_apply_times_daily_flag(1, $timezone);
		}
		elsif(lc($opts{'apply_times_daily'}) eq "false") {
			print "apply_times_daily = false\n";
			$otq_query->set_apply_times_daily_flag(0, $timezone);
		}
		else {
			die "Invalid value $opts{'apply_times_daily'} for option apply_times_daily";
		}
	}
	
	# ----------  Processing "running query" option ---------- 
	
	if(length($opts{'running query'})) {
		if(lc($opts{'running query'}) eq "true") {
			print "running query = true\n";
			$otq_query->set_running_query_properties(1, new omd::RunningQueryProperties());
		}
		elsif(lc($opts{'running query'}) eq "false") {
			print "running query = false\n";
			$otq_query->set_running_query_properties(0, new omd::RunningQueryProperties());
		}
		else {
			die "Invalid value $opts{'running query'} for option running query";
		}
	}

	# ----------  Processing query parameters ----------  

	if( scalar(keys %{$opts{'otq_params'}}) != 0) {
		print "param =";
		my $params=new omd::otq_parameters_t();
		foreach my $item ( keys %{$opts{'otq_params'}} ) {
			print " $item=$opts{'otq_params'}{$item}";
			$params->set($item,$opts{'otq_params'}{$item});
		}
		$otq_query->set_otq_parameters($params);
		print "\n";
	}

	print "\n";

	# ----------  Evaluate query ----------  
	omd::RequestGroup::process_otq_file($otq_query, $callback, $connection);
	
	$connection->disconnect();
}
 
#================================================================
#
# Entry point for the console application.
#
#================================================================

my $usage = "Usage: otq_example.exe OPTION ...\n" 
. "  -otq_file <otq_file_name>\n"
. "  [-context <context_name>]\n"
. "  [-symbol_file <symbol file>]\n"
. "  [-symbol	<symbol1 symbol2 ...>]\n"
. "  [-symbol_date <YYYYMMDD>]\n"
. "  [-param <name1=value1 name2=value2 ...>]\n"
. "  [-start <YYYYMMDDhhmmss>]\n"
. "  [-end <YYYYMMDDhhmmss\n"
. "  [-timezone <timezone_name>]\n"
. "  [-apply_times_daily <true/false>]\n"
. "  [-running_query <true/false>]\n"
. "  [-help]\n"
. "All optional parameters are taken from OTQ file if not set\n";

# ----------  Parsing command line ----------  

my %options = (
	'context'	=> 'DEFAULT',
	'timezone'	=> 'GMT'
);

my $result = GetOptions (
	'context:s'		=> \$options{context},
	'otq_file:s'		=> \$options{otq_file},
	'param:s%' 		=> \$options{otq_params},
	'symbol:s@'		=> \$options{symbol},
	'symbol_file:s'		=> \$options{symbol_file},
	'symbol_date:s'		=> \$options{symbol_date},
	'timezone:s' 		=> \$options{timezone},
	'start:s'		=> \$options{start},
	'end:s'			=> \$options{end},
	'apply_times_daily:s'	=> \$options{apply_times_daily},
	'running_query:s' 	=> \$options{running_query},
	'help'			=> \$options{help}
);
die($usage)  unless $result;
die($usage) unless length($options{'otq_file'})>0;

# ----------  Processing help option ----------  
#print_cmd_options(\%options);
die($usage)  if( $options{help} == 1);

print "Options:\n";
eval{
	&OtqQueryExample(\%options);
};
# ---------- Catch thrown exceptions ----------- 
if ($@) 
{
	print "\nException caught: \n", $@, "\n";
}

