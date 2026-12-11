import json
import base64
import pyarrow as pa
import pyarrow.ipc as ipc
import pandas as pd
import time
import http.client
import gzip

from base64 import b64encode

# This example shows how to extract Arrow Record Batches from OneTick Arrow Stream using Apache Arrow functionality and shows how to process them

# def process_tables():
#
# 1) Appends corresponding SYMBOL_NAME column to every table depending on the CALLBACK_ID
# 2) Converts all timestamp uint64 fields to corresponding timestamp types(nanoseconds, milliseconds)
# 3) Changes the table schema to treat fixed_size_binary as string(utf8) fields
# 4) Creates a single pandas dataframe from the recieved table list
def process_tables(table_list):

	id_to_symbol_name_dict = {}
	process_event_table_list = []

	for table in table_list:
		table_schema = table.schema
		table_metadata = table_schema.metadata
		if table_metadata.get(b'MSG_TYPE') == b'PROCESS_SYMBOL_NAME':
			id_to_symbol_name_dict.update({table.column("CALLBACK_ID")[0].as_py():table.column("SYMBOL_NAME")[0].as_py()})
		elif table_metadata.get(b'MSG_TYPE') == b'PROCESS_EVENT':
			symbol_name_arr = []
			for callback_id in table.column("CALLBACK_ID"):
				symbol_name_arr.append(id_to_symbol_name_dict[callback_id.as_py()])
			table = table.append_column('SYMBOL_NAME', [symbol_name_arr])
			process_event_table_list.append(table)
	
	process_event_table_with_processed_timestamp_list = []

	for table in process_event_table_list:
		for i, field in enumerate(table.schema):
			if field.metadata is not None:
				timestamp_values = []
				if field.metadata.get(b'TIMESTAMP_TYPE') == b'NANO':
					timestamp_values = [pa.scalar(val.as_py(), type=pa.timestamp('ns', tz='UTC')).as_py() for val in table.column(i)] 
				elif field.metadata.get(b'TIMESTAMP_TYPE') == b'MILLI':
					timestamp_values = [pa.scalar(val.as_py(), type=pa.timestamp('ms', tz='UTC')).as_py() for val in table.column(i)] 
				table = table.remove_column(i)
				table = table.add_column(i, field.name, [timestamp_values])
		process_event_table_with_processed_timestamp_list.append(table)
	
	process_event_table_with_processed_timestamp_and_string_list = []

	for table in process_event_table_with_processed_timestamp_list:
		to_be_processed_string_fields_ids = []
		new_table_schema = pa.schema([])
		for i, field in enumerate(table.schema):
			if pa.types.is_fixed_size_binary(field.type) or pa.types.is_binary(field.type):
				new_table_schema = new_table_schema.append(pa.field(field.name, type = pa.string(), metadata = field.metadata))
				to_be_processed_string_fields_ids.append(i)
			else:
				new_table_schema = new_table_schema.append(field)
		table = table.cast(new_table_schema)
		for i in to_be_processed_string_fields_ids:
			string_values = pa.compute.utf8_rtrim(table.column(i), '\x00')
			field_name = table.schema.field(i).name
			table = table.remove_column(i)
			table = table.add_column(i, field_name, string_values)
		process_event_table_with_processed_timestamp_and_string_list.append(table)
	
	result_pandas_frames = []
	for table in process_event_table_with_processed_timestamp_and_string_list:
		result_pandas_frames.append(table.to_pandas())
	
	df = pd.concat(result_pandas_frames)
	with open(".../arrow_output.txt", "w") as f:
		print(df.to_string(), file = f)

# def send_request_and_process_response_with_compression():
#
# Reads the whole compressed response and decompresses it.
# Extracts all Record Batches from the decompressed response. An exception may be thrown if the extraction fails.
def send_request_and_process_response_with_compression():
	
	connection = http.client.HTTPConnection('...')
	params = json.dumps({"response":"arrow","query_type":"otq","otq":"/one_market_data/one_tick/docs/otqs/tut_VWAP_examples.otq","sub_query":"A_HIGH_LOW_VWAP","bs_ticks":"100","timezone":"EDT5EST","compression":"gzip"})
	connection.request("POST", "/omdwebapi/rest", body = params, headers={"Content-type":"application/json",'Authorization' : 'Basic %s' %  b64encode(b"tomcat:tomcat").decode("ascii")})
	
	start_time = time.time()

	response = connection.getresponse()
	if response.status != 200:
		raise RuntimeError(str(response.status) + " " + response.reason + " " + response.read().decode("ascii")) 
	else:
		response_data = response.read()
		end_time = time.time()
		time_passed = end_time - start_time
		print(f"response time: {time_passed:.4f}")
		connection.close()

	extracted_data = gzip.decompress(response_data)
	content_size = len(extracted_data)

	table_list = []
	start = 0
	while content_size - start != 0:
		buffer_reader = pa.BufferReader(extracted_data)
		buffer_reader.seek(start)
		reader = pa.ipc.RecordBatchStreamReader(buffer_reader)
		table = reader.read_all()
		table_list.append(table)
		start = buffer_reader.tell()

	process_tables(table_list)

# def send_request_and_process_response_no_compression():
#
# Reads a chunk of N(configurable) bytes from the response and tries to extract all Record Batches from it. 
# If succeeded, frees the memory of the chunk from which the Recored Batch was extracted. 
# If failed, continues reading the next chunk and appends it to the previous one, then repeats the steps described above.
# If the response end was reached, and some unprocessed chunks are remaining, an exception will be thrown.
def send_request_and_process_response_no_compression():
	
	connection = http.client.HTTPConnection('...')
	params = json.dumps({"response":"arrow","query_type":"otq","context":"DEFAULT","otq":"/one_market_data/one_tick/docs/otqs/tut_VWAP_examples.otq","sub_query":"A_HIGH_LOW_VWAP","bs_ticks":"100","timezone":"EDT5EST"})
	connection.request("POST", "/omdwebapi/rest", body = params, headers={"Content-type":"application/json",'Authorization' : 'Basic %s' %  b64encode(b"tomcat:tomcat").decode("ascii")})
	
	start_time = time.time()
	
	response = connection.getresponse()
	if response.status != 200:
		raise RuntimeError(str(response.status) + " " + response.reason + " " + response.read().decode("ascii")) 

	table_list = []
	buffer = bytearray()
	previous_try_led_to_exception = False

	with open(".../arrow_output.txt", "w") as f:
		while True:
			next_chunk = bytearray(response.read(262144)) # Read N bytes, where N is a multiple of 8

			if not next_chunk:
				if previous_try_led_to_exception:
					raise RuntimeError("Failed to extract record batches from the stream.")
				print('END_OF_STREAM')
				break

			curr_pos = 0
			buffer.extend(next_chunk)

			try:
				while curr_pos != len(buffer):
					buffer_reader = pa.BufferReader(buffer[curr_pos:])
					reader = pa.ipc.RecordBatchStreamReader(buffer_reader)
					table = reader.read_all()

					curr_pos += buffer_reader.tell()

					table_list.append(table)
					#df = table.to_pandas()
					#print(df.to_string(), file = f)
					previous_try_led_to_exception = False

			except (pa.ArrowException, Exception) as e:
				buffer = buffer[curr_pos:]
				previous_try_led_to_exception = True
				continue

	end_time = time.time()
	time_passed = end_time - start_time
	print(f"process time: {time_passed:.4f}")
	connection.close()

	process_tables(table_list)

if __name__ == "__main__":
	try:
		send_request_and_process_response_with_compression()
		#send_request_and_process_response_no_compression()
	except Exception as e:
		print(e)