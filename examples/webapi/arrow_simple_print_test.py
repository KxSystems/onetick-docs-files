import json
import base64
import pyarrow as pa
import pyarrow.ipc as ipc
import time
import http.client

from base64 import b64encode

# This example shows how to extract Arrow Record Batches from OneTick Arrow Stream using Apache Arrow functionality and print them

# def send_request_and_print_response():
#
# Reads a chunk of N(configurable) bytes from the response and tries to extract all Record Batches from it. 
# If succeeded, frees the memory of the chunk from which the Recored Batch was extracted. 
# If failed, continues reading the next chunk and appends it to the previous one, then repeats the steps described above.
# If the response end was reached, and some unprocessed chunks are remaining, an exception will be thrown.
def send_request_and_print_response():

	connection = http.client.HTTPConnection('...')
	params = json.dumps({"response":"arrow","query_type":"otq","otq":"one_market_data/one_tick/docs/otqs/tut_VWAP_examples.otq","sub_query":"A_HIGH_LOW_VWAP","bs_ticks":"100","timezone":"EDT5EST"})
	connection.request("POST", "/omdwebapi/rest", body = params, headers={"Content-type":"application/json",'Authorization' : 'Basic %s' %  b64encode(b"tomcat:tomcat").decode("ascii")})
	
	start_time = time.time()
	
	response = connection.getresponse()
	if response.status != 200:
		raise RuntimeError(str(response.status) + " " + response.reason + " " + response.read().decode("ascii")) 

	length = 0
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
			read_length = 0
			buffer.extend(next_chunk)

			try:
				while curr_pos != len(buffer):
					buffer_reader = pa.BufferReader(buffer[curr_pos:])
					reader = pa.ipc.RecordBatchStreamReader(buffer_reader)
					table = reader.read_all()

					curr_pos += buffer_reader.tell()

					print(table.to_string(), file = f)
					previous_try_led_to_exception = False

			except (pa.ArrowException, Exception) as e:
				buffer = buffer[curr_pos:]
				previous_try_led_to_exception = True
				continue

	end_time = time.time()
	time_passed = end_time - start_time
	print(f"process time: {time_passed:.4f}")
	connection.close()


if __name__ == "__main__":
	try:
		send_request_and_print_response()
	except Exception as e:
		print(e)