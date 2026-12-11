'''
      python_mid.py

 This example illustrates generic UDF.
 Adds to the stream of quote ticks a numeric attribute named "MID" 
 whose value for each tick is equal to:
 1. MID = (BID_PRICE+ASK+PRICE)/2 if parameter use_size_weight = 0
 2. MID = (BID_PRICE*BID_SIZE + ASK_PRICE*ASK_SIZE)/(BID_SIZE+ASK_SIZE) if parameter use_size_weight = 1

'''

import onetick.core

class python_mid (onetick.core.PythonUDProcessorGeneric):
	'''
	The UDF itself should have the same name as udf module
	It derives from a UDF base class.
	'''
	size_weight = False
	
	def __init__(self, s):
		onetick.core.PythonUDProcessorGeneric.__init__(self);
		self.size_weight = s
	
	def describe_tick(self, desc):
		'''
		Method that must be implemented to report the structure of the tick output by this user-defined event processor.
		In this case is empty, no changes in tick descriptor.
		'''
		desc.add_field("mid", onetick.core.DataType.TYPE_DOUBLE)
	
	def process_tick_descriptor(self, tick_descriptor, source_index):
		'''Method for processing a tick descriptor.'''
		pass
	
	def process_event(self, input_tick, output_tick, timestamp, source_index) :
		'''
		Method for processing a tick.
		If this method returns true, output_tick will be propagated to the parent and sinks of this user-defined event processor.
		'''
		a = input_tick.get_double("ASK_PRICE")
		b = input_tick.get_double("BID_PRICE")
		
		if self.size_weight == True:
			asize = input_tick.get_int("ASK_SIZE")
			bsize = input_tick.get_int("BID_SIZE")
			
			output_tick.set_value(0, (b * bsize + a * asize) / (bsize + asize))
		else :
			output_tick.set_value(0, (b + a) / 2)
		
		return True
	
	def process_error(self, error_code, error_msg, source_index):
		raise RuntimeError("Error in java_mid UDF: " + str(error_msg))
	
	def done(self, output_tick):
		return False
	
	def done (self, output_tick, timestamp):
		return False

class python_mid_creator (onetick.core.PythonUDProcessorGenericCreator):
	'''To implement a UDF in Python, a class derived from a Python 
	UDF creator base class should be defined with a '_creator' extention to module name'''
	
	def create(self, start_datetime, end_datetime, func_params):
		use_sizes = False
		
		for i in range(0, func_params.size()):
			param = func_params.get(i);
			if param.get_name() == "use_size_weight" :
				value = param.get_value()
				try:
					intvalue = int(value)
					use_sizes = intvalue != 0
				except Exception as err:
					raise RuntimeException("Error in python_mid UDF: use_size_weight argument should take an integer 0/1 argument")
				break
			
		# IMPORTANT NOTE. Calling __disown__() is necessary here. Otherwise python will delete the object 
		#  and this will lead to a crash when used in C code.
		return python_mid(use_sizes).__disown__()
	
	def appends_new_fields(self):
		'''
		If true, tick_describe method of created event processors specifies fields that must be appended
		to the fields of their input ticks to form an output tick.
		'''
		
		return True
	
	def __init__(self):
		'''Constructor of creator object. Parameters for UDF (if required) should be set here.'''
		onetick.core.PythonUDProcessorGenericCreator.__init__(self)
		c = onetick.core.EpParameterDescriptions()
		c.push_back(onetick.core.EpParameterDescription("use_size_weight", "0", "use sizes in calculating mid"))
		self.set_params(c)
	
