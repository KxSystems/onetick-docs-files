//################################################################
//
//      GraphQueryExample.cpp
//
// This example illustrates how to construct, modify and evaluate
// the graph query.
// The same query can be found in the /one_market_data/one_tick/examples/test/examples.otq.
//
// Command line arguments:
//    -context           - Context name. Database name is looked up in this context.
//    -symbol_file       - Name of file that contain list of symbols to query. Individual symbols can be commented out by #. 
//    -symbol            - Space separated list of symbols to query. 
//    -symbol_date       - Date when queried securities had the specified names in form YYYYMMDD.
//    -start             - Start time of the query in form YYYYMMDDhhmmss.
//    -end               - End time of the query in form YYYYMMDDhhmmss.
//    -timezone          - Timezone of start and end time. Output times also will be shown in this timezone.
//    -apply_times_daily - If 'true', invoke the query multiple times, once for each day. 
//    -running_query     - If 'true', specified that the query is running. 
//
//################################################################

#pragma warning (disable:4251)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "client_lib/onetick.h"
#include "client_lib/OneTickLibVersionCheck.h"

#include "ExampleUtil.h"
#include "InfoCallback.h"

#include <iostream>
#include <sstream>
#include <fstream>
#include <algorithm>

//================================================================
//
// Function GraphQueryExample
// Construct,modify and evaluate the chain query.
//
//    context           - Context name. Database name is looked up in this context.
//    symbols           - Symbol names to query . 
//    symbol_date       - Date when queried securities had the specified names.
//    start             - Start time of the query in GMT seconds.
//    end               - End time of the query in GMT seconds.
//    timezone          - Timezone.
//    apply_times_daily - Flag apply_times_daily. 
//    running_query     - Flag running_query. 
//================================================================

void OtqQueryExample(const std::string& context,
                     const std::vector<std::string>& symbols,
                     int symbol_date,
                     omd::OT_int64 start,
                     omd::OT_int64 end,
                     const std::string& timezone,
                     bool apply_times_daily,
                     bool running_query )
{
    // Initialize OneTick API
    //--------------------------------------------------------------------------------------------
    omd::OneTickLib lib(NULL);
	ONE_TICK_LIB_VERSION_CHECK

    // Connect to context as logged in user. 
	omd::Connection conn;
    conn.connect(context.c_str());

    // Create user callback object
    InfoCallback cb(timezone.c_str(),std::string("MyCallback"));

    // Create objects to evaluate graph query
    omd::Graph graph;
    omd::RequestGroup group;

    omd::EventProcessor& root = graph.add_root("ADD_FIELD", cb);
    root.set_parameter("FIELD","Ticks");
    root.set_parameter("VALUE","100");

    omd::EventProcessor& passthrough = root.add_source("PASSTHROUGH");
    passthrough.set_parameter("FIELDS","Morning.FIRST.SIZE,Morning.LAST.SIZE,Morning.AVERAGE.SIZE,Evening.FIRST.SIZE,Evening.LAST.SIZE,Evening.AVERAGE.SIZE");

    omd::EventProcessor& join = passthrough.add_source("JOIN_BY_TIME");
    join.set_parameter("JOIN_TYPE","INNER");
    join.set_parameter("SOURCE_ORDER","Morning,Evening");

    omd::EventProcessor& morning = join.add_source("COMPUTE","Morning");
    morning.set_parameter("COMPUTE", "FIRST(INPUT_FIELD_NAME=SIZE,OUTPUT_FIELD_NAME=SIZE),LAST(INPUT_FIELD_NAME=SIZE,OUTPUT_FIELD_NAME=SIZE),AVERAGE(INPUT_FIELD_NAME=SIZE, OUTPUT_FIELD_NAME=SIZE)");
    morning.set_parameter("BUCKET_INTERVAL", "0");
    morning.set_parameter("BUCKET_INTERVAL_UNITS", "SECONDS");

    omd::EventProcessor& evening = join.add_source("COMPUTE","Evening");
    evening.set_parameter("COMPUTE", "FIRST(INPUT_FIELD_NAME=SIZE, OUTPUT_FIELD_NAME=SIZE),LAST(INPUT_FIELD_NAME=SIZE,OUTPUT_FIELD_NAME=SIZE),AVERAGE(INPUT_FIELD_NAME=SIZE, OUTPUT_FIELD_NAME=SIZE)");
    evening.set_parameter("BUCKET_INTERVAL", "0");
    evening.set_parameter("BUCKET_INTERVAL_UNITS", "SECONDS");

    omd::EventProcessor& first_tick = morning.add_source("FIRST_TICK");
    first_tick.set_parameter("BUCKET_INTERVAL","0");
    first_tick.set_parameter("BUCKET_INTERVAL_UNITS","SECONDS");
    first_tick.set_parameter("NUM_TICKS","100");
    first_tick.bind_tick_type("TRD");
    
    omd::EventProcessor& last_tick = evening.add_source("LAST_TICK");
    last_tick.set_parameter("BUCKET_INTERVAL", "0");
    last_tick.set_parameter("BUCKET_INTERVAL_UNITS", "SECONDS");
    last_tick.set_parameter("NUM_TICKS", "100");
    last_tick.bind_tick_type("TRD");
    
    // Construct time interval properties
    omd::RequestGroup::TimeIntervalProperties time_interval_properties;
	if (apply_times_daily)
	{
		time_interval_properties.apply_times_daily();
		time_interval_properties.set_timezone(timezone.c_str());
	}
	if (running_query)
	{
		time_interval_properties.set_running_query_flag(true);
	}

    // Evaluate query
    omd_RequestGroup_add_requests(group, symbols, graph, omd::timeval_t(start,0), omd::timeval_t(end,0), symbol_date);
	group.process_requests(conn, time_interval_properties);

    // Disconnect
    conn.disconnect(); 
}

