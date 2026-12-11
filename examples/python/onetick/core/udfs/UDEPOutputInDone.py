import onetick.core

class UDEPOutputInDone (onetick.core.PythonUDProcessorGeneric):
	'''
	this UDEP store all ticks in TickCollection and output them in done. 
	'''
	tick_collection = onetick.core.TickCollection()
	
	def __init__(self):
		onetick.core.PythonUDProcessorGeneric.__init__(self);
	
	def describe_tick(self, desc):
		pass
	
	def process_tick_descriptor(self, tick_descriptor, source_index):
	        self.tick_collection.add_tick_descriptor(tick_descriptor)
	        self.change_output_tick_descriptor(tick_descriptor)
	
	def process_event(self, input_tick, output_tick, timestamp, source_index):
		self.tick_collection.add_tick(input_tick, timestamp)
		return False
	
	def done(self, output_tick, timestamp):
		self.set_num_additional_events_to_output(self.tick_collection.size());
		return False
	
	def propagate_additional_event_with_timeval(self, output_tick, timestamp):
		iterator = self.tick_collection.iterator()
		if iterator.hasNext():
			collection_tick=iterator.next()
			output_tick.copy_values(collection_tick);
			timestamp.set_timeval(collection_tick.get_time());
			self.tick_collection.pop_front();
	
class UDEPOutputInDone_creator (onetick.core.PythonUDProcessorGenericCreator):
	
	def __init__(self):
		onetick.core.PythonUDProcessorGenericCreator.__init__(self)
	
	def create(self, start_datetime, end_datetime, func_params):
		return UDEPOutputInDone().__disown__()

	def appends_new_fields(self):
		return False

	
