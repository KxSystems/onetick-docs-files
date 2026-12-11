from __future__ import print_function

import copy
import datetime
import sys
import os
import InfoCallback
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

class CallbackQuery:
    def __init__(self, options):
        self.processOptions(options)
        self.graph = cunstructGraph()
        self.symbols = getSymbols(self.symbolFile)

    def runExample(self):
        '''run numpy query with callback'''
        otq.run(self.graph, self.symbols, self.start_time, self.end_time, output_mode=otq.QueryOutputMode.callback, callback=InfoCallback.InfoCallback("GMT"))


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

    @staticmethod
    def usage():
        '''Print out available command line arguments.'''

        print("Usage: CallbackQuery.exe OPTION ...\n"
              + "  -start <YYYYMMDDhhmmss>\n"
              + "  -end <YYYYMMDDhhmmss>\n"
              + "  [-symbol_file <symbol file>]\n"
              + "  [-help]")


'''Defines the entry point for the console application.'''
try :
    print ("Example Started.")
    omdlib = core.OneTickLib(None)
    options = ExampleUtil.CmdLine(sys.argv)
    example = CallbackQuery(options)
    example.processOptions(options)
    example.runExample()
except ExampleUtil.OmdExampleException as error :
    print("ExampleUtil.OmdExampleException was thrown: ", format(error))
    CallbackQuery.usage()
except core.OneTickException as error:
    print("OneTickException was thrown: ",format(error))
except Exception as error:
    print("Exception was thrown: ", format(error))

