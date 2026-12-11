#!cygdrive/c/Perl/bin/perl -w

use strict;
use POSIX;
use Getopt::Long;

use omd;
use example_omdutils;

# This is our callback package.
# It outputs all the ticks and calculates volume.

{
	package mycallback;
	
	our (@ISA);
	@ISA = qw( omd::EpOutputCallback );
	
	sub process_symbol_name
	{
		my ($self, $symbol) = @_;
		
		$self->{symbol} = $symbol;
		print "Processing symbol $symbol\n";
	}
	
	sub process_callback_label
	{
		my ($self, $query) = @_;
		
		$self->{query} = $query;
		print "Processing query $query\n";
	}
	
	sub process_tick_descriptor
	{
		my ($self, $descriptor) = @_;
		
#		print "Descriptor for ($self->{symbol}, $self->{query})\n";
		print "Descriptor for $self->{symbol}\n";
		my ($size, $i, $field);
		$size = $descriptor->get_num_of_fields();
		for ($i = 0; $i < $size; ++$i)
		{
			$field = $descriptor->get_field($i);
#			print $field->get_name(), " ", $field->get_size(), " ";
			print $field->get_name(), " ";
		}

		$self->{num_fields}=$size;
		print "\n";
	}
	
	sub process_event
	{
		my $self = shift;
		my $tick = shift;
		my $timeval = shift;

		my $num_fields=$self->{num_fields};

		print "$self->{symbol} ,";
		my ($printable_timestamp) = POSIX::ctime($timeval->secs());
		chop $printable_timestamp;
		print " $printable_timestamp ";
		for (my $i = 0; $i < $num_fields; ++$i)
		{
			my $value = $tick->get_double($i);
			print ",".$value;
		}
		
		print "\n";
	}

	sub clone
	{
		my $copy = {};
		return bless($copy);
	}
	
} # end of package scope

sub get_args {
    my ($context_ref, $db_name_ref, $symbol_ref, $symbol_date_ref,
        $start_time_ref, $end_time_ref) = @_;
    
	$$context_ref = $$db_name_ref = $$symbol_ref = $$symbol_date_ref 
				  = $$start_time_ref = $$end_time_ref = undef;
	
	GetOptions ('context=s' => $context_ref,
	  			'db_name=s' => $db_name_ref,
				'symbol=s' => $symbol_ref,
				'symbol_date=i' => $symbol_date_ref,
				'start_time=i' => $start_time_ref,
				'end_time=i' => $end_time_ref);
	
	if (!(defined($$context_ref)&& defined($$db_name_ref) && 
		  defined($$symbol_ref)&& defined($$symbol_date_ref) && 
		  defined($$start_time_ref) && defined($$end_time_ref)))
	{
		print "Error: Incorrect usage\n";
		print "Usage: -context context -db_name db_name -symbol symbol -symbol_date symbol_date -start_time start_time -end_time end_time\n";
		return 0;
	}
	
	return 1;
}

