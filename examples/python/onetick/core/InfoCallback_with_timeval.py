from __future__ import print_function
import datetime
import onetick.core
import ExampleUtil

'''
User defined callback that just prints out the input data.
'''

class InfoCallback (onetick.core.PythonOutputCallback):
	'''User defined callback that just prints out the input data.'''
	symbol = None
	label = None
	timezone = None
	
	def __init__(self, tz):
		self.timezone = tz
		onetick.core.PythonOutputCallback.__init__(self)
	
	#------------------------------------------------------------
	# Overriden methods.
	#------------------------------------------------------------
	
	def replicate(self):
		'''Create a new instance of a callback object'''
		
		cb = InfoCallback(self.timezone)
		cb.symbol = self.symbol
		cb.label = self.label
		
		# Important: You need to call __disown__() here to avoid object be deleted by python,
		# the onetick.core library will take care to delete this object.
		return cb.__disown__()
		
	
	def process_callback_label(self, callback_label):
		'''Assign label to this callback object'''
		print(" Processing callback label ", callback_label)
		self.label = callback_label
	
	def process_symbol_name(self, symbol_name):
		'''Report name of security which ticks are processed '''
		print(" Processing symbol name ", symbol_name)
		self.symbol = symbol_name
	
	def process_symbol_group_name(self, symbol_group_name):
		'''Report a named group of securities, i.e. portfolio '''
		print(" Processing symbol group name ", symbol_group_name)
	
	def process_tick_type(self, tick_type):
		'''Report a tick type of the security ticks which are processed '''
		print(" Processing tick_type ", tick_type.get_tick_type_spec())
	
	def process_tick_descriptor(self, tick_descriptor):
		'''Process tick descriptor'''
		print(" Processing tick descriptor")
		for i in range(0, tick_descriptor.get_num_of_fields()):
			field = tick_descriptor.get_field(i)
			print("   " + str(field.get_name()) + " type: " + str(field.get_type()) + " size: " + str(field.get_size()))
		
	def process_event_with_timeval(self, tick, time):
		'''Process tick.'''
#		dt = ExampleUtil.Date2YYYMMDDhhmmss(time, self.timezone)
#		print(" Processing tick: "+ dt + " " + str(self.label) + " " + str(self.symbol))
		print(" Processing tick: ", time.secs() , ":", time.usecs(), ":", time.psecs(), " " + str(self.label) + " " + str(self.symbol))
#		print(" time: ", time.secs() , ":", time.usecs(), ":", time.psecs())
		for i in range(0, tick.get_num_of_fields()):
			type = tick.get_type(i)
			if (type == onetick.core.DataType.TYPE_INT8) or (type == onetick.core.DataType.TYPE_INT16) or (type == onetick.core.DataType.TYPE_INT32) or (type == onetick.core.DataType.TYPE_UINT32) or (type == onetick.core.DataType.TYPE_TIME32):
				print(tick.get_int(i), " "),
			elif type == onetick.core.DataType.TYPE_INT64:
				print(tick.get_int64(i), " "),
			elif type == onetick.core.DataType.TYPE_STRING:
				print(tick.get_string(i), " "),
			elif (type == onetick.core.DataType.TYPE_FLOAT) or (type == onetick.core.DataType.TYPE_DOUBLE) :
				print(tick.get_double(i),  " "),
			elif (type == onetick.core.DataType.TYPE_TIME_MSEC64) or (type == onetick.core.DataType.TYPE_TIME_NSEC64):
				msec64 = tick.get_int64(i);
				sec = msec64 //1000;
				msec = msec64 % 1000;
				t = ExampleUtil.Timestamp2YYYMMDDhhmmss(sec,msec,self.timezone);
				print (t, " " ),
			else : 
				print(tick.field_as_string(i) + " "),
		print("")
	
	def process_sorting_order(self, sorted_by_time_flag):
		'''Process sorting order '''
		print(" Processing sorting order: sorted_by_time flag is ")
		if 1 == sorted_by_time_flag :
			print("not "),
		print("set")
	
	def process_data_quality_change_with_timeval(self, symbol_name, data_quality, time):
		'''Report data quality changes'''
		print(" Processing data_quality_change: symbol: " + str(symbol_name) + " data quality type: "),
		print(data_quality),
		print(" time: ", time.secs() , ":", time.usecs(), ":", time.psecs())
	
	def done(self):
		'''Called after all the ticks were submitted'''
		print("Done " + str(self.symbol))
	
	def process_error(self, error_code, error_msg):
		'''Error processing'''
		print("Processing error: ", error_msg)
	

