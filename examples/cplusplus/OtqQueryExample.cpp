//################################################################
//
//      OtqQueryExample.cpp
//
// This example illustrates how to construct, modify and evaluate
// the query from the existing OTQ file.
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
//    -params            - Space separated list of name/value pairs for otq variables. 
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
#include "InfoCallback.h"

#include <iostream>
#include <sstream>
#include <fstream>
#include <algorithm>

//================================================================
//
// Function OtqQueryExample
// Construct,modify and evaluate the query from the existing OTQ file.
//
// options - command line options
//================================================================

void OtqQueryExample(const ExampleUtil::CmdLine& options)
{
    // Initialize OneTick API
    omd::OneTickLib lib(NULL);
	ONE_TICK_LIB_VERSION_CHECK

   // Connect to context as logged in user. "DEFAULT" context is used if not set in command line. 
	std::string context = options.getValue("context", "DEFAULT");
    std::cout << "context = " << context <<std::endl;
	omd::Connection conn;
    conn.connect(context);

    // Receive option timezone from command line
    std::string timezone = options.getValue("timezone", "GMT");
    std::cout << "timezone = " << timezone <<std::endl;

    // Create object to evaluate query from OTQ file
    std::string value = options.getValue("otq_file");
    std::cout << "otq_file = " << value <<std::endl;
	omd::OtqQuery otq_query(value.c_str());
	otq_query.parse(context.c_str());

    // Create user callback object
	InfoCallback cb(timezone);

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

    if(!symbols.empty())
    {
        otq_query.set_symbols(symbols);
    }

    // Processing symbol date
    value = options.getValue("symbol_date", "");
    if(!value.empty())
    {
        std::cout << "symbol_date = " << value <<std::endl;
        otq_query.set_symbol_date(atoi(value.c_str()));
    }

    // Processing start and end time
    time_t sec=0;
    value = options.getValue("start", "");
    if(!value.empty())
    {
        std::cout << "start = " << value <<std::endl;
        if (value.compare("now") == 0)
        {
            otq_query.set_start_time(omd::timeval_t::create_special_time(20150101,omd::timeval_t::TIME_NOW));
        }
        else
        {
            otq_query.set_start_time( omd::timeval_t(ExampleUtil::string2Secs(value,timezone.c_str()) ,0) );
        }
    }
    value = options.getValue("end", "");
    if(!value.empty())
    {
        std::cout << "end = " << value << std::endl;
        otq_query.set_end_time(omd::timeval_t(ExampleUtil::string2Secs(value,timezone.c_str()) ,0));
    }

    // Processing "apply_times_daily" option
    value = options.getValue("apply_times_daily", "");
    if(!value.empty())
    {
        std::transform(value.begin(), value.end(), value.begin(), (int(*)(int)) tolower);
        if( value.compare("true") == 0 )
        {
            std::cout << "apply_times_daily = true\n";
            otq_query.set_apply_times_daily_flag(true, timezone.c_str());
        }
        else if( value.compare("false") == 0 )
        {
            std::cout << "apply_times_daily = false\n";
            otq_query.set_apply_times_daily_flag(false, timezone.c_str());
        }
        else
        {
            std::stringstream s;
			s << "Invalid value " << value << " for option apply_times_daily";
            throw ExampleUtil::Exception(s.str());
        }

    }

    bool receive_stitch_event_flag = false;
    value = options.getValue("receive_stitch_event", "");
    if(!value.empty())
    {
        std::transform(value.begin(), value.end(), value.begin(), (int(*)(int)) tolower);
        if( value.compare("true") == 0 )
        {
            std::cout << "receive_stitch_event = true\n";
            receive_stitch_event_flag = true;
        }
        else if( value.compare("false") == 0 )
        {
            std::cout << "receive_stitch_event = false\n";
            receive_stitch_event_flag = false;
        }
        else
        {
            std::stringstream s;
			s << "Invalid value " << value << " for option receive_stitch_event";
            throw ExampleUtil::Exception(s.str());
        }
    }

    // Processing "running query" option
    value = options.getValue("running_query", "");
    if(!value.empty())
    {
        std::transform(value.begin(), value.end(), value.begin(), (int(*)(int)) tolower);
        if( value.compare("true") == 0 )
        {
            std::cout << "running_query = true\n";
   			omd::RequestGroup::TimeIntervalProperties::RunningQueryProperties running_query_properties;
			if (receive_stitch_event_flag)
			{
				running_query_properties.set_send_stitch_event_flag(true);
			}
			otq_query.set_running_query_properties(true,running_query_properties);
        }
        else if( value.compare("false") == 0 )
        {
            std::cout << "running_query = false\n";
   			omd::RequestGroup::TimeIntervalProperties::RunningQueryProperties running_query_properties;
			otq_query.set_running_query_properties(false,running_query_properties);
        }
        else
        {
            std::stringstream s;
			s << "Invalid value " << value << " for option running_query";
            throw ExampleUtil::Exception(s.str());
        }

    }

    // Processing query parameters
    n_val = options.getParam("param", false);
    if(n_val>0)
    {
        std::cout << "param =";
        omd::RequestGroup::otq_parameters_t params;
        for(int i=0; i<n_val; ++i)
        {
            value = options.getValue("param", i);
            std::string::size_type index = value.find('=');
            if( index != std::string::npos )
            {
                params[omd::OT_string(value.c_str(),index)] = omd::OT_string(value.c_str()+index+1);
                std::cout << " " << std::string(value,0,index) << "=" << std::string(value,index+1);
            }
            else
            {
                std::stringstream s;
    			s << "Invalid value " << value << " for option param";
                throw ExampleUtil::Exception(s.str());
            }

        }
        otq_query.set_otq_parameters(params);
        std::cout << std::endl;
    }
    std::cout << std::endl;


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

  const char* usage = "Usage: OtqQueryExample.exe OPTION ...\n\
  -otq_file <otq_file_name>\n\
  [-context <context_name>]\n\
  [-symbol_file <symbol file>]\n\
  [-symbol	<symbol1 symbol2 ...>]\n\
  [-symbol_date <YYYYMMDD>]\n\
  [-param <name1=value1 name2=value2 ...>]\n\
  [-start <YYYYMMDDhhmmss>]\n\
  [-end <YYYYMMDDhhmmss\n\
  [-timezone <timezone_name>]\n\
  [-apply_times_daily <true/false>]\n\
  [-running_query <true/false>]\n\
  [-receive_stitch_event <true/false>]\n\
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
			std::cout << usage;
			return EXIT_SUCCESS;
		}

        std::cout << "Options:\n";

        OtqQueryExample(options);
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

