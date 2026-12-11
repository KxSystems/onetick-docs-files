
import onetick.core

class UDEPPassthrough(onetick.core.PythonUDProcessorGeneric):
	'''this UDEP will act as a simple Passthrough'''
	def __init__(self):
		onetick.core.PythonUDProcessorGeneric.__init__(self);
	
	def describe_tick(self, desc):
		pass
	
	def process_event(self, input_tick, output_tick, timestamp, source_index):
		return True
	
	def process_tick_descriptor(self, tick_descriptor, source_index):
		pass
	
class UDEPPassthrough_creator (onetick.core.PythonUDProcessorGenericCreator):
	
	def __init__(self):
		'''Constructor of creator object. Parameters for UDF (if required) should be set here.'''
		onetick.core.PythonUDProcessorGenericCreator.__init__(self)
	
	def create(self, start_datetime, end_datetime, func_params):
		return UDEPPassthrough().__disown__()
	
	def appends_new_fields(self):
		return True
	
