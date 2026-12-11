import onetick.core

class UDEPEachNthRow_with_timeval(onetick.core.PythonUDProcessorGeneric):
	'''this UDEP will output 3 ticks for every Nth tick'''
	class tick_struct_t :
		double_value = 0.0
		string_value = ""
		price = 0.0
		def __init__(self):
			self.double_value = 300.00
			self.price = 0
			self.string_value = "AAAA"
	
	tick_struct = tick_struct_t()
	each_N = 0
	counter = 0
	
	def __init__(self, func_params):
		onetick.core.PythonUDProcessorGeneric.__init__(self);
		self.each_N = 1
		self.counter = 0
		
		size = func_params.size()
		for i in range(0, size):
			func_param = func_params.get(i)
			if func_param.get_name() == "Each Nth tick":
				self.each_N = int(func_param.get_value())
			else :
				pass
				#self.process_event_processor_parameter(func_param.get_name(),func_param.get_value())
	
	def describe_tick(self, desc):
		desc.add_field("DOUBLE_VALUE", onetick.core.DataType.TYPE_DOUBLE)
		desc.add_string_field("STRING_VALUE", 4)
		desc.add_field("PRICE", onetick.core.DataType.TYPE_DOUBLE)
	
	def process_event_with_timeval(self, input_tick, output_tick, timestamp, source_index):
		if ( type(timestamp) is not onetick.core.timeval_t):
			raise Exception("timestamp is not of timeval_t type")
		self.tick_struct.double_value -= 0.01
		output_tick.set_value(0, self.tick_struct.double_value)
		num_written_bytes = output_tick.set_string(1, str(self.tick_struct.string_value))
		self.tick_struct.price = self.tick_struct.double_value
		output_tick.set_value("PRICE",self.tick_struct.price)
		self.counter += 1
		propagate_flag = (self.counter % self.each_N == 0)
		if propagate_flag == True:
			self.set_num_additional_events_to_output(2)
		
		return propagate_flag
	
	def propagate_additional_event_with_timeval(self, output_tick, timestamp):
		if ( type(timestamp) is not onetick.core.timeval_t):
			raise Exception("timestamp is not of timeval_t type")
		self.tick_struct.double_value = 20
		output_tick.set_value(0, self.tick_struct.double_value)
		num_written_bytes = output_tick.set_string(1, self.tick_struct.string_value)
		output_tick.set_value("PRICE", self.tick_struct.price);
		timestamp.usecs(456789)
	
	def process_tick_descriptor(self, tick_descriptor, source_index):
		pass
	
	def done_with_timeval(self, output_tick, timestamp):
		if ( type(timestamp) is not onetick.core.timeval_t):
			raise Exception("timestamp is not of timeval_t type")
		return False
	

class UDEPEachNthRow_with_timeval_creator(onetick.core.PythonUDProcessorGenericCreator):
	'''Constructor of creator object. Parameters for UDF (if required) should be set here.'''
	def __init__(self):
		'''Constructor of creator object. Parameters for UDF (if required) should be set here.'''
		onetick.core.PythonUDProcessorGenericCreator.__init__(self)
		
		func_params = onetick.core.EpParameterDescriptions()
		func_params.push_back(onetick.core.EpParameterDescription("Each Nth tick","1","Propagate each Nth tick" ));
		func_params.push_back(onetick.core.EpParameterDescription("RENAME_FIELDS","","renaming output fields in the format: old_name1=new_name1,old_name2=new_name2,..." ))
		
		self.set_params(func_params)
	
	def create(self, start_datetime, end_datetime, func_params):
		return UDEPEachNthRow_with_timeval(func_params).__disown__()
	
	def appends_new_fields(self):
		return True