sub main {
    # process scripts arguments
    my ($context, $db_name, $symbol, $symbol_date, $tick_type, 
		$start_time, $end_time);
    if (!get_args(\$context, \$db_name, \$symbol, \$symbol_date, 
				  \$start_time, \$end_time))
	{
        exit 1;
    }

    # Initialize the library
    my ($lib);
    $lib = new omd::OneTickLib(undef);

    # Create a connection.
    my ($conn);
    $conn = new omd::Connection();
    $conn->connect($context, "default");
    
 
	
	# Create a request.
    my ($reqgroup, $cb);

    $reqgroup = new omd::RequestGroup;
    $cb = new mycallback;

    my ($start_time_in_secs, $end_time_in_secs, $time1, $time2);
    if (!example_omdutils::Time::convert_date_and_time_to_calendar_time(
			$start_time, \$start_time_in_secs))
	{
	    print "Error: Invalid start time $start_time\n";
		example_omdutils::Misc::clean_up(1, $conn, 1, $lib);		
        exit 1;
	}
	if (!example_omdutils::Time::convert_date_and_time_to_calendar_time(
			$end_time, \$end_time_in_secs))
	{
	    print "Error: Invalid end time $end_time\n";
		example_omdutils::Misc::clean_up(1, $conn, 1, $lib);
		exit 1;
	}
 
    $time1 = new omd::timeval_t($start_time_in_secs, 0);
    $time2 = new omd::timeval_t($end_time_in_secs, 0);
	
	my ($symbols, @chain_queries, $chain_query);
	$symbols = ["$db_name\:\:$symbol"];
	
	$chain_query =  "COMPUTE(COMPUTE=\"TW_AVERAGE(INPUT_FIELD_NAME='ASK_SIZE') avg_ask_size," .
	"TW_AVERAGE(INPUT_FIELD_NAME='BID_SIZE') avg_bid_size," .
	"HIGH(INPUT_FIELD_NAME='ASK_PRICE') high_ask_price," .
	"HIGH(INPUT_FIELD_NAME='BID_PRICE') high_bid_price," .
	"FIRST(INPUT_FIELD_NAME='ASK_PRICE') first_ask_price," .
	"FIRST(INPUT_FIELD_NAME='BID_PRICE') first_bid_price," .
	"LAST(INPUT_FIELD_NAME='ASK_PRICE') last_ask_price," .
	"LAST(INPUT_FIELD_NAME='BID_PRICE') last_bid_price," .
	"TW_AVERAGE(INPUT_FIELD_NAME='ASK_PRICE') tw_avg_ask_price," .
	"TW_AVERAGE(INPUT_FIELD_NAME='BID_PRICE') tw_avg_bid_price," .
	"MEDIAN(INPUT_FIELD_NAME='ASK_PRICE') ask_median," .
	"MEDIAN(INPUT_FIELD_NAME='BID_PRICE') bid_median," .
	"TW_SPREAD(IN_BASIS_POINTS='false') tw_avg_spread," .
	"TW_SPREAD(IN_BASIS_POINTS='false') tw_avg_spread_bp" .
	"\", BUCKET_INTERVAL='300');QTE";

		
	push @chain_queries, $chain_query;
	

		
	omd::RequestGroup::process_chain_queries (
		$symbols, \@chain_queries, $time1, $time2, $cb, $conn, $symbol_date);

	@chain_queries=();



	$chain_query =  "ADD_FIELD(FIELD='SPREAD',VALUE='ASK_PRICE-BID_PRICE'), " .
			"AVERAGE(BUCKET_INTERVAL='300',INPUT_FIELD_NAME='SPREAD');" .
			"QTE";

	push @chain_queries, $chain_query;

	omd::RequestGroup::process_chain_queries (
		$symbols, \@chain_queries, $time1, $time2, $cb, $conn, $symbol_date);

	@chain_queries=();

	$chain_query =  "ADD_FIELD(FIELD='SPREAD',".
			"VALUE='(ASK_PRICE-BID_PRICE)*200/(ASK_PRICE+BID_PRICE)'), " .
			"AVERAGE(BUCKET_INTERVAL='300',INPUT_FIELD_NAME='SPREAD');" .
			"QTE";

	push @chain_queries, $chain_query;

	omd::RequestGroup::process_chain_queries (
		$symbols, \@chain_queries, $time1, $time2, $cb, $conn, $symbol_date);


	@chain_queries=();

	$chain_query =  "COMPUTE(COMPUTE=\"" .
	"HIGH(INPUT_FIELD_NAME='PRICE') high_price," .
	"LOW(INPUT_FIELD_NAME='PRICE') low_price," .
	"FIRST(INPUT_FIELD_NAME='PRICE') first_price," .
	"LAST(INPUT_FIELD_NAME='PRICE') last_price," .
	"SUM(INPUT_FIELD_NAME='SIZE') volume," .
	"VWAP vwap" .
	"\", BUCKET_INTERVAL='300');TRD";

	push @chain_queries, $chain_query;

	omd::RequestGroup::process_chain_queries (
		$symbols, \@chain_queries, $time1, $time2, $cb, $conn, $symbol_date);

	@chain_queries=();

	$chain_query =  "WHERE_CLAUSE(WHERE='SIZE > 100000'), " .
			"SUM (INPUT_FIELD_NAME='SIZE',BUCKET_INTERVAL='300');" .
			"TRD";

	push @chain_queries, $chain_query;

	omd::RequestGroup::process_chain_queries (
		$symbols, \@chain_queries, $time1, $time2, $cb, $conn, $symbol_date);

	@chain_queries=();

	$chain_query =  "TIME_FILTER(START_TIME='155500000', END_TIME='160000000', TIMEZONE='EST5EDT'), " .
			"COMPUTE(COMPUTE=\"VWAP close_price,NUM_TICKS num_close_trades, " .
			"SUM(INPUT_FIELD_NAME='SIZE') close_volume\");TRD";


	push @chain_queries, $chain_query;

	omd::RequestGroup::process_chain_queries (
		$symbols, \@chain_queries, $time1, $time2, $cb, $conn, $symbol_date);

	
	@chain_queries=();

	$chain_query =  "TIME_FILTER(START_TIME='093000000', END_TIME='093500000', TIMEZONE='EST5EDT'), " .
			"COMPUTE(COMPUTE=\"VWAP open_price,NUM_TICKS num_open_trades, " .
			"SUM(INPUT_FIELD_NAME='SIZE') open_volume\");TRD";

	push @chain_queries, $chain_query;

	omd::RequestGroup::process_chain_queries (
		$symbols, \@chain_queries, $time1, $time2, $cb, $conn, $symbol_date);

 	example_omdutils::Misc::clean_up(1, $conn, 1, $lib);
    exit 0;
}

eval 
{
	&main();
};

# catch thrown exceptions 
if ($@) 
{
	print "\nERROR: \n", $@, "\n";
}

1;
