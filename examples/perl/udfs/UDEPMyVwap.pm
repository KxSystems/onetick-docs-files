use omdudf;

package UDEPMyVwap;

@ISA = ( 'omdudf::AggrProcessor' );

sub new {
	bless {};
}

sub process_correction {
}

sub process_cancellation {
}

sub describe_tick {	
	
	# Number all the ticks and compute volume to date.
	# Adding number of sources field
	my ($self, $desc) = (shift, shift);
	$desc->add_field("UDEPMyVwap", ${omd::DataType::TYPE_DOUBLE});
	$desc->add_field("Number_of_sources", ${omd::DataType::TYPE_INT32});

}

# Initialize the members.
sub set_symbol_name {
	
	my ($self, $symbol) = (shift, shift);
	
	reset();
	
}

sub process_event {
	my ($self, $intick) = (shift, shift);
	
	my $size = $intick->get_int($self->{'sizeidx'});
	my $price = $intick->get_double($self->{'priceidx'});
	
	$self->{'volume'} += $size;
	$self->{'turnover'} += $size * $price;
	$self->{'sumprice'} += $price;
	++$self->{'numtick'};	
}


sub finalize_calculations {
	my ($self, $outtick) = (shift, shift);
	
	if($self->{'volume'} != 0)
	{
		my $vwap = $self->{'turnover'} / $self->{'volume'};
		my $avgprice = $self->{'sumprice'} / $self->{'numtick'};
		$outtick->set_value("UDEPMyVwap", $vwap);
	}
	else
	{
		$outtick->set_value("UDEPMyVwap", 0);
	}
	my $number_sources = $self->get_number_of_sources();
	print "Number of sources for UDEPMyVwap node is: $number_sources \n ";
	
	$outtick->set_value("Number_of_sources", $number_sources);

	}

sub reset {
	my $self = shift;
	
	$self->{'volume'} = 0;
	$self->{'turnover'} = 0;
	$self->{'sumprice'} = 0;
	$self->{'numtick'} = 0;

	}


sub process_tick_descriptor {
	my ($self, $desc) = (shift, shift);
	
	$numfields = $desc->get_num_of_fields();
	
	$self->{'sizeidx'} = -1;
	$self->{'priceidx'} = -1;
	
	for($i = 0; $i < $numfields; ++$i)
	{
		$name = $desc->get_field($i)->get_name();
		if($name eq "SIZE")
		{
			$self->{'sizeidx'} = $i;
			next;
		}
		if($name eq "PRICE")
		{
			$self->{'priceidx'} = $i;
			next;
		}		
	}
	
	if($self->{'sizeidx'} == -1)
	{
		die "SIZE not found in tick descriptor";
	}
	
	if($self->{'priceidx'} == -1)
	{
		die "PRICE not found in tick descriptor";
	}
	
	print $self->{'sizeidx'}, "\n";
	print $self->{'priceidx'}, "\n";
	
}

# Creator. Must be a nested package.

package UDEPMyVwap::creator;

@ISA = ( 'omdudf::AggrCreator');

sub new {
	my $type = shift;
	bless {};
}

# Choose a nice name.
sub name {
	return "UDEPMyVwap";
}

sub is_aggr {
	return 1;
}

# Parameters are fetched and printed out but not
# used in any other way for this simple processor.
sub create {
	my $self = shift;
	my ($st, $end) = (shift, shift);
		
	my $params = shift;
	print $params->size(), "\n";
	
	for($i = 0; $i < $params->size(); ++$i)
	{
		$param = $params->get($i);
		print $param->get_name(), " = ", $param->get_value(), "\n";
	}
	
	return new UDEPMyVwap;

}

# Initialize the members.
sub set_symbol_name {
	
	my ($self, $symbol) = (shift, shift);
	
}
sub init_base_udf_processor {
	my $self = shift;
	$self->{base_processor} = shift;
}

sub get_state_variable_table {
	my $self = shift;
	return $self->{base_processor}->get_state_variable_table();
}

sub get_number_of_sources {
	my $self = shift;
	return $self->{base_processor}->get_number_of_sources();
}

sub get_params {
	my $self = shift;
	my $param_collection = shift;
	
}

1;