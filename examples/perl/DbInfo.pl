
#################################################################
#
#      DnInfo.pl
#
# This example illustrates how to retrieve information about loaded databases.
#
# Command line arguments:
#    -config   - Name of one tick configuration file. Environment variable ONE_TICK_CONFIG is used if not passed.
#    -context  - Context name. Database name is looked up in this context. DEFAULT context is used if not passed.
#
#################################################################

use strict;
use Getopt::Long;
use omd;

#================================================================
# Subroutine DbStat
# Prints out statistic for given database.
#================================================================

sub DbStat
{
        my ($dbinfo, $connection) = @_;
        print $dbinfo->get_db_name(), "\n";
        
        my $dateranges = $dbinfo->get_loaded_date_ranges($connection);
        print "Loaded date ranges:\n";
        foreach my $daterange(@{$dateranges}) {
                print "[ ", $daterange->get_start_date, " , ",  $daterange->get_start_date," ]\n"; 
        }
        
		my $realtime_stat = new omd::RealtimeDbStat;
		$dbinfo->get_realtime_db_statistics($connection, $realtime_stat);
		if($realtime_stat->realtime_db_present()) {		
			print "Database is realtime";
			my $t = $realtime_stat->get_latest_tick_time();
			print "Latest tick time: ", $t->secs(), ".", $t->usecs(), "\n";
    	}    
        else {
                print "realtime database is not present\n";
        }
}
        

#================================================================
#
# Subroutine DbInfoExample
# Show list of databases and database statisticks.
#
# accepts command line options as an argument
#================================================================

sub DbInfoExample
{
        my %opts = %{$_[0]};

        # ----------  Initialize OneTick API ----------  
        
        my $lib;
        if($opts{'config'}) {
                print "config = $opts{'config'}\n"; 
                $lib = new omd::OneTickLib($opts{'config'});
        }
        else {
                print "config = $ENV{ONE_TICK_CONFIG}\n";
                $lib = new omd::OneTickLib(undef);
        }
        
        # ----------  Connect to context as logged in user ----------  
        #    "DEFAULT" context is used if not set in command line.
        
        my $context = ($opts{'context'}) ? $opts{'context'} : 'DEFAULT';
        print "context = $context\n";
        my $connection = new omd::Connection();
        $connection->connect($context);

        my $dbinfos = omd::DbInfo::get_all_databases($context);
        print "Registered databases\n";

        my %db_hash;
        my $db;
        foreach my $dbinfo(@{$dbinfos})
        {
                $db = $dbinfo->get_db_name();
                print $db, "\n";
                $db_hash{$db} = $dbinfo;
        }
        
        DB: while (1)
        {
                print "database: ";
                $db = <STDIN>;
                chop $db;               # Chop off newline
                last DB if (length($db) == 0); 
                if ( exists($db_hash{$db}) ) {
                        DbStat($db_hash{$db}, $connection);
                }
                else {
                	print "database $db is not found\n";
                }
        }

        $connection->disconnect();
}

#================================================================
#
# Entry point for the console application.
#
#================================================================

my $usage = "Usage: Dbinfo.pl OPTION ...\n" 
. "  [-config  <config_file_name>\n"
. "  [-context <context_name>]\n"
. "  [-help]\n";

# ----------  Parsing command line ----------  

my %options = (
        'config'  => '',
        'context' => 'DEFAULT',
        'db'      => ''
);

my $result = GetOptions (
        'config:s'  => \$options{config},
        'context:s' => \$options{context},
        'help'      => \$options{help}
);
die($usage)  unless $result;

# ----------  Processing help option ----------  
die($usage)  if( $options{help} == 1);

print "Options:\n";
eval{
        &DbInfoExample(\%options);
};
# ---------- Catch thrown exceptions ----------- 
if ($@) 
{
        print "\nException caught: \n", $@, "\n";
}

