'''
ConcurrentQuery

This example illustrates how to construct and evaluate
multiple requests

Command line arguments:
    [-context]         - Context name. Databases namese are looked up in this context.
    -start             - Start time of the query in form YYYYMMDDhhmmss.
    -end               - End time of the query in form YYYYMMDDhhmmss.
    -symbol_file       - Query for each symbol will be running in the separate thread.
'''
from __future__ import print_function
import sys
import threading
import datetime
import onetick.core
import ExampleUtil

class NumTickCallback (onetick.core.PythonOutputCallback):
	'''
	Callback which only calculates number of ticks.
	'''
	global outputs
	def __init__(self, symbol_name, id, num_ticks = None):
		onetick.core.PythonOutputCallback.__init__(self)
		self.index = id
		self.symbolName = symbol_name
		if num_ticks != None:
			self.numTicks = num_ticks
		else:
			self.numTicks = 0
	
	def process_symbol_name(self, symbol_name):
		self.symbolName = symbol_name
	
	def replicate(self):
		# Important: You need to call __disown__() here to avoid object be deleted py python,
		# the SWIG/C++ will take care to delete this object.
		return NumTickCallback(self.symbolName, self.index, self.numTicks).__disown__()
	
	def process_callback_label(self, callback_label): 
		pass
	
	def process_tick_descriptor(self, tick_descriptor):
		pass

	def process_event(self, tick, time):
		self.numTicks = self.numTicks + 1
	
	def done(self):
		#print("Symbol " + str(self.symbolName) + " processed. Number of ticks = " + str(self.numTicks) + "\n")
		outputs[self.index] += "Symbol " + str(self.symbolName) + " processed. Number of ticks = " + str(self.numTicks) + "\n";
	
	
	def process_error(self, error_code, error_msg):
		#print("Processing error: " + str(error_msg) + "\n")
		outputs[self.index] += "Processing error: " + str(error_msg) + "\n"
	

class SingleRequest(threading.Thread):
	'''
	Class Single Request.
	'''
	global outputs
	
	def __init__(self, symbol_name, c, s, e, id):
		threading.Thread.__init__(self)
		self.symbolName = symbol_name
		self.context = c;
		self.start_time = s;
		self.end_time = e;
		self.index = id;
	
	def run(self):
		#print("Running thread: " + str(self.index) + " Symbol = " + str(self.symbolName) + " Context = " + str(self.context) + " " + str(self.start_time) + " " + str(self.end_time))
		outputs[self.index] = "Running thread: " + str(self.index) + " Symbol = " + str(self.symbolName) + " Context = " + str(self.context) + " " + str(self.start_time) + " " + str(self.end_time) + "\n"
		
		conn = onetick.core.Connection()
		conn.connect(self.context)
		
		queries = onetick.core.StringCollection()
		symbols = onetick.core.StringCollection()
		cb = NumTickCallback(self.symbolName, self.index)
		queries.push_back("PASSTHROUGH;TRD")
		symbols.push_back(self.symbolName)
		onetick.core.RequestGroup.process_chain_queries(symbols, queries, self.start_time, self.end_time, cb, conn, 0)
	

class ConcurrentQuery:
	max_limit = 1000
	
	def runExample(self):
		'''Construct and evaluate multiple requests'''
		global outputs
		threads = []
		file = open(self.symbolFile, 'r')
		symbol = ""
		count = 0
		for symbol in file:
			#print (symbol)
			symbol = symbol.rstrip('\n')
			if count >= self.max_limit:
				print("Test Error: Max Allowed symbol Limit is " + str(self.max_limit) + ". Please remove some of symbols from input file or change me to accept more.")
				break
			if symbol[0] != '#':
				req = SingleRequest(symbol, self.context, self.start_time, self.end_time, count)
				threads.append(req)
				outputs.append("");
				count = count + 1
				req.start()
		
		file.close()
		for k in range(0, len(threads) ):
			current = threads[k]
			current.join()
		
		# All outputs are collected to be printed in sorted order
		for i in range(0, len(threads)):
			print(outputs[i])
	
	def processOptions(self, options):
		'''Process command line arguments.'''
		
		# Processing help option
		if options.getParam("help", 0) >= 0:
			raise ExampleUtil.OmdExampleException("")
		
		self.context = options.getValue("context", 0, "DEFAULT")
		value = options.getValue("start")
		self.start_time = ExampleUtil.YYYMMDDhhmmss2Date(value,"GMT")
		value = options.getValue("end")
		self.end_time = ExampleUtil.YYYMMDDhhmmss2Date(value,"GMT")
		self.symbolFile = options.getValue("symbol_file");
	
	def usage(self):
		'''Print out available command line arguments.'''
		
		print("Usage: ConcurrentQuery.exe OPTION ...\n" 
		+ "  [-context <context_name>]\n"
		+ "  -symbol_file <symbol file>\n"
		+ "  -start <YYYYMMDDhhmmss>\n"
		+ "  -end <YYYYMMDDhhmmss\n"
		+ "  [-help]")
	

outputs = []
'''Defines the entry point for the console application.'''
try :
	print ("Example Started.")
	omdlib = onetick.core.OneTickLib(None)
	example = ConcurrentQuery()
	options = ExampleUtil.CmdLine(sys.argv)
	example.processOptions(options)
	example.runExample()
except ExampleUtil.OmdExampleException as error :
	print("ExampleUtil.OmdExampleException was thrown: ", format(error))
	example.usage()
except onetick.core.OneTickException as error:
	print("OneTickException was thrown: ",format(error))
except Exception as error:
	print("Exception was thrown: ", format(error));


