import onetick.core

class OMDConstInManyFields(onetick.core.PythonUDProcessorForAggrs):
	'''this UDEP outputs value 12.0 in the end of each aggregation bucket intreval.'''
	
	def __init__(self, func_param):
		onetick.core.PythonUDProcessorForAggrs.__init__(self);
	
	def describe_tick(self, desc):
		desc.add_field("RESULT", onetick.core.DataType.TYPE_DOUBLE)
		desc.add_field("RESULT1", onetick.core.DataType.TYPE_DOUBLE)
		desc.add_field("RESULT2", onetick.core.DataType.TYPE_DOUBLE)
		desc.add_field("RESULT3", onetick.core.DataType.TYPE_DOUBLE)
	
	def process_event(self, input_tick, timestamp, source_index):
		pass
	
	def finalize_calculations(self, output_tick, timestamp):
		output_tick.set_value("RESULT",12)
		
		output_tick.set_value("RESULT1",12.0)
		output_tick.set_value("RESULT2",12.0)
		output_tick.set_value("RESULT3",12.0)
	
	def reset(self):
		pass
	
	def process_tick_descriptor(self, tick_descriptor, source_index):
		pass
	

class OMDConstInManyFields_creator (onetick.core.PythonUDProcessorForAggrsCreator):
	
	def __init__(self):
		onetick.core.PythonUDProcessorForAggrsCreator.__init__(self)
	
	def create(self, start_datetime, end_datetime, func_params):
		return OMDConstInManyFields(func_params).__disown__()
	
 