
import onetick.core

class OMDTRD_AND_CLOSE_PRICE(onetick.core.PythonUDProcessorGeneric):
	'''this UDEP will print closing price, reported as a symbol parameter, next to the trade price, for ticks of type TRD.'''
	
	closing_price = -1.0
	trade_price = -1.0
	
	price_index = -1
	trd_index = -1
	
	def __init__(self):
		onetick.core.PythonUDProcessorGeneric.__init__(self);
		self.closing_price = -1.0
		self.trade_price = -1.0
		
		self.price_index = -1
		self.trd_index = -1
	
	def describe_tick(self, desc):
		desc.add_field("CLOSING_PRICE", onetick.core.DataType.TYPE_DOUBLE)
		desc.add_field("TRADE_PRICE", onetick.core.DataType.TYPE_DOUBLE)
	
	def process_symbol_parameters(self, symbol_params, source_index):
		
		size = symbol_params.size()
		for i in range(0, size):
			symbol_param = symbol_params.get_name_value_pair(i)
			if symbol_param.get_name() == "CLOSE":
				self.closing_price = float(symbol_param.get_value())
	
	def process_event(self, input_tick, output_tick, timestamp, source_index):
		if source_index == self.trd_index:
			output_tick.set_value(0, self.closing_price)
			self.trade_price = input_tick.get_double(self.price_index)
			output_tick.set_value(1,self.trade_price)
		return True
	
	def process_tick_descriptor(self, tick_descriptor, source_index):
		if source_index != self.trd_index:
			return
		if self.closing_price == -1:
			raise RuntimeError("Error in OMD::TRD_AND_CLOSE_PRICE: symbol parameters did not contain parameter CLOSE")
		
		num_fields = tick_descriptor.get_num_of_fields()
		for i in range(0, num_fields):
			field = tick_descriptor.get_field(i)
			if field.get_name() == "PRICE" :
				self.price_index=i
		
		if self.price_index < 0:
			raise RuntimeError("Error in OMD::TRD_AND_CLOSE_PRICE: attribute PRICE was not found in tick descriptor")
		
		if self.trd_index < 0:
			raise RujntimeError("Error in OMD::TRD_AND_CLOSE_PRICE: none of the sources has type TRD")
		
	
	def process_source_tick_type(self, tick_type, source_order):
		if tick_type.get_tick_type().upper() == "TRD":
			self.trd_index = source_order
		
	
class OMDTRD_AND_CLOSE_PRICE_creator(onetick.core.PythonUDProcessorGenericCreator):
	'''Constructor of creator object. Parameters for UDF (if required) should be set here.'''
	def __init__(self):
		onetick.core.PythonUDProcessorGenericCreator.__init__(self)
	
	def create(self, start_datetime, end_datetime, func_params):
		return OMDTRD_AND_CLOSE_PRICE().__disown__()
	
	def appends_new_fields(self):
		return False
