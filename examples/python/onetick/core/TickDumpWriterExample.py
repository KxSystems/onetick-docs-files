'''

TickDumpWriterExample.py

This example illustrates the function of a raw data collector by writing fake ticks into a native raw file.  

Command line arguments:
	-db		- Name of the target database (required)
	-mount		- Name of target mount (optional, default: mount1)
	-location	- Path of raw database (optional, default: PRIMARY)
	-context	- Context name. Database is looked up in this context. (optional, default: DEFAULT)
'''

from __future__ import print_function

import sys
import datetime
import time
import calendar
import random
import os
import ExampleUtil
import onetick.core

def eprint(*args, **kwargs): #Function to print to standard error
	print(*args, file=sys.stderr, **kwargs)    

class TickDumpWriterExample:
	global_dbname = None
	global_mount_name = None
	global_location = "PRIMARY"
	global_context_name="DEFAULT"
	global_num_ticks = 3600*7
	global_freq_msec = 1000
	global_persist_last_timestamp = False

	def CollectorExample(self,options):
		self.parseOptions(options) #Parses command line arguments
		self.mainFunc(global_context_name,global_dbname,global_mount_name,global_location,global_num_ticks,global_freq_msec,global_persist_last_timestamp)

	def parseOptions(self, options):
		'''Process command line arguments.'''
		global global_dbname
		global global_mount_name
		global global_location
		global global_context_name
		global global_num_ticks
		global global_freq_msec
		global global_persist_last_timestamp

		# Processing help option
		if options.getParam("help", 0) >= 0:
			raise ExampleUtil.OmdExampleException("")

		global_dbname = options.getValue("db")
		global_mount_name = options.getValue("mount",0,"mount1")
		global_location = options.getValue("location",0,"PRIMARY")
		global_context_name = options.getValue("context",0,"DEFAULT")
		global_num_ticks = options.getValue("num_ticks", 0, 3600*7)
		global_freq_msec = options.getValue("freq_msec", 0, 1000)
		global_persist_last_timestamp = options.getValue("persist_last_timestamp", 0, False)

		print("Options:"
		+ "\n  db    = " + str(global_dbname)
		+ "\n  mount    = " + str(global_mount_name)
		+ "\n  location       = " + str(global_location)
		+ "\n  context = " + str(global_context_name)
		+ "\n  num_ticks = " + str(global_num_ticks)
		+ "\n  freq_msec = " + str(global_freq_msec)
		+ "\n  persist_last_timestamp = " + str(global_persist_last_timestamp)
		+  "\n")

	def usage(self):
			eprint("usage: TickDumpWriterExample -db <database name> -mount <mount_name> -location <location> -context <context_name>\n") #Prints proper command line parameter setup to standard error

	def mainFunc(self,context_name,dbname,mount_name,location,num_ticks,freq_msec,persist_last_timestamp):
		freq_msec = int(freq_msec)
		num_ticks = int(num_ticks)
		persist_last_timestamp = bool(persist_last_timestamp)
		onetick.core.Logger.log(onetick.core.Logger.INFO_MSG,"Starting tick dump writer...")
		trd_price1 = 90.00
		trd_size1=100
		trd_cond_code1="AAAAAAAA"
		trd_seq_num1=0
		trd_price2=25.00
		trd_size2=300
		trd_irg_cond2=10
		qte_bid_price1=89.90
		qte_bid_size1=1000
		qte_ask_price1=90.05
		qte_ask_size1=100
		qte_bid_price2=89.90
		qte_bid_size2=1000
		qte_ask_price2=90.05
		qte_ask_size2=100

		tick_dump_writer = onetick.core.TickDumpWriter(context_name,dbname,location,mount_name)

		#Set the frequency of automatic flushing to 1 sec.
		#By default, automatic flushing is disabled. Calling method flush() explicitly is prefered
		#because automatic flushing introduces synchronization, and is therefore more CPU-intensive.

		tick_dump_writer.set_auto_flush_interval(1000)

		if persist_last_timestamp == True:
			tick_dump_writer.persist_last_timestamp(persist_last_timestamp)
		track_changes_flag = True
		tick_descriptor1 = onetick.core.TickDescriptor("trd_struct1",track_changes_flag)
		current_index = 0
		tick_descriptor1.add_field("PRICE",onetick.core.DataType.TYPE_DOUBLE) 
		trd_price1_index=current_index
		current_index+=1
		tick_descriptor1.add_field("SIZE",onetick.core.DataType.TYPE_INT32)
		trd_size1_index=current_index
		current_index+=1
		tick_descriptor1.add_string_field("COND_CODE",len(trd_cond_code1))
		trd_cond_code1_index = current_index
		current_index+=1
		tick_descriptor1.add_field("SEQ_NUM",onetick.core.DataType.TYPE_UINT32,True)
		trd_seq_num1_index=current_index
		tick_descriptor_handle1=tick_dump_writer.submit_tick_descriptor(tick_descriptor1)
		trd_tick1=onetick.core.DynamicTick(tick_descriptor_handle1)
		tick_descriptor2 = onetick.core.TickDescriptor("trd_struct2",track_changes_flag)
		current_index=0
		tick_descriptor2.add_field("PRICE",onetick.core.DataType.TYPE_DOUBLE)
		trd_price2_index=current_index
		current_index+=1
		tick_descriptor2.add_field("SIZE",onetick.core.DataType.TYPE_INT32)
		trd_size2_index=current_index
		current_index+=1
		tick_descriptor2.add_field("IRGCOND",onetick.core.DataType.TYPE_INT16)
		trd_irg_cond2_index = current_index
		tick_descriptor_handle2=tick_dump_writer.submit_tick_descriptor(tick_descriptor2)
		trd_tick2=onetick.core.DynamicTick(tick_descriptor_handle2)
		track_changes_flag=False
		tick_descriptor3=onetick.core.TickDescriptor("quote_struct",track_changes_flag)
		tick_descriptor3.add_field("ASK_PRICE",onetick.core.DataType.TYPE_DOUBLE)
		current_index=0
		qte_ask_price_index=current_index
		current_index+=1
		tick_descriptor3.add_field("ASK_SIZE",onetick.core.DataType.TYPE_INT32)
		qte_ask_size_index=current_index
		current_index+=1
		tick_descriptor3.add_field("BID_PRICE",onetick.core.DataType.TYPE_DOUBLE)
		qte_bid_price_index=current_index
		current_index+=1
		tick_descriptor3.add_field("BID_SIZE",onetick.core.DataType.TYPE_INT32)
		qte_bid_size_index=current_index
		current_index+=1
		tick_descriptor_handle3=tick_dump_writer.submit_tick_descriptor(tick_descriptor3)
		qte_tick = onetick.core.DynamicTick(tick_descriptor_handle3)
		cur_time = onetick.core.OneTickUtil.get_current_time_with_timeval()

		for i in range(num_ticks):
			trd_price1+=0.01
	
			if(trd_price1 > 92.0):
				trd_price1=90.00

			qte_bid_price1+=0.01

			if(qte_bid_price1>=trd_price1):
				qte_bid_price1=89.90

			qte_ask_price1+=0.01

			if(qte_ask_price1>92.50):
				qte_ask_price1=trd_price1+0.05

			trd_size1+=10

			if(trd_size1==400):
				trd_size1=100

			qte_bid_size1+=10

			if(qte_bid_size1>=3000):
				qte_bid_size1=100

			qte_ask_size1+=10

			if(qte_ask_size1>3000):
				qte_ask_size1=100

			if(trd_cond_code1[0]=='A'):
				trd_cond_code1="BBBBBBBB"
			else:
				trd_cond_code1="AAAAAAAA"

			trd_seq_num1+=1

			#set field values in trd_tick1
			trd_tick1.set_value(trd_price1_index,trd_price1)
			trd_tick1.set_value(trd_size1_index,trd_size1)
			trd_tick1.set_value(trd_cond_code1_index,trd_cond_code1)
			trd_tick1.set_value(trd_seq_num1_index,int(trd_seq_num1))

			tick_dump_writer.submit_tick_with_timeval("IBM.N-TRD",tick_descriptor_handle1,cur_time,trd_tick1)

			#set field values in qte_tick
			qte_tick.set_value(qte_ask_price_index,qte_ask_price1)
			qte_tick.set_value(qte_bid_price_index,qte_bid_price1)
			qte_tick.set_value(qte_ask_size_index,qte_ask_size1)
			qte_tick.set_value(qte_bid_size_index,qte_bid_size1)

			tick_dump_writer.submit_tick_with_timeval("IBM.N-QTE",tick_descriptor_handle3,cur_time,qte_tick)

			trd_price2+=0.1

			if(trd_price2>28.0):
				trd_price2=25.00

			qte_bid_price2+=0.01

			if(qte_bid_price2 >=trd_price2):
				qte_bid_price2=24.8

			qte_ask_price2+=0.01

			if(qte_ask_price2>28.2):
				qte_ask_price2=trd_price2+0.2

			#set field values in trd_tick2
			trd_tick2.set_value(trd_price2_index,trd_price2)
			trd_tick2.set_value(trd_size2_index,trd_size2)
			trd_tick2.set_value(trd_irg_cond2_index,trd_irg_cond2)

			tick_dump_writer.submit_tick_with_timeval("A.N-TRD",tick_descriptor_handle2,cur_time,trd_tick2)

			#set field values in qte_tick
			qte_tick.set_value(qte_ask_price_index,qte_ask_price2)
			qte_tick.set_value(qte_bid_price_index,qte_bid_price2)
			qte_tick.set_value(qte_ask_size_index,qte_ask_size2)
			qte_tick.set_value(qte_bid_size_index,qte_bid_size2)

			tick_dump_writer.submit_tick_with_timeval("A.N-QTE",tick_descriptor_handle3,cur_time,qte_tick)

			cur_time.set_msec(cur_time.get_msec()+freq_msec)
			tick_dump_writer.flush()

		trd_seq_num1=1
		trd_price1=89.95

		#set field values in trd_tick1

		trd_tick1.set_value(trd_price1_index,trd_price1)
		trd_tick1.set_value(trd_seq_num1_index,int(trd_seq_num1))

		tick_dump_writer.submit_correction_with_timeval("IBM.N-TRD",tick_descriptor_handle1,cur_time,trd_tick1,onetick.core.CorrectionType.CORRECT)

		tick_dump_writer.flush()

		onetick.core.Logger.log(onetick.core.Logger.INFO_MSG,"Exiting tick dump writer...")

try:
    omdlib = onetick.core.OneTickLib(None)
    example = TickDumpWriterExample()
    options = ExampleUtil.CmdLine(sys.argv)
    #Processing help option
    if options.getParam("help",0)>=0:
        raise ExampleUtil.OmdExampleException("")
    example.CollectorExample(options)
except ExampleUtil.OmdExampleException as error:
    print("ExampleUtil.OmdExampleException was thrown: ",format(error))
    TickDumpWriterExample.usage(example)
except onetick.core.OneTickException as error:
    print("OneTickException was thrown: ",format(error))
    raise
except Exception as error:
    print("Exception was thrown: ", format(error))
    raise
