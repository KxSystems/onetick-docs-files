use Time::Local;
use POSIX;

use omd;
use ExampleUtil;

#=============================================================
#      package InfoCallback
# User defined callback that just prints out the input data.
#=============================================================

package InfoCallback;
our @ISA = qw( omd::EpOutputCallback );

#-------------------------------------------------------------
# Creates and returns new InfoCallback object. 
# Timestamps are shown in the given timezone.
#-------------------------------------------------------------

sub new
{
	my $class = shift;
	my $self = {@_};
	bless($self,$class);
	return $self;
}

#-------------------------------------------------------------
# Replicate the callback object
#-------------------------------------------------------------

sub clone
{
	my $self = shift;
    	my $copy = { %$self };
    	bless $copy;
}
	
#-------------------------------------------------------------
# Assign label to this callback object. 
#-------------------------------------------------------------

sub process_callback_label
{
	my ($self, $label) = @_;
	$self->{label} = $label;
	print " Processing callback label: $label\n";
}

#-------------------------------------------------------------
# Report name of security which ticks are processed. 
#-------------------------------------------------------------

sub process_symbol_name
{
	my ($self, $symbol) = @_;
	$self->{symbol} = $symbol;
	print " Processing symbol name: $self->{symbol}\n";
}

#-------------------------------------------------------------
# Report a named group of securities, i.e. portfolio.
#-------------------------------------------------------------

sub process_group_name
{
	my ($self, $name) = @_;
	print " Processing symbol group name: $name\n";
}

#-------------------------------------------------------------
# Report tick type of the security which ticks are processed.
#-------------------------------------------------------------

sub process_tick_type
{
	my($self, $tick_type) = @_;
	print " Processing tick_type: ", $tick_type->get_tick_type(),"\n";
}

#-------------------------------------------------------------
# Process tick descriptor.
#-------------------------------------------------------------

sub process_tick_descriptor
{
	my ($self, $descriptor) = @_;
	print " Processing tick descriptor:\n";
	my ($size, $i, $field);
	for ($i = 0; $i < $descriptor->get_num_of_fields(); ++$i)
	{
		$field = $descriptor->get_field($i);
		print $field->get_name()," ",ExampleUtil::DataType_to_string($field->get_type())," ",$field->get_size(),"\n";
	}
}

#-------------------------------------------------------------
# Process tick.
#-------------------------------------------------------------

sub process_event
{
	my ($self, $tick, $timeval )=@_;
	my $t = omd::gmt_seconds_to_YYYYMMDDhhmmss($timeval->secs(), $self->{'timezone'});
	print " Processing tick: $t.";
	printf "%03d",$timeval->usecs()/10;
	print  " $self->{label} $self->{symbol}\n";
	for (my $i = 0; $i < $tick->get_num_of_fields(); ++$i)
	{
		my $type = $tick->get_type($i);
		if( ($type == $omd::DataType::TYPE_INT8) ||
		    ($type == $omd::DataType::TYPE_INT16)||
		    ($type == $omd::DataType::TYPE_INT32)||
		    ($type == $omd::DataType::TYPE_UINT32) ) {
			print $tick->get_int($i), " ";
		}
		elsif( ($type == $omd::DataType::TYPE_INT64) ||
		     ($type == $omd::DataType::TYPE_FLOAT) ||
		     ($type == $omd::DataType::TYPE_DOUBLE) ) {
			print $tick->get_double($i), " ";
		}
		elsif($type == $omd::DataType::TYPE_STRING) {
			print $tick->get_string($i)," ";
		}
		elsif($type == $omd::DataType::TYPE_TIME32) {
			my $t = omd::gmt_seconds_to_YYYYMMDDhhmmss($tick.get_int(i), $self->{'timezone'});
			print "$t ";
		}
		elsif(($type == $omd::DataType::TYPE_TIME_MSEC64) || ($type == $omd::DataType::TYPE_TIME_NSEC64)) {
			my $t = $tick->get_int64($i);
			$msec = $t%1000;
			$sec = ($t-$msec)/1000;
			print omd::gmt_seconds_to_YYYYMMDDhhmmss($sec, $self->{'timezone'});
			printf ".%03d ",$msec;
		}
		else {
			print $tick->field_as_string($i)," ";
		}
	}
	print "\n";
}

#-------------------------------------------------------------
# Process sorting order.
#-------------------------------------------------------------
sub process_sorting_order
{
	my ($self, $flag) = @_;
	print " Processing sorting order: sorted_by_time flag is ";
	print "not " if(!$flag);
	print "set\n";
}	

#-------------------------------------------------------------
# Report data quality changes.
#-------------------------------------------------------------

sub process_data_quality_change
{
	my ($self, $symbol_name, $data_quality, $timeval) = @_;
	my $t = omd::gmt_seconds_to_YYYYMMDDhhmmss($timeval->secs(), $self->{'timezone'});
	print " Processing data_quality_change: symbol: $symbol_name data quality type: ",ExampleUtil::DataQualityType_to_string($data_quality);
	print " $t.";
	printf "%03d\n",$timeval->usecs()/10;
}

#-------------------------------------------------------------
# Called after all the ticks were submitted
#-------------------------------------------------------------
sub done
{
	my $self = shift;
	print " Done: $self->{label} $self->{symbol}\n";
}

#-------------------------------------------------------------
# Error processing
#-------------------------------------------------------------

sub process_error
{
	my($self, $error_code, $error_msg)=@_;
	print " Processing error: $error_code $error_msg\n";
}

1;

