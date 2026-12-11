'''
	ArchiveUpdate.py

This example illustrates how to create and update archive.

To run this example, we need to specify entry in the locator file for archive database. 
For example, if our database name is "EXAMPLE", we need to add the following
<DB> section in the locator file (client_data/config/locator.server)under the <DATABASES> tag: 

	<DB ID="EXAMPLE" SYMBOLOGY="TICKER_DEMO" PRIMARY_KEY="TIMESTAMP">
	<LOCATIONS>
	<location access_method="file" location="C:/OMD/data/test" start_time="19900101000000" end_time="20201231240000" />
	</LOCATIONS>
	</DB>

This example should be run 2 times:
	1.	run_example ArchiveUpdate -db_name TEST -sort_dir c:\tmp -date 20090827
	Database TEST is loaded for date 20090827 and contains 100 ticks of type TRD for symbol "AA".
	2.	run_example ArchiveUpdate -db_name TEST -sort_dir c:\tmp -date 20090827 -update true
	Every fifth tick will be updated.
'''
from __future__ import print_function
import sys
import datetime
import calendar
import random
import ExampleUtil
import onetick.core

class ArchiveUpdate:
	
	def runExample(self):
		'''Run example.'''
		# Create tick descriptor
		track_changes_flag = True
		tick_descriptor = onetick.core.TickDescriptor("trd_struct", track_changes_flag)
		tick_descriptor.add_field("PRICE", onetick.core.DataType.TYPE_DOUBLE)
		tick_descriptor.add_field("SIZE", onetick.core.DataType.TYPE_INT32)
		tick_descriptor.add_string_field("COND_CODE", 8)
		
		start = self.yyyymmdd + self.hhmmss
		d = ExampleUtil.YYYMMDDhhmmss2Date(start,"GMT")
		
		date_int = int(self.yyyymmdd)
		
		params = onetick.core.ArchiveLoaderTuningParams()
		
		sec = calendar.timegm(datetime.datetime.utctimetuple(d))
		price = 80.01;
		size = 100;
		
		# Generating ticks and loading data base
		if not self.update :
			archive_loader = onetick.core.ArchiveLoader(date_int, self.context, self.dbName, params, 0)
			archive_loader.do_not_add_omdseq()
			tick_descriptor_handle = archive_loader.submit_tick_descriptor(tick_descriptor)
			
			tick = onetick.core.DynamicTick(tick_descriptor_handle)
			
			tick.set_value("COND_CODE", "INSERTED")
			
			for i in range(0, 100):
				tick.set_value("PRICE", price)
				tick.set_value("SIZE", size)
				cur_d = datetime.datetime.utcfromtimestamp(sec)
				
				archive_loader.submit_tick("AA-TRD", tick_descriptor_handle, cur_d, tick)
				size = size + random.randint(0, 50) - 25
				price = price + random.random() - 0.5
				sec = sec + 1
			
			archive_loader.all_ticks_submitted()
		
		# Generating ticks and updating database
		else :
			archive_loader = onetick.core.ArchiveLoader(date_int, self.context, self.dbName, params, 1)
			archive_loader.do_not_add_omdseq()
			tick_descriptor_handle = archive_loader.submit_tick_descriptor(tick_descriptor)
			
			tick = onetick.core.DynamicTick(tick_descriptor_handle)
			
			tick.set_value("COND_CODE", "UPDATED")
			
			i = 0
			while i <= 100 : 
				i = i + 5
				tick.set_value("PRICE", price)
				tick.set_value("SIZE", size)
				cur_d = datetime.datetime.utcfromtimestamp(sec)
				archive_loader.submit_tick("AA-TRD", tick_descriptor_handle, cur_d, tick)
				size += random.randint(0, 10) - 5
				price += random.random() - 0.5
				sec += 5
				
			archive_loader.all_ticks_submitted()
		
	
	def processOptions(self, options):
		'''Process command line arguments.'''
		
		# Processing help option
		if options.getParam("help", 0) >= 0:
			raise ExampleUtil.OmdExampleException("")
		
		self.context = options.getValue("context", 0, "DEFAULT")
		self.dbName = options.getValue("db_name")
		self.yyyymmdd = options.getValue("date")
		self.hhmmss = options.getValue("start_time", 0, "100000")
		update = options.getValue("update", 0, "false")
		self.update = update.lower() == "true"
		
		print("Options:"
		+ "\n  context    = " + str(self.context)
		+ "\n  db_name    = " + str(self.dbName)
		+ "\n  date       = " + str(self.yyyymmdd)
		+ "\n  start_time = " + str(self.hhmmss)
		+ "\n  update <true/false> = " + str(self.update) + "\n");
		
	
	def usage():
		'''Print out available command line arguments.'''
		
		print("Usage: ArchiveUpdate.exe OPTIONS ...\n" 
		+ "  [-context <context name>] (Default: \"DEFAULT\")\n"
		+ "  -db_name <db_name>\n"
		+ "  -date <yyyymmdd>\n"
		+ "  [-start_time <hhmmss>] (Default: \"100000\")\n"
		+ "  [-update <true/false>] (Default: \"false\")\n"
		+ "  [-help]\n")


#-----------------------------------------------------
# Defines the entry point for the console application.
try :
	# Parsing command line
	omdlib = onetick.core.OneTickLib(None)
	example = ArchiveUpdate()
	options = ExampleUtil.CmdLine(sys.argv)
	example.processOptions(options)
	example.runExample()
except ExampleUtil.OmdExampleException as error :
	print("ExampleUtil.OmdExampleException was thrown: ", format(error))
	ArchiveUpdate.usage()
except onetick.core.OneTickException as error:
	print("OneTickException was thrown: ",format(error))
except Exception as error:
	print("Exception was thrown: ", format_err(error));