//================================================================
//
// Function int main(int argc, const char* argv[])
// Defines the entry point for the console application.
//
//================================================================

  const char* usage = "Usage: GraphQueryExample.exe OPTION ...\n\
  [-context <context_name>]\n\
  [-symbol_file <symbol file>]\n\
  [-symbol	<symbol1 symbol2 ...>]\n\
  [-symbol_date <YYYYMMDD>]\n\
  -start <YYYYMMDDhhmmss>\n\
  -end <YYYYMMDDhhmmss\n\
  [-timezone <timezone_name>]\n\
  [-apply_times_daily <true/false>]\n\
  [-running_query <true/false>]\n\
  [-help]\n";

int main(int argc, const char* argv[])
{
	try
	{
        // Parsing command line
		ExampleUtil::CmdLine options(argc,argv);

        // Processing help option
		if(options.getParam("help", false) >= 0)
		{
			std::cout << usage;
			return EXIT_SUCCESS;
		}

        std::cout << "Options:\n";
        std::string value;

        // Receive option context
        std::string context = options.getValue("context", "DEFAULT");
        std::cout << "context = " << context <<std::endl;

        // Receive option timezone
        std::string timezone = options.getValue("timezone", "GMT");
        std::cout << "timezone = " << timezone <<std::endl;

        // Processing symbols
	    std::vector<std::string> symbols;

        // From command line
        int n_val = options.getParam("symbol", false);
        if(n_val>0)
        {
            std::cout << "symbol =";
            for(int i=0; i<n_val; ++i)
            {
                value = options.getValue("symbol", i);
	            symbols.push_back(value);
                std::cout << value << " ";
            }
            std::cout << std::endl;
        }

        // From symbol file
        value = options.getValue("symbol_file", "");
        if(!value.empty())
        {
            std::cout << "symbol_file = " << value <<std::endl;
            std::ifstream ifs(value.c_str(),std::ios::in);
            if(ifs.is_open())
            {
                std::string symbol;
                while (std::getline(ifs, symbol))
                {
                    if(symbol.at(0) != '#')
                    {
                        symbols.push_back(symbol);
                    }
                }
                ifs.close();
            }
            else
            {
                std::stringstream s;
                s << "Error opening file " << value;
                throw ExampleUtil::Exception(s.str());
            }
        }

        // Processing symbol date
        int symbol_date = 0;
        value = options.getValue("symbol_date", "");
        if(!value.empty())
        {
            symbol_date = atoi(value.c_str());
        }
        std::cout << "symbol_date = " << symbol_date <<std::endl;

        // Processing start and end time
        value = options.getValue("start");
        omd::OT_int64 start = ExampleUtil::string2Secs(value,timezone.c_str());
        std::cout << "start = " << value << " " << start << std::endl;
        value = options.getValue("end");
        omd::OT_int64 end = ExampleUtil::string2Secs(value,timezone.c_str());
        std::cout << "end = " << value << " " << end << std::endl;

        // Processing "apply_times_daily" option
        bool apply_times_daily = false;
        value = options.getValue("apply_times_daily", "");
        if(!value.empty())
        {
            std::transform(value.begin(), value.end(), value.begin(), (int(*)(int)) tolower);
            if( value.compare("true") == 0 )
            {
                apply_times_daily = true;
            }
            else if( value.compare("false") == 0 )
            {
                apply_times_daily = false;
            }
            else
            {
                std::stringstream s;
			    s << "Invalid value " << value << " for option apply_times_daily";
                throw ExampleUtil::Exception(s.str());
            }
        }
        std::cout << "apply_times_daily = ";
        if(apply_times_daily)
        {
            std::cout << "true\n";
        }
        else
        {
            std::cout << "false\n";
        }

        // Processing "running query" option
        bool running_query = false;
        value = options.getValue("running_query", "");
        if(!value.empty())
        {
            std::transform(value.begin(), value.end(), value.begin(), (int(*)(int)) tolower);
            if( value.compare("true") == 0 )
            {
                running_query = true;
            }
            else if( value.compare("false") == 0 )
            {
                running_query = false;
            }
            else
            {
                std::stringstream s;
			    s << "Invalid value " << value << " for option running_query";
                throw ExampleUtil::Exception(s.str());
            }
        }
        std::cout << "running_query = ";
        if(running_query)
        {
            std::cout << "true\n";
        }
        else
        {
            std::cout << "false\n";
        }

        std::cout << std::endl;
        OtqQueryExample(context, symbols, symbol_date, start,end, timezone, apply_times_daily, running_query);
    }
	catch (ExampleUtil::Exception const & error)
	{
        std::cerr << "ExampleUtil::Exception was thrown: " << error.what() << std::endl;
		exit (EXIT_FAILURE);
	}
	catch (omd::Exception const & error)
	{
        std::cerr << "omd::Exception was thrown: " << error.what() << std::endl;
		exit (EXIT_FAILURE);
	}
	catch (std::exception const & error)
	{
        std::cerr << "std::exception was thrown: " << error.what() << std::endl;
		exit (EXIT_FAILURE);
	}
	catch ( ... )
	{
		std::cerr << "Unrecognized exception was thrown"  << std::endl;
		exit (EXIT_FAILURE);
	}
	exit (EXIT_SUCCESS);
}

