//################################################################
//
//      tr_news_reader.cpp
//
// This example illustrates querying Thomson Reuters news data 
// from OneTick database.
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
//    -debug             - Print debug statement to show progress in processing callbacks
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

#include <iostream>
#include <sstream>
#include <fstream>
#include <algorithm>

#ifdef WIN32

#include <windows.h>

#define snprintf _snprintf

#endif // WIN32

class NewsTickCallback : public omd::EventProcessor::OutputCallback
{
    //------------------------------------------------------------
    // Member data.
    //------------------------------------------------------------

    // Object name
    std::string name;

    // Label
    std::string label;

    /// Name of current symbol 
    std::string symbol;

    std::string dump_field;

    bool debug;

    //------------------------------------------------------------
    // Construction, destruction, initialization.
    //------------------------------------------------------------

    public:
    NewsTickCallback(const std::string& name_param, const std::string& dump_field_param, bool debug_param)
        : name(name_param)
          , dump_field(dump_field_param)
          , debug(debug_param)
    {
        if(!name.empty())
        {
            name.append(": ");
        }
    }

    ~NewsTickCallback(){};

    private:

    /// private copy constructor
    NewsTickCallback(const NewsTickCallback&);
    /// private assignment operator
    NewsTickCallback& operator = (const NewsTickCallback&);				

    //------------------------------------------------------------
    // Overriden methods.
    //------------------------------------------------------------

    /// Create a new instance of a callback object
    //------------------------------------------------------------
    omd::EventProcessor::OutputCallback* replicate() const
    {
        NewsTickCallback *cb = new NewsTickCallback(this->name, this->dump_field, this->debug);
        return cb;
    }

    // Destroy an instance of a callback 
    //------------------------------------------------------------
    void destroy()
    {
        delete this;
    }

    // Assign label to this callback object  
    //------------------------------------------------------------
    void process_callback_label (char const *l)
    {
        label.assign(l);
        if (this->debug)
        {
            std::cout << name << "Processing callback label " << label << std::endl;
        }
        if(!label.empty())
        {
            label.append(": ");
        }
    }

    // Report name of security which ticks are processed 
    //------------------------------------------------------------
    void process_symbol_name(char const* symbol_name)
    {
        if (this->debug)
        {
            std::cout << name << label << "Processing symbol name: " << symbol_name << std::endl;
        }
        symbol.assign(symbol_name);
    }

    //	Process tick descriptor
    //------------------------------------------------------------
    void process_tick_descriptor(const omd::TickDescriptor & tick_descriptor)
    {
        if (this->debug)
        {
            std::cout << name << label << "Processing tick descriptor: " << std::endl;
        }
    }

    // Process tick.
    //------------------------------------------------------------
    void process_event(const omd::Tick& tick, const omd::timeval_t& time)
    {
        //std::string strt = ExampleUtil::secs2String(time.tv_sec, time.tv_usec/1000, timezone.c_str());
        if (this->debug)
        {
            std::cout << name << label << "Processing tick: " << " " << symbol << std::endl;
        }

        std::string str;

        if (this->dump_field.size())
        {
            tick.field_as_string(this->dump_field.c_str(), str);
            std::cout << str << std::endl;
            return;
        }

        // field MRN_SRC       varstring  = ( get 12215 )
        tick.field_as_string("MRN_SRC", str);
        std::cout << "MRN_SRC: " << str << std::endl;

        // field GUID          varstring  = ( get 4271 )
        tick.field_as_string("GUID", str);
        std::cout << "GUID: " << str << std::endl;

        // field STORY         varstring  = ( get -12020 )
        tick.field_as_string("STORY", str);
        std::cout << "STORY: " << std::endl;
        {
            // pretty print the story ?
            int c;
            for (const char* p = str.c_str(); (c = (unsigned char)*p) != 0; p++)
            {
                if (isprint(c) || isspace(c))
                {
                    fputc(c, stdout);
                }
                else
                {
                    fprintf(stdout, "<%d>", c);
                }
            }
        }
        std::cout << std::endl;

        // field AUDIENCES     varstring  = ( get -12021 )
        tick.field_as_string("AUDIENCES", str);
        std::cout << "AUDIENCES: " << str << std::endl;

        // field SUBJECTS      varstring  = ( get -12022 )
        tick.field_as_string("SUBJECTS", str);
        std::cout << "SUBJECTS: " << str << std::endl;

        // field TIMACT        timeoffset = ( get 4148 )
        {
            int type = tick.get_type("TIMACT");
            if (type == omd::DataType::TYPE_MSEC_DAY_OFFSET)
            {
                int msec_offset = tick.get_int("TIMACT");
                std::ostringstream os;
                int hour = msec_offset/(60*60*1000);
                int rem = msec_offset%(60*60*1000);
                int min = rem/(60*1000);
                rem = rem%(60*1000);
                int sec = rem/1000;
                int msec = rem%1000;

                char buf[80];
                snprintf(buf, sizeof(buf), "%02d:%02d:%02d.%03d", hour, min, sec, msec);
                str = buf;
            }
            else
            {
                tick.field_as_string("TIMACT", str);
            }
            std::cout << "TIMACT: " << str << std::endl;
        }

        // field ACTIV_DATE    string[11] = ( get 17 )
        tick.field_as_string("ACTIV_DATE", str);
        std::cout << "ACTIV_DATE: " << str << std::endl;

        // field MRN_TYPE      string[16] = ( get 8593 )
        tick.field_as_string("MRN_TYPE", str);
        std::cout << "MRN_TYPE: " << str << std::endl;

        // field MRN_V_MAJ     string[4]  = ( get 8506 )
        tick.field_as_string("MRN_V_MAJ", str);
        std::cout << "MRN_V_MAJ: " << str << std::endl;

        // field MRN_V_MIN     string[10] = ( get 11787 )
        tick.field_as_string("MRN_V_MIN", str);
        std::cout << "MRN_V_MIN: " << str << std::endl;

        std::cout << "------------------------------" << std::endl;
    }

    // Called after all the ticks were submitted
    //------------------------------------------------------------
    void done()
    {
        if (this->debug)
        {
            std::cout << name << label << "Done: " << symbol << std::endl;
        }
    }

    // Error processing
    //------------------------------------------------------------
    void  process_error (int error_code, char const *error_msg)
    {
        if (this->debug)
        {
            std::cout << name << "Processing error: " << error_code << " " << error_msg << std::endl;
        }
    }
};

//================================================================
//
// Function NewsReaderExample
//
// options - command line options
//================================================================

void NewsReaderExample(const ExampleUtil::CmdLine& options)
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

    // Processing symbols
    std::string val;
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

    // Processing "dump_field" option
    std::string dump_field_param = options.getValue("dump_field", "");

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

        std::cout << std::endl;
    }

    NewsTickCallback cb("", dump_field_param, debug_flag);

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

const char* usage = "Usage: tr_news_reader.exe OPTION ...\n\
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

        NewsReaderExample(options);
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

