//################################################################
//
//      page_viewer.cpp
//
// This example illustrates querying Reuters page data from OneTick database.
//
// Command line arguments:
//    -otq_file          - Name of one tick query file.
//    -context           - Context name. Database name is looked up in this context.
//    -symbol_file       - Name of file that contain list of symbols to query. Individual symbols can be commented out by #. 
//    -symbol            - Space separated list of symbols to query. 
//    -symbol_date       - Date when queried securities had the specified names in form YYYYMMDD.
//    -start             - Start time of the query in form YYYYMMDDhhmmss.
//    -end               - End time of the query in form YYYYMMDDhhmmss.
//    -timezone          - Timezone of start and end time. Output times also will be shown in this timezone.
//    -apply_times_daily - If 'true', invoke the query multiple times, once for each day. 
//    -running_query     - If 'true', specified that the query is running (CEP) query.
//    -receive_stitch_event - If 'true', set option for server to send data quality event indicating stitch 
//                          between historical and realtime ticks in case of CEP query. 
//    -param             - Space separated list of name=value pairs for otq variables.
//    -row_field_name_prefix  - Suffix for row fields e.g. "row_" . The row field names will be constructed using row_<n> starting from n = 1
//    -debug             - Print debug statement to show progress in processing callbacks
//    -page_separator    - String to separate pages
//
//################################################################

#pragma warning (disable:4251)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "client_lib/onetick.h"
#include "client_lib/OneTickLibVersionCheck.h"

#include "ExampleUtil.h"
#include "PageInfoCallback.h"

#include <iostream>
#include <sstream>
#include <fstream>
#include <algorithm>

//================================================================
//
// Function PageViewerExample
//
// options - command line options
//================================================================

