from __future__ import print_function
import onetick.core
import sys
import datetime
import ExampleUtil

class QueryWithCursor_example:
	queue_size = 5000010;
	otq_query = "";
	
	int_field_index=0;
	string_field_index=0;
	double_field_index=0;
	msec_field_index=0;

	def test(self, otq_query, queue_size):
		conn = onetick.core.Connection()
		conn.connect("REMOTE")
		
		print("Running the query: " + str(self.otq_query) + "\n")

		query = onetick.core.OtqQuery(otq_query);

		#create QueryWithCursor object
		query_with_cursor = onetick.core.QueryWithCursor(queue_size)
		query_with_cursor.process_otq_file(query, conn)

		#get QueryCollectionCursor object
		collection_cursor = query_with_cursor.get_cursor()

		#QueryCollectionCursor.EventParameters class contains output parameters of fetch_event() call: event_type and timeout_flag
		event_parameters = onetick.core.QueryCollectionCursor.EventParameters()
		
		#QueryCollectionCursor.TickParameters class contains output parameters of get_current_tick() call: symbol_name and timestamp
		tick_parameters = onetick.core.QueryCollectionCursor.TickParameters()

		timeout_interval = 20000 #milliseconds
		#set timeout interval for fetch_event() call
		collection_cursor.set_timeout_interval(timeout_interval)

		num_ticks = 0

		while ( True == collection_cursor.fetch_event(event_parameters)):
			event_type = event_parameters.get_event_type();

			if ( event_type == onetick.core.QueryCollectionCursor.EVENT_TYPE_TICK ):
				#get Tick object
				tick = collection_cursor.get_current_tick(tick_parameters);

				#any of the methods bellow can be used to obtain timestamp of the tick in desired format
				nano_sec = tick_parameters.get_nanos();		#for getting timestamp as long value
#				time = tick_parameters.get_datetime();		#for getting timestamp as datetime.datetime value
#				time = tick_parameters.get_timeval();		#for getting timestamp as onetick.core.timeval_t value

				print("Tick number: " + str(num_ticks) + "; timestamp(nanosec): " + str(nano_sec))

				int_val = tick.get_int(self.int_field_index)
				print("\tField " + str(self.int_field_index) + ": " + str(int_val))

				str_val = tick.get_string(self.string_field_index)
				print("\tField " + str(self.string_field_index) + ": " + str_val)

				double_val = tick.get_double(self.double_field_index)
				print("\tField " + str(self.double_field_index) + ": " + str(double_val))

				long_val = tick.get_int64(self.msec_field_index)
				print("\tField " + str(self.msec_field_index) + ": " + str(long_val))

				num_ticks += 1;

			elif ( event_type == onetick.core.QueryCollectionCursor.EVENT_TYPE_SCHEMA_CHANGE ):
				num_fields = collection_cursor.get_num_of_fields()
				print ("New tick schema:")
				for i in range(0, num_fields):
					tick_field = collection_cursor.get_field(i)
					field_type = tick_field.get_type()
					print("\tField " + str(i) + ":\tName: " + tick_field.get_name() + ";\tType: " + str(field_type))

					if (field_type == onetick.core.DataType.TYPE_INT32):
						self.int_field_index = i;
					if (field_type == onetick.core.DataType.TYPE_STRING):
						self.string_field_index = i;
					if (field_type == onetick.core.DataType.TYPE_DOUBLE):
						self.double_field_index = i;
					if (field_type == onetick.core.DataType.TYPE_TIME_MSEC64):
						self.msec_field_index = i;
				
			elif ( event_type == onetick.core.QueryCollectionCursor.EVENT_TYPE_DONE ):
				symbol_name = collection_cursor.get_current_done_symbol();	
				print("Done processing for symbol: " + symbol_name)

			elif ( event_type == onetick.core.QueryCollectionCursor.EVENT_TYPE_DATA_QAULITY_CHANGE ):
				#get DataQualityChange object
				data_quality_change = collection_cursor.get_current_data_quality_change()
				symbol_name = data_quality_change.get_symbol_name()
				print("Data quality change event happened for symbol: " + symbol_name)

			elif ( event_type == onetick.core.QueryCollectionCursor.EVENT_TYPE_ERROR ):
				#get QueryWithCursorError object
				error = collection_cursor.get_current_error()
				print("Error: " + error.get_error_message() + "; for symbol: " + error.get_symbol_name() )
		#end of while loop

		if ( True ==  event_parameters.is_timeout()):
			raise Exception("Query time out.")
		
		query_completion_status = collection_cursor.get_query_completion_status()
		
		if ( 0 != query_completion_status.get_error_code() ):
			raise Exception("Query returned error. Error code " + str(query_completion_status.get_error_code()) + ", error message: " + query_completion_status.get_error_message() )
	#end of test() function

	def processOptions(self, options):
		if options.getParam("help", False) >= 0:
			raise onetick.core.OneTickException("The following parameter should be provided:\n\otq_query")

		temp = options.getValue("otq_query")
		if temp is not None:
			self.otq_query = temp;
			print("otq_query=" + str(self.otq_query) + "\n");

	def main(self, argv):
		options = ExampleUtil.CmdLine(argv);
		self.processOptions(options);

		self.test(self.otq_query, self.queue_size);

try:
	lib = onetick.core.OneTickLib(None)
	test_ob = QueryWithCursor_example()
	test_ob.main(sys.argv)
except ExampleUtil.OmdExampleException as error :
	print("ExampleUtil.OmdExampleException was thrown: ", format(error))
	OtqQueryExample.usage()
except onetick.core.OneTickException as error:
	print("OneTickException was thrown: ",format(error))
except Exception as error:
	print("Exception was thrown: ", format(error));
except TypeError as err:
	print("TypeError error: {0}".format(err))
except NameError as err:
	print("NameError error: {0}".format(err))
except:
	print("Unexpected error:", sys.exc_info()[0])
