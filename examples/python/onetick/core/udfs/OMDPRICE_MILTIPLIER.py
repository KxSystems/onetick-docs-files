
import onetick.core

class OMDPRICE_MILTIPLIER (onetick.core.PythonUDProcessorGeneric):
	'''this UDEP will output the tick that is identical to the input tick, except price field will be modified.'''
	
	multiplier = 0.0
	price_index = 0
	
	def __init__(self, func_params):
		onetick.core.PythonUDProcessorGeneric.__init__(self)
		self.multiplier = 1
		self.price_index = -1
		
		size = func_params.size()
		for i in range(0, size):
			func_param = func_params.get(i)
			if func_param.get_name() == "Multiplier":
				self.multiplier = int(func_param.get_value())
			else :
				pass
				#self.process_event_processor_parameter(func_param.get_name(),func_param.get_value())
	
	def describe_tick(self, desc):
		pass
	
	def process_event(self, input_tick, output_tick, timestamp, source_index):
		output_tick.copy_values(input_tick)
		price = input_tick.get_double(self.price_index)
		output_tick.set_value(self.price_index, self.multiplier * price)
		return True
	
	def process_tick_descriptor(self, tick_descriptor, source_index):
		num_fields = tick_descriptor.get_num_of_fields()
		for i in range(0, num_fields):
			field = tick_descriptor.get_field(i)
			if field.get_name().upper() == "PRICE":
				self.price_index = i
				break
		
		if self.price_index == -1:
			raise RuntimeError("Error in OMD::PRICE_MULTIPLIER :PRICE attribute not found in input ticks")
		
		self.change_output_tick_descriptor(tick_descriptor)
	

class OMDPRICE_MILTIPLIER_creator(onetick.core.PythonUDProcessorGenericCreator):
	def __init__(self):
		'''Constructor of creator object. Parameters for UDF (if required) should be set here.'''
		onetick.core.PythonUDProcessorGenericCreator.__init__(self)
		
		func_params = onetick.core.EpParameterDescriptions()
		func_params.push_back(onetick.core.EpParameterDescription("Multiplier","1","" ));
		
		self.set_params(func_params)
	
	def create(self, start_datetime, end_datetime, func_params):
		return OMDPRICE_MILTIPLIER(func_params).__disown__()
	
	def appends_new_fields(self):
		return False
