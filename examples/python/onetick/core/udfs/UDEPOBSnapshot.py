import onetick.core

class UDEPOBSnapshot (onetick.core.PythonUDProcessorForOBAggrs):
	
	def __init__(self, func_params):
		onetick.core.PythonUDProcessorForOBAggrs.__init__(self);
		self.reset()
	
	def describe_tick(self, desc):
		desc.add_field("PRICE", onetick.core.DataType.TYPE_DOUBLE)
		desc.add_field("SIZE", onetick.core.DataType.TYPE_INT64)
		desc.add_field("UPDATE_DATETIME", onetick.core.DataType.TYPE_TIME_NSEC64)
		desc.add_field("LAST_REPORTED_SIZE", onetick.core.DataType.TYPE_INT64)
		desc.add_field("LEVEL", onetick.core.DataType.TYPE_INT16)
		desc.add_field("SIDE", onetick.core.DataType.TYPE_INT8)
	
	def process_tick_descriptor(self, tick_descriptor, source_index):
		is_aggregated_book_flag = self.is_aggregated_book()
		if is_aggregated_book_flag == False :
			dont_compress_flag = True
			num_fields = tick_descriptor.get_num_of_fields()

			tick_descriptor.add_field("LEVEL", onetick.core.DataType.TYPE_INT16, dont_compress_flag)
			self.level_field_id = num_fields
			tick_descriptor.add_field("UPDATE_TIME", onetick.core.DataType.TYPE_TIME_NSEC64, dont_compress_flag)
			self.update_time_field_id = num_fields + 1

			self.change_output_tick_descriptor(tick_descriptor)
	
	def finalize_calculations(self, output_tick, timestamp):
		self.sell_book_it = self.get_sell_iterator_begin()
		self.sell_book_it_end = self.get_sell_iterator_end()
		self.buy_book_it = self.get_buy_iterator_begin()
		self.buy_book_it_end = self.get_buy_iterator_end()

		self.last_price = 0.0
		self.book_level = 0

		timestamp_tmp = timestamp
		if self.sell_book_it.nequal(self.sell_book_it_end) :
			self.current_book_side = True
			self.propagate_additional_event(output_tick, timestamp_tmp)
			self.set_num_additional_events_to_output(self.get_num_levels(True) - 1 + self.get_num_levels(False))
		else :
			self.current_book_side = False
			if self.buy_book_it.nequal(self.buy_book_it_end) :
				self.propagate_additional_event(output_tick, timestamp_tmp)
				self.set_num_additional_events_to_output(self.get_num_levels(False)-1)
			else :
				self.do_not_propagate_current_output_tick()
	
	def propagate_additional_event(self, output_tick, timestamp):
		if self.current_book_side == True :
			if self.last_price != self.sell_book_it.get_price() :
				self.book_level += 1
				self.last_price = self.sell_book_it.get_price()
				
			self.propagate_book_entry(output_tick,self.is_aggregated_book(),self.current_book_side,self.sell_book_it)
			self.sell_book_it.next()
			
			if self.sell_book_it.equal(self.sell_book_it_end) :
				self.current_book_side = False
				self.book_level = 0
		else :
			if self.last_price != self.buy_book_it.get_price() :
				self.book_level += 1
				self.last_price = self.buy_book_it.get_price()
			self.propagate_book_entry(output_tick,self.is_aggregated_book(),self.current_book_side,self.buy_book_it)
			self.buy_book_it.next()
	
	def propagate_book_entry(self, output_tick, is_aggregated_book_flag, buy_sell_flag, it):
		if is_aggregated_book_flag == True :
			output_tick.set_value(0,it.get_price())
			output_tick.set_value(1,it.get_aggregated_info().get_size())
			output_tick.set_nsectime(2,it.get_aggregated_info().get_update_datetime_nsec())
			output_tick.set_value(3,it.get_aggregated_info().get_last_reported_size())
			output_tick.set_value(4,self.book_level)
			if buy_sell_flag == True :
				output_tick.set_value(5, 1)
			else :
				output_tick.set_value(5, 0)
		else:
			tick = it.get_tick()
			output_tick.copy_values(tick)
			# for non aggregated books we have added 2 fields
			output_tick.set_value(self.level_field_id,self.book_level)
			output_tick.set_nsectime(self.update_time_field_id,it.get_aggregated_info().get_update_datetime_nsec())
	
	def reset(self):
		self.book_level = 0
	

class UDEPOBSnapshot_creator (onetick.core.PythonUDProcessorForOBAggrsCreator):
	
	def __init__(self):
		onetick.core.PythonUDProcessorForOBAggrsCreator.__init__(self)
		func_params = onetick.core.EpParameterDescriptions()
		func_params.push_back(onetick.core.EpParameterDescription("IS_RUNNING_AGGR","false","" ));
		func_params.push_back(onetick.core.EpParameterDescription("GROUP_BY", "", ""));
		func_params.push_back(onetick.core.EpParameterDescription("SHOW_FULL_DETAIL", "false", ""));
		self.set_params(func_params)
	
	def create(self, start_datetime, end_datetime, func_params):
		return UDEPOBSnapshot(func_params).__disown__()
		
	def detailed_book_needed(self):
		return False;

	