void PageViewerExample(const ExampleUtil::CmdLine& options)
{
    // Initialize OneTick API
    omd::OneTickLib lib(NULL);
	ONE_TICK_LIB_VERSION_CHECK

   // Connect to context as logged in user. "DEFAULT" context is used if not set in command line. 
	std::string context = options.getValue("context", "DEFAULT");
	omd::Connection conn;
    conn.connect(context);

    // Receive option timezone from command line
    std::string timezone = options.getValue("timezone", "GMT");

    // Create object to evaluate query from OTQ file
    std::string otq_file = options.getValue("otq_file");
	omd::OtqQuery otq_query(otq_file.c_str());
	otq_query.parse(context.c_str());

    std::string row_field_name_prefix = "row_";
    std::string val = options.getValue("row_field_name_prefix", "");
    if(!val.empty())
    {
        row_field_name_prefix = val;
    }

    std::string page_separator = options.getValue("page_separator", "--------");

    // Processing symbols
	std::vector<std::string> symbols;

    // From command line
    int n_val = options.getParam("symbol", false);
    if(n_val>0)
    {
        for(int i=0; i<n_val; ++i)
        {
            val = options.getValue("symbol", i);
	        symbols.push_back(val);
        }
    }

    // From symbol file
    std::string symbol_file = options.getValue("symbol_file", "");
    if(!symbol_file.empty())
    {
        std::ifstream ifs(symbol_file.c_str(),std::ios::in);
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
             s << "Error opening symbol file: " << symbol_file;
             throw ExampleUtil::Exception(s.str());
        }
    }

    if(!symbols.empty())
    {
        otq_query.set_symbols(symbols);
    }

    // Processing symbol date
    std::string symbol_date = options.getValue("symbol_date", "");
    if(!symbol_date.empty())
    {
        otq_query.set_symbol_date(atoi(symbol_date.c_str()));
    }

    // Processing start and end time
    time_t sec=0;
    std::string start_time = options.getValue("start", "");
    if(!start_time.empty())
    {
        otq_query.set_start_time( omd::timeval_t(ExampleUtil::string2Secs(start_time,timezone.c_str()) ,0) );
    }
    std::string end_time = options.getValue("end", "");
    if(!end_time.empty())
    {
        otq_query.set_end_time(omd::timeval_t(ExampleUtil::string2Secs(end_time,timezone.c_str()) ,0));
    }

    // Processing "running query" option
    bool running_query_flag = false;
    std::string running_query_param = options.getValue("running_query", "");
    if(!running_query_param.empty())
    {
        std::transform(running_query_param.begin(), running_query_param.end(), running_query_param.begin(), (int(*)(int)) tolower);
        if( running_query_param.compare("true") == 0 )
        {
            running_query_flag = true;
   			omd::RequestGroup::TimeIntervalProperties::RunningQueryProperties running_query_properties;
			otq_query.set_running_query_properties(true,running_query_properties);
        }
        else if( running_query_param.compare("false") == 0 )
        {
            running_query_flag = false;
   			omd::RequestGroup::TimeIntervalProperties::RunningQueryProperties running_query_properties;
			otq_query.set_running_query_properties(false,running_query_properties);
        }
        else
        {
            std::stringstream s;
			s << "Invalid value " << running_query_param << " for option running_query";
            throw ExampleUtil::Exception(s.str());
        }
    }

    // Processing "debug" option
    bool debug_flag = false;
    std::string debug_param = options.getValue("debug", "");
    if(!debug_param.empty())
    {
        std::transform(debug_param.begin(), debug_param.end(), debug_param.begin(), (int(*)(int)) tolower);
        if( debug_param.compare("true") == 0 )
        {
            debug_flag = true;
        }
        else if( debug_param.compare("false") == 0 )
        {
            debug_flag = false;
        }
        else
        {
            std::stringstream s;
			s << "Invalid value " << debug_param << " for option debug";
            throw ExampleUtil::Exception(s.str());
        }
    }

    // Processing query parameters
    std::stringstream param_ss;
    n_val = options.getParam("param", false);
    if(n_val>0)
    {
        omd::RequestGroup::otq_parameters_t params;
        for(int i=0; i<n_val; ++i)
        {
            val = options.getValue("param", i);
            std::string::size_type index = val.find('=');
            if( index != std::string::npos )
            {
                params.insert( omd::RequestGroup::otq_parameters_t::value_type(std::string(val,0,index), std::string(val,index+1)) );
                param_ss << " " << std::string(val,0,index) << "=" << std::string(val,index+1);
            }
            else
            {
                std::stringstream s;
    			s << "Invalid value " << val << " for option param";
                throw ExampleUtil::Exception(s.str());
            }

        }
        otq_query.set_otq_parameters(params);
    }

    if (debug_flag)
    {
        std::cout << "Params:" << std::endl;
        std::cout << " context = " << context << std::endl;
        std::cout << " otq_file = " << otq_file << std::endl;
        std::cout << " row_field_name_prefix = " << row_field_name_prefix << std::endl;

        if (symbol_file.size())
        {
            std::cout << " symbol_file = " << symbol_file << std::endl;
        }
        else if (symbols.size())
        {
            std::cout << " symbol =";
            for(int i=0; i<n_val; ++i)
            {
                std::cout << symbols[i] << " ";
            }

            std::cout << std::endl;
        }

        std::cout << " start = " << start_time << std::endl;
        std::cout << " end = " << end_time << std::endl;
        std::cout << " timezone = " << timezone << std::endl;
        std::cout << " symbol_date = " << symbol_date <<std::endl;
        if (running_query_param.size())
        {
            std::cout << " running_query = " << (running_query_flag ? "true":"false");
        }
        if (param_ss.str().size())
        {
            std::cout << " param = " << param_ss.str() <<std::endl;
        }
        std::cout << " page_separator = " << page_separator;

        std::cout << std::endl;
    }

	PageInfoCallback cb("", timezone, row_field_name_prefix, page_separator, debug_flag);

    // Evaluate query
	omd::RequestGroup::process_otq_file(otq_query, cb, conn);

    // Disconnect
    conn.disconnect(); 
}

//================================================================
//
// Function int main(int argc, const char* argv[])
// Defines the entry point for the console application.
//
//================================================================

  const char* usage = "Usage: page_viewer.exe OPTION ...\n\
  -otq_file <otq_file_name>\n\
  [-context <context_name>]\n\
  [-symbol_file <symbol file>]\n\
  [-symbol <symbol1> -symbol <symbol2>]\n\
  [-symbol_date <YYYYMMDD>]\n\
  [-param <name1=value1> -param <name2=value2>]\n\
  [-start <YYYYMMDDhhmmss>]\n\
  [-end <YYYYMMDDhhmmss\n\
  [-timezone <timezone_name>]\n\
  [-running_query <true/false>]\n\
  [-row_field_name_prefix <string>]\n\
  [-page_separator <string>]\n\
  [-debug <true/false>]\n\
  [-help]\n\
All optional parameters are taken from OTQ file if not set\n";

int main(int argc, const char* argv[])
{
	try
	{
        // Parsing command line
		ExampleUtil::CmdLine options(argc,argv);

        // Processing help option
		if(options.getParam("help", false) >= 0)
		{
			std::cerr << usage;
			return EXIT_SUCCESS;
		}

        PageViewerExample(options);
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

