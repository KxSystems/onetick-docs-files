import onetick.core

class UDEPOutput12 (onetick.core.PythonUDProcessorForAggrs):
	'''
	this UDEP outputs value 12.0 in the end of each aggregation bucket intreval. After all buckets, 
	it outputs 5 ticks with value 11.0. The latter is demonstrate seldom needed capability of aggregation UDFs 
	to output ticks after all buckets have been processed
	'''
	def __init__(self):
		onetick.core.PythonUDProcessorForAggrs.__init__(self);
	
	def describe_tick(self, desc):
		desc.add_field("RESULT", onetick.core.DataType.TYPE_INT32)
	
	def process_event(self, input_tick, timestamp, source_index):
		pass
	
	def finalize_calculations(self, output_tick, timestamp):
		output_tick.set_value("RESULT",12.00)
	
	def reset(self):
		pass
	
	def process_tick_descriptor(self, tick_descriptor, source_index):
		pass
	
	def done(self):
		self.set_num_additional_events_to_output(5);
	
	def propagate_additional_event(self, output_tick, timestamp):
		output_tick.set_value("RESULT",11.00)
	

class UDEPOutput12_creator (onetick.core.PythonUDProcessorForAggrsCreator):
	
	def __init__(self):
		onetick.core.PythonUDProcessorForAggrsCreator.__init__(self)
	
	def create(self, start_datetime, end_datetime, func_params):
		return UDEPOutput12().__disown__()
	
