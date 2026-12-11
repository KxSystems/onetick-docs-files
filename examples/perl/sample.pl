
use strict;

use omd;


# Define the callback class.
{
	package MyCallback;
	
	our @ISA = qw( omd::EpOutputCallback );
	
	sub process_symbol_name
	{
		my ($self, $symbol) = @_;
		$self->{symbol} = $symbol;
		
		print "Processing symbol $symbol\n";
	}
	
	sub process_callback_label
	{
		my ($self, $query) = @_;
		
		print "Processing process_callback_label $query\n";
	}
	
	sub process_tick_descriptor
	{
		my $self = shift;
		my $descriptor = shift;
	}
	
	
	sub process_event
	{
		my ($self, $tick, $timeval )= (shift, shift, shift);
		my $symbol = $self->{symbol};
		
		my ($secs, $usecs) = ($timeval->secs(), $timeval->usecs());
		
		my $value = $tick->get_double('VALUE');
		print"$symbol $secs $usecs $value\n";
	}

	sub clone
	{
		# In this simple example, don't need to copy any state.	
		my $copy = {};
		return bless($copy);
	}
	
} # end of package scope

# Initialization.
my $lib = new omd::OneTickLib(undef);

my $connection = new omd::Connection();
$connection->connect('DEFAULT', 'default');


my $dbinfos = omd::DbInfo::get_all_databases('DEFAULT');

print "Registered databases\n";

foreach my $dbinfo(@{$dbinfos})
{
	print $dbinfo->get_db_name(), "\n";
}

print "Sending a VOLUME, VWAP query, press Enter to continue\n";
<STDIN>;

my $request_group = new omd::RequestGroup();

my $callback = new MyCallback;

# If you have Time::Local, use timegm instead of this...

my $time1sec = 1070289025;
my $time2sec = 1070289325;

my $time1 = new omd::timeval_t($time1sec, 0);
my $time2 = new omd::timeval_t($time2sec, 0);

omd::RequestGroup::process_chain_queries( [ 'DEMO_L1::AA' ], [ 'SUM;TRD', 'VWAP;TRD' ],
	$time1, $time2, $callback, $connection, 0);
  
$connection->disconnect();
 
