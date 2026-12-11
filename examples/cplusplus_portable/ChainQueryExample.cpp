//################################################################
//
//      ChainQueryExample.cpp
//
// This example illustrates how to construct, modify and evaluate
// the chain query.
// The same query can be found in the /one_market_data/one_tick/examples2/examples.otq.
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
// Function ChainQueryExample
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

    // Create object to evaluate chain query
    omd::RequestGroup::ChainQueryGroup chain_query;

    // Set chain queries to process 
	std::vector<std::string> chain_queries;

    std::string query1;
    query1.assign("COMPUTE(COMPUTE=\"AVERAGE,MEDIAN,HIGH,LOW\",BUCKET_INTERVAL=1800,BUCKET_INTERVAL_UNITS=SECONDS,IS_RUNNING_AGGR=false,PARTIAL_BUCKET_HANDLING=AS_SEPARATE_BUCKET)");
    query1.append(" , ADD_FIELD(FIELD=RANGE,VALUE=\"HIGH.VALUE-LOW.VALUE\")"); 
    query1.append(" , RENAME_FIELDS(RENAME_FIELDS=\"AVERAGE.VALUE=AVERAGE,MEDIAN.VALUE=MEDIAN\")"); 
    query1.append(" , PASSTHROUGH(FIELDS=\"AVERAGE,MEDIAN,RANGE\",GO_BACK_TO_FIRST_TICK=0);TRD");

    std::string query2;
    query2.assign("COMPUTE(COMPUTE=\"VARIANCE(BIASED=FALSE),VARIANCE(BIASED=TRUE,OUTPUT_FIELD_NAME=BIASED),STDDEV(BIASED=FALSE),STDDEV(BIASED=TRUE,OUTPUT_FIELD_NAME=BIASED)\",BUCKET_INTERVAL=0,BUCKET_INTERVAL_UNITS=SECONDS,IS_RUNNING_AGGR=false,PARTIAL_BUCKET_HANDLING=AS_SEPARATE_BUCKET);TRD");

    chain_queries.push_back(query1);
    chain_queries.push_back(query2);

    omd_RequestGroup_ChainQueryGroup_set_chain_queries(chain_query,chain_queries);

    // Set aliases
	std::vector<std::string> alias_names;
    alias_names.push_back("SIMPLE_STAT");
    alias_names.push_back("VARIANCE");
	omd_RequestGroup_ChainQueryGroup_set_chain_query_aliases(chain_query,alias_names);

    // Set time interval properties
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
   	chain_query.set_time_interval_properties(time_interval_properties);

    // Set symbols to query
    omd_RequestGroup_ChainQueryGroup_set_symbol_names(chain_query,symbols);

    // Set symbol date
	chain_query.set_symbol_date(symbol_date);

    // Set start and end time
    chain_query.set_start_time(omd::timeval_t(start ,0));
    chain_query.set_end_time(omd::timeval_t(end ,0));

    // Create user callback object
	InfoCallback cb(timezone.c_str());

    // Evaluate query
	omd::RequestGroup::process_chain_queries(chain_query, cb, conn);

    // Disconnect
    conn.disconnect(); 
}

//================================================================
//
// Function int main(int argc, const char* argv[])
// Defines the entry point for the console application.
//
//================================================================

  const char* usage = "Usage: ChainQueryExample.exe OPTION ...\n\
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
        std::cout << "start = " << value << std::endl;
        value = options.getValue("end");
        omd::OT_int64 end = ExampleUtil::string2Secs(value,timezone.c_str());
        std::cout << "end = " << value << std::endl;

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

