use omdudf;

package UDEPOBSnapshot;

@ISA = ( 'omdudf::OBAggrProcessor' );

sub new {
	my $this = {};
	bless $this;
	return $this;
}

sub describe_tick {	
	my ($self, $desc) = (shift, shift);
	$desc->add_field("PRICE", ${omd::DataType::TYPE_DOUBLE});
	$desc->add_field("SIZE", ${omd::DataType::TYPE_INT64});
	$desc->add_field("UPDATE_DATETIME", ${omd::DataType::TYPE_TIME_NSEC64});
	$desc->add_field("LAST_REPORTED_SIZE", ${omd::DataType::TYPE_INT64});
	$desc->add_field("LEVEL", ${omd::DataType::TYPE_INT16});
	$desc->add_field("SIDE", ${omd::DataType::TYPE_INT8});
}

sub set_symbol_name {
	my ($self, $symbol) = (shift, shift);
	reset();	
}

sub finalize_calculations {
	my ($self, $output_tick, $timestamp) = (shift, shift, shift);
	
	$self->{sell_book_it} = $self->get_sell_iterator_begin();
	$self->{sell_book_it_end} = $self->get_sell_iterator_end();
	$self->{buy_book_it} = $self->get_buy_iterator_begin();
	$self->{buy_book_it_end} = $self->get_buy_iterator_end();
	
	$self->{last_price} = 0.0;
	$self->{book_level} = 0;

	my $timestamp_tmp = $timestamp;
	if ($self->{sell_book_it}->nequal($self->{sell_book_it_end}))
	{
		$self->{current_book_side} = 1;
		$self->propagate_additional_event($output_tick, $timestamp_tmp);
		$self->set_num_additional_events_to_output($self->get_num_levels(1) - 1 + $self->get_num_levels(0));
	}
	else
	{
		$self->{current_book_side} = 0;
		if ($self->{buy_book_it}->nequal($self->{buy_book_it_end}))
		{
			$self->propagate_additional_event($output_tick, $timestamp_tmp);
			$self->set_num_additional_events_to_output($self->get_num_levels(0)-1);
		}
		else
		{
			$self->do_not_propagate_current_output_tick();
		}
	}
}

sub reset {
	my $self = shift;
	
	$self->{'book_level'} = 0;
}


sub process_tick_descriptor {
	my ($self, $desc) = (shift, shift);
	
	my $is_aggregated_book_flag = $self->is_aggregated_book();
	if ($is_aggregated_book_flag == 0)
	{
		my $dont_compress_flag = 1;
		my $num_fields = $desc->get_num_of_fields();

		$desc->add_field("LEVEL", ${omd::DataType::TYPE_INT16}, $dont_compress_flag);
		$self->{level_field_id} = $num_fields;
		$desc->add_field("UPDATE_TIME", ${omd::DataType::TYPE_TIME_NSEC64}, $dont_compress_flag);
		$self->{update_time_field_id} = $num_fields + 1;

		$self->change_output_tick_descriptor($desc);
	}
}


sub propagate_additional_event  {
	my ($self, $output_tick, $timestamp) = (shift, shift, shift);
	if ($self->{current_book_side} == 1)
	{
		if ($self->{last_price} != $self->{sell_book_it}->get_price())
		{
			$self->{book_level}++;
			$self->{last_price} = $self->{sell_book_it}->get_price();
		}
		$self->propagate_book_entry($output_tick,$self->is_aggregated_book(),$self->{current_book_side},$self->{sell_book_it});
		$self->{sell_book_it}->next();
		if ($self->{sell_book_it}->equal($self->{sell_book_it_end}))
		{
			$self->{current_book_side} = 0;
			$self->{book_level} = 0;
		}
	}
	else
	{
		if ($self->{last_price} != $self->{buy_book_it}->get_price())
		{
			$self->{book_level}++;
			$self->{last_price} = $self->{buy_book_it}->get_price();
		}
		$self->propagate_book_entry($output_tick,$self->is_aggregated_book(),$self->{current_book_side},$self->{buy_book_it});
		$self->{buy_book_it}->next();
	}
}

sub propagate_book_entry {
	my ($self, $output_tick, $is_aggregated_book_flag, $buy_sell_flag, $it) = (shift, shift, shift, shift, shift);
	if ($is_aggregated_book_flag == 1)
	{
		$output_tick->set_value(0, $it->get_price());
		$output_tick->set_value(1,$it->get_aggregated_info()->get_size());
		$output_tick->set_nsectime(2,$it->get_aggregated_info()->get_update_datetime_nsec());
		$output_tick->set_value(3,$it->get_aggregated_info()->get_last_reported_size());
		$output_tick->set_value(4,$self->{book_level});
		if($buy_sell_flag == 1)
		{
			$output_tick->set_value(5, 1);
		}
		else
		{
			$output_tick->set_value(5, 0);
		}
	}
	else
	{
		my $tick=$it->get_tick();
		$output_tick->copy_values($tick);
		# for non aggregated books we have added 2 fields
		$output_tick->set_value($self->{level_field_id},$self->{book_level});
		$output_tick->set_nsectime($self->{update_time_field_id},$it->get_aggregated_info()->get_update_datetime_nsec());
	}
}

package UDEPOBSnapshot::creator;

@ISA = ( 'omdudf::OBAggrCreator');

sub new {
	my $type = shift;
	bless {};
}

# Choose a nice name.
sub name {
	return "UDEPOBSnapshot";
}

sub is_aggr {
	return 1;
}

sub create {
	my $self = shift;
	my ($st, $end) = (shift, shift);
	my $params = shift;

	return new UDEPOBSnapshot;
}

sub detailed_book_needed
{
	return 0;
}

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
	
	$param_collection->push(new omd::EpParameterDescription("IS_RUNNING_AGGR", "false", ""));
	$param_collection->push(new omd::EpParameterDescription("GROUP_BY", "", ""));
	$param_collection->push(new omd::EpParameterDescription("SHOW_FULL_DETAIL", "false", ""));
}

1;