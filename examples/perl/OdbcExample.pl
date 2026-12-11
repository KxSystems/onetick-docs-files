
#################################################################
#
# This example illustrates how to query OneTick database through ODBC.
#
#
# Command line arguments:
# [-dsn <DataSourceName>], default DataSourceName is OMD_TEST_DSN.
# [-separator], default ",".
# [-user]
# [-password]
# When invoked, it presents you with a prompt (>).
# You can enter queries at the prompt.
# Multi-line queries are allowed - the query lines are concatenated
# until a command (such as 'go') is entered on a separate line.
#
##################################################################

use strict;
use Getopt::Long;
use DBI;
#use DBD::mysql;

#================================================================
# Subroutine OdbcExample
#================================================================

sub OdbcExample 
{
	my %opts = %{$_[0]};
	my $dsn = $opts{dsn};
	my $sep = $opts{separator};
	my $user = $opts{user};
	my $pwd = $opts{password};
	
	my $dsn_name = "dbi:ODBC:DSN=$dsn";
	
	# get sql query
	
	my ($line,$query);
	my $flag = 1;
	do {
		print ">";
	        $line = <STDIN>;
	        chomp $line;
	        if (lc($line) ne "go") {
	            $query = $query.$line;
	        }
	        else {
	            $flag = 0;
	        }
	} while($flag); 
	
	#print "DSN = $dsn\nSQL = $query\nseparator = $sep";
	
	# connect to database
	my $dbh = DBI->connect($dsn_name, $user, $pwd, {
	                    PrintError => 0,
	                    AutoCommit => 1
	                }) or die DBI->errstr;
        
        # prepare statement 
	my $sth = $dbh->prepare($query) or die $dbh->errstr;
       
        # execute query
        my $rv = $sth->execute or die $sth->errstr;
        
        # retrieve column names
        my $aref = $sth->{NAME};
        print join($sep,@$aref),"\n";

	# retrieve the rows
	while( $aref = $sth->fetchrow_arrayref ) {
        	print join($sep,@$aref),"\n";
        }
}

#================================================================
# Entry point for the console application.
#================================================================

my $usage = "Usage: OmdSql.pl [-dsn <DataSourceName>] \n"
. "  [-separator]\n" 
. "  [-user]\n" 
. "  [-password]\n" 
. "  [-help]\n";

# ----------  Parsing command line ----------  

my %options = (
        'dsn' => 'OMD_TEST_DSN',
        'separator' => ',',
);

my $result = GetOptions (
        'dsn:s'  => \$options{dsn},
        'separator:s'	=> \$options{separator},
        'user:s'	=> \$options{user},
        'password:s'	=> \$options{password},
        'help'      => \$options{help}
);
die($usage)  unless $result;

# ----------  Processing help option ----------  
die($usage)  if( $options{help} == 1);

eval{
        &OdbcExample(\%options);
};
# ---------- Catch thrown exceptions ----------- 
if ($@) 
{
        print "\nException caught: \n", $@, "\n";
}

