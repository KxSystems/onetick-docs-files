import onetick.core

class UDEPTrdGTMidFilter_with_timeval (onetick.core.PythonUDProcessorFilter):
	'''This filter outputs trades that are greater than the latest mid quote.'''
	trd_index = 0
	quote_index = 0
	ask_price_index = 0
	bid_price_index = 0
	price_index = 0
	current_mid_price = 0.0
	
	def __init__(self):
		onetick.core.PythonUDProcessorFilter.__init__(self)
		self.trd_index = 0
		self.quote_index = 1
		self.ask_price_index = -1
		self.bid_price_index = -1
		self.price_index = -1
		self.current_mid_price = -1.0
	
	def should_propagate_ticks(self, source_index):
		return source_index == self.trd_index
	
	def process_tick_descriptor(self, tick_descriptor, source_index):
		num_fields = tick_descriptor.get_num_of_fields()
		for i in range(0, num_fields):
			field = tick_descriptor.get_field(i)
			if field.get_name() == "ASK_PRICE":
				self.ask_price_index = i
			elif field.get_name() == "BID_PRICE":
				self.bid_price_index = i
			elif field.get_name() == "PRICE":
				self.price_index = i
	
	def tick_matches_with_timeval(self, input_tick, timestamp, source_index):
		if ( type(timestamp) is not onetick.core.timeval_t):
			raise Exception("timestamp is not of timeval_t type")
		if source_index == self.trd_index : 
			price = input_tick.get_double(self.price_index)
			if price <= self.current_mid_price:
				return False
			else:
				return True
		elif source_index == self.quote_index:
			ask_price = input_tick.get_double(self.ask_price_index)
			bid_price = input_tick.get_double(self.bid_price_index)
			self.current_mid_price = (ask_price + bid_price)/2;
			return False
		
		return False
	
	def set_source_order_for_source_name(self, source_name, source_order):
		if source_name == "TRD":
			self.trd_index = source_order
		elif source_name == "QTE":
			self.quote_index = source_order
	
	
class UDEPTrdGTMidFilter_with_timeval_creator (onetick.core.PythonUDProcessorFilterCreator):
	
	def __init__(self):
		onetick.core.PythonUDProcessorFilterCreator.__init__(self)
	
	def create(self, start_datetime, end_datetime, func_params):
		return UDEPTrdGTMidFilter_with_timeval().__disown__()
	
	def get_expected_tick_types(self, tick_types):
		tick_types.push_back("TRD")
		tick_types.push_back("QTE")
	
