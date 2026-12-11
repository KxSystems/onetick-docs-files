import onetick.core

class UDEPMyVwap_with_timeval (onetick.core.PythonUDProcessorForAggrs):
	
	class tick_struct_t :
		myvwap = 0.0
		volume = 0
		def __init__(self):
			self.myvwap = 0
			self.volume = 0
		
	tick_struct = tick_struct_t()
	volume = 0
	turnover = 0.0
	
	def __init__(self):
		onetick.core.PythonUDProcessorForAggrs.__init__(self);
		self.reset()
	
	def describe_tick(self, desc):
		desc.add_field("MYVWAP", onetick.core.DataType.TYPE_DOUBLE)
		desc.add_field("VOLUME", onetick.core.DataType.TYPE_INT32)
	
	def process_event_with_timeval(self, input_tick, timestamp, source_index):
		if ( type(timestamp) is not onetick.core.timeval_t):
			raise Exception("timestamp is not of timeval_t type")
		price = input_tick.get_double("PRICE")
		size = input_tick.get_int("SIZE")
		self.volume += size
		self.turnover += price * size
	
	def age_out_tick_with_timeval(self, tick, timestamp, source_index):
		if ( type(timestamp) is not onetick.core.timeval_t):
			raise Exception("timestamp is not of timeval_t type")
		price = tick.get_double("PRICE")
		size = tick.get_int("SIZE")
		self.volume -= size
		self.turnover -= price * size
	
	def process_tick_descriptor(self, tick_descriptor, source_index):
		pass
	
	def finalize_calculations_with_timeval(self, output_tick, timestamp):
		if ( type(timestamp) is not onetick.core.timeval_t):
			raise Exception("timestamp is not of timeval_t type")
		if self.volume == 0 :
			self.tick_struct.myvwap = 0
		else :
			self.tick_struct.myvwap = self.turnover / self.volume
		self.tick_struct.volume = self.volume
		output_tick.set_value(0, self.tick_struct.myvwap)
		output_tick.set_value(1, self.tick_struct.volume)
	
	def reset(self):
		self.turnover = 0
		self.volume = 0
	

class UDEPMyVwap_with_timeval_creator (onetick.core.PythonUDProcessorForAggrsCreator):
	
	def __init__(self):
		onetick.core.PythonUDProcessorForAggrsCreator.__init__(self)
	
	def create(self, start_datetime, end_datetime, func_params):
		return UDEPMyVwap_with_timeval().__disown__()
	
