from __future__ import print_function

import copy
import datetime
import sys
import os
import ExampleUtil
import onetick.query as otq
import onetick.core as core

def getSymbols(symbolFile):
    if symbolFile == -1 :
        return ["DEMO_L1::AA"]
    file = open(symbolFile, 'r')
    rv = list(map(lambda s: s.rstrip(), file))
    file.close()
    return rv

def cunstructGraph():
    root = otq.ep.Passthrough().tick_type("TRD")
    merge = root >> otq.ep.Passthrough() >> otq.ep.Merge()
    root >> otq.ep.WhereClause(where="SIZE>10")["IF"] >> merge
    return otq.GraphQuery(root)

class NumpyQuery:
    def __init__(self, options):
        self.processOptions(options)
        graph = cunstructGraph()
        self.symbols = getSymbols(self.symbolFile)
        graph.save_to_file(self.saved_otq_path, "extended_api_test", self.symbols, self.start_time, self.end_time)

    def runExample(self):
        '''run numpy query saved to otq'''
        print(otq.run_numpy(self.saved_otq_path, self.symbols, self.start_time, self.end_time, treat_byte_arrays_as_strings=True,
                                  return_utc_times=True))

    def processOptions(self, options):
        '''Process command line arguments.'''

        # Processing help option
        if options.getParam("help", 0) >= 0:
            raise ExampleUtil.OmdExampleException("")

        value = options.getValue("start")
        self.start_time = ExampleUtil.YYYMMDDhhmmss2Date(value, "GMT")
        value = options.getValue("end")
        self.end_time = ExampleUtil.YYYMMDDhhmmss2Date(value, "GMT")
        self.symbolFile = options.getValue("symbol_file", 0, -1)
        self.saved_otq_path = options.getValue("otq_save_path") + "/example.otq"

    @staticmethod
    def usage():
        '''Print out available command line arguments.'''

        print("Usage: NumpyQuery.exe OPTION ...\n"
              + "  -start <YYYYMMDDhhmmss>\n"
              + "  -end <YYYYMMDDhhmmss\n"
              + "  -otq_save_path <path to save otq file>\n"
              + "  [-symbol_file <symbol file>]\n"
              + "  [-help]")


'''Defines the entry point for the console application.'''
try :
    print ("Example Started.")
    omdlib = core.OneTickLib(None)
    options = ExampleUtil.CmdLine(sys.argv)
    example = NumpyQuery(options)
    example.processOptions(options)
    example.runExample()
except ExampleUtil.OmdExampleException as error :
    print("ExampleUtil.OmdExampleException was thrown: ", format(error))
    NumpyQuery.usage()
except core.OneTickException as error:
    print("OneTickException was thrown: ",format(error))
except Exception as error:
    print("Exception was thrown: ", format(error))

