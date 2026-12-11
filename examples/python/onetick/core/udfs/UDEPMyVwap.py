import onetick.core

class UDEPMyVwap (onetick.core.PythonUDProcessorForAggrs):
	
	class tick_struct_t :
		myvwap = 0.0
		volume = 0
		def __init__(self):
			self.myvwap = 0
			self.volume = 0
		
	tick_struct = tick_struct_t()
	volume = 0
	turnover = 0.0
	multiplier = 10.0
	
	def __init__(self, func_params):
		onetick.core.PythonUDProcessorForAggrs.__init__(self);
		self.reset()
		
		size = func_params.size()
		for i in range(0, size):
			func_param = func_params.get(i)
			if func_param.get_name() == "MULTIPLIER":
				self.multiplier = int(func_param.get_value())
			else :
				pass
	
	def describe_tick(self, desc):
		desc.add_field("MYVWAP", onetick.core.DataType.TYPE_DOUBLE)
		desc.add_field("VOLUME", onetick.core.DataType.TYPE_INT32)
	
	def process_event(self, input_tick, timestamp, source_index):
		price = input_tick.get_double("PRICE")
		size = input_tick.get_int("SIZE")
		self.volume += size
		self.turnover += price * size
	
	def age_out_tick(self, tick, timestamp, source_index):
		price = tick.get_double("PRICE")
		size = tick.get_int("SIZE")
		self.volume -= size
		self.turnover -= price * size
	
	def process_tick_descriptor(self, tick_descriptor, source_index):
		pass
	
	def finalize_calculations(self, output_tick, timestamp):
		if self.volume == 0 :
			self.tick_struct.myvwap = 0
		else :
			self.tick_struct.myvwap = self.turnover / self.volume
		self.tick_struct.volume = self.volume * self.multiplier
		self.tick_struct.myvwap = self.tick_struct.myvwap * self.multiplier
		output_tick.set_value(0, self.tick_struct.myvwap)
		output_tick.set_value(1, self.tick_struct.volume)
	
	def reset(self):
		self.turnover = 0
		self.volume = 0
	

class UDEPMyVwap_creator (onetick.core.PythonUDProcessorForAggrsCreator):
	
	def __init__(self):
		onetick.core.PythonUDProcessorForAggrsCreator.__init__(self)
		func_params = onetick.core.EpParameterDescriptions()
		func_params.push_back(onetick.core.EpParameterDescription("MULTIPLIER","10","" ));
		self.set_params(func_params)
	
	def create(self, start_datetime, end_datetime, func_params):
		return UDEPMyVwap(func_params).__disown__()
	
