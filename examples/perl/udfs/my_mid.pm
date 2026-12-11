
use omdudf;

package my_mid;

@ISA = ( "omdudf::GenericProcessor" );

sub new {
	my $self = bless {};

}


sub describe_tick {	
	
	my ($self, $desc) = (shift, shift);
	
	# Set up a 'mid' field in the descriptor.
	
	$desc->add_field("mid", ${omd::DataType::TYPE_DOUBLE});
}


sub set_symbol_name {
	
	my ($self, $symbol, $datetime, $srcindex) = (shift, shift, shift, shift);
	
	if($srcindex != 0)
	{
		die "my_mid doesn't support more than one source\n";
	}	
	
}

sub process_tick_descriptor {

}

sub process_event {
	my ($self, $intick, $outtick, $time, $srcindex) = (shift, shift, shift, shift, shift);
	
	my $ask = $intick->get_double("ASK_PRICE");
	my $bid = $intick->get_double("BID_PRICE");
	
	my $mid;
	if(!$self->{use_size})
	{
		$mid = ($ask + $bid) / 2;
	}
	else
	{
		my $asksize = $intick->get_int("ASK_SIZE");
		my $bidsize = $intick->get_int("BID_SIZE");
		if($asksize == 0 && $bidsize == 0) 
		{
		$mid = 0;
		} else 
		{
		$mid = ($asksize * $ask + $bidsize * $bid) / ($asksize + $bidsize);	
		}
	}
	
	$outtick->set_value(0, $mid);
	
	return 1;
}

# Creator. Must be a nested package.

package my_mid::creator;

@ISA = ( "omdudf::GenericCreator" );

sub new {
	my $type = shift;
	bless {};
}

# Choose a nice name.
sub name {
	return "MY_MID";
}

sub create {
	my $self = shift;
	my $start_datetime = shift;
	my $end_datetime = shift;
	my $params = shift;
	
	$self->{use_size} = 0;
	
	for($i = 0; $i < $params->size(); ++$i)
	{
		$param = $params->get($i);
		
		if($param->get_name() eq "use_size_weight")
		{
			if($param->get_value() !~ /^\d$/)
			{ die "Value of 'use_size_weight' must be an integer\n"; }
		
			$self->{use_size} = int($param->get_value()) != '0';
			last;
		}		
	}
	
	if($i == $params->size())
	{
		die "Missing argument 'use_size_weight'\n";
	}	
	
	my $udf = new my_mid;
	$udf->{use_size} = $self->{use_size};
	return $udf;
}


sub appends_new_fields{
	return 1;
}

sub get_params {
	my $self = shift;
	my $param_collection = shift;
	
	$param_collection->push(new omd::EpParameterDescription("use_size_weight", "0", "adjust mid using bid/ask sizes"));

}

1;
