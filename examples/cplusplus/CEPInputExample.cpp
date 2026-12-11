//################################################################
//
//      CEPInputExample.cpp
//
// This example illustrates how to inject ticks directly into OneTck analytics
//
// Command line arguments:
//    -context           - Context name. Database name is looked up in this context.
//    -symbol            - Space separated list of symbols to query. 
//    -start             - Start time of the query in form YYYYMMDDhhmmss.
//    -end               - End time of the query in form YYYYMMDDhhmmss.
//	  -filename			 - Path to input file
// 
// NOTE: 
//    Input file should be in CSV format. Below is the example
// 
//			#TIMESTAMP,PRICE
//			1070250900,24.0
//			1070250901,24.2
//			1070250902,24.4
//			1070250903,24.6
//			1070250904,24.8
//			1070250905,25.0
//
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
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <cctype>


struct tick_data_t;
void parse_input_file(std::string const& filename, std::vector<std::string>& field_names, std::vector<tick_data_t>& ticks);

void submit_ticks_to_request_group_from_file(omd::Connection& conn
	, omd::RequestGroup& request_group
	, std::string const& filename
	, std::string const& symbol
);

//================================================================
//
// Function chain_query_example
//
//    context           - Context name. Database name is looked up in this context.
//    symbol            - Symbol name to query.
//    filename          - Input file path.
//    start             - Start time of the query in GMT seconds.
//    end               - End time of the query in GMT seconds.
//================================================================

void chain_query_example(std::string const& context,
                    std::string const& symbol,
                    std::string const& filename,
                    omd::OT_int64 start,
                    omd::OT_int64 end)
{
	std::cout << "Running chain query example\n";
	std::cout << "================================================================\n";
    // Connect to context as logged in user. 
	omd::Connection conn;
    conn.connect(context.c_str());

    // Create object to evaluate chain query
    omd::RequestGroup::ChainQueryGroup chain_query_group;

    // Set chain queries to process 
	std::vector<std::string> chain_queries;

    std::string query;
    query.assign("COMPUTE(COMPUTE=\"AVERAGE,MEDIAN,HIGH,LOW\",BUCKET_INTERVAL=5,BUCKET_INTERVAL_UNITS=TICKS,IS_RUNNING_AGGR=false,PARTIAL_BUCKET_HANDLING=AS_SEPARATE_BUCKET)");
    query.append(" , ADD_FIELD(FIELD=RANGE,VALUE=\"HIGH.VALUE-LOW.VALUE\")"); 
    query.append(" , RENAME_FIELDS(RENAME_FIELDS=\"AVERAGE.VALUE=AVERAGE,MEDIAN.VALUE=MEDIAN\")"); 
    query.append(" , PASSTHROUGH(FIELDS=\"AVERAGE,MEDIAN,RANGE\",GO_BACK_TO_FIRST_TICK=0);TRD");

    chain_queries.push_back(query);

    omd_RequestGroup_ChainQueryGroup_set_chain_queries(chain_query_group, chain_queries);

    // Set aliases
	std::vector<std::string> alias_names;
    alias_names.push_back("SIMPLE_STAT");
	omd_RequestGroup_ChainQueryGroup_set_chain_query_aliases(chain_query_group, alias_names);

    // Set symbols to query
	std::vector<std::string> symbol_names = { symbol };
    omd_RequestGroup_ChainQueryGroup_set_symbol_names(chain_query_group, symbol_names);

    // Set start and end time
    chain_query_group.set_start_time(omd::timeval_t(start ,0));
    chain_query_group.set_end_time(omd::timeval_t(end ,0));

    // Create user callback object
	InfoCallback cb("GMT");

    omd::RequestGroup request_group;
    omd::RequestGroup::convert_chain_queries_into_request_group(chain_query_group, &request_group, cb, conn);

	submit_ticks_to_request_group_from_file(conn, request_group, filename, symbol);

    // Disconnect
    conn.disconnect(); 
	std::cout << "================================================================\n\n\n";

}

//================================================================
//
// Function sql_query_example
//
//    context           - Context name. Database name is looked up in this context.
//    symbol            - Symbol name to query.
//    filename          - Input file path.
//    start             - Start time of the query in YYYYMMDDHHmmss format.
//    end               - End time of the query in YYYYMMDDHHmmss format.
//================================================================
void sql_query_example(std::string const& context,
	std::string const& symbol,
	std::string const& filename,
	std::string const& start,
	std::string const& end)
{
	std::cout << "Running SQL query example\n";
	std::cout << "================================================================\n";

	// Connect to context as logged in user.
	omd::Connection conn;
	conn.connect(context.c_str());

	// Set sql queries to process 
	std::vector<std::string> sql_queries;

	std::string query;
	query.append("SELECT AVERAGE,MEDIAN,RANGE FROM OTQ_CHAIN.\"");

	query.append("COMPUTE(COMPUTE='AVERAGE,MEDIAN,HIGH,LOW',BUCKET_INTERVAL=5,BUCKET_INTERVAL_UNITS=TICKS,IS_RUNNING_AGGR=false,PARTIAL_BUCKET_HANDLING=AS_SEPARATE_BUCKET)");
	query.append(" , ADD_FIELD(FIELD=RANGE,VALUE='HIGH.VALUE-LOW.VALUE')");
	query.append(" , RENAME_FIELDS(RENAME_FIELDS='AVERAGE.VALUE=AVERAGE,MEDIAN.VALUE=MEDIAN')");
	query.append(" , PASSTHROUGH(FIELDS='AVERAGE,MEDIAN,RANGE',GO_BACK_TO_FIRST_TICK=0);TRD");
	query.append("\"");
	query.append(" WHERE symbol_name = '" + symbol + "'");
	query.append(" AND start_time = " + start);
	query.append(" AND end_time = " + end);


	sql_queries.push_back(query);

	omd::RequestGroup::SqlQueryGroup sql_query_group;
	sql_query_group.set_sql_queries(sql_queries);

	// Set aliases
	std::vector<std::string> alias_names;
	alias_names.push_back("SIMPLE_STAT");
	sql_query_group.set_sql_query_aliases(alias_names);

	// Create user callback object
	InfoCallback cb("GMT");

	omd::RequestGroup request_group;
	omd::RequestGroup::convert_sql_queries_into_request_group(sql_query_group, &request_group, cb, conn);

	omd::StoredProc stored_proc;
	request_group.create_stored_proc(stored_proc, conn);
	omd::CEPInput* input = stored_proc.expose_cep_input();

	submit_ticks_to_request_group_from_file(conn, request_group, filename, symbol);

	// Disconnect
	conn.disconnect();
	std::cout << "================================================================\n\n\n";

}

//================================================================
//
// Function int main(int argc, const char* argv[])
// Defines the entry point for the console application.
//
//================================================================

  const char* usage = "Usage: CEPInputExample.exe OPTION ...\n\
  [-context <context_name>]\n\
  -symbol <symbol>\n\
  -start <YYYYMMDDhhmmss>\n\
  -end <YYYYMMDDhhmmss\n\
  [-filename <input_filename>]\n";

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
        std::cout << "context = " << context << std::endl;

        // Processing symbol
        std::string symbol = options.getValue("symbol");
        std::cout << "symbol = " << symbol << std::endl;

		// Processing filename
		std::string filename = options.getValue("filename");
		std::cout << "filename = " << filename << std::endl;

        // Processing start and end time
        std::string start_str = options.getValue("start");
        omd::OT_int64 start = ExampleUtil::string2Secs(start_str, "GMT");
        std::cout << "start = " << start_str << std::endl;
		std::string end_str = options.getValue("end");
        omd::OT_int64 end = ExampleUtil::string2Secs(end_str, "GMT");
        std::cout << "end = " << end_str << std::endl;

        std::cout << std::endl;
		// Initialize OneTick API
		//--------------------------------------------------------------------------------------------
		omd::OneTickLib lib(NULL);
		ONE_TICK_LIB_VERSION_CHECK

		chain_query_example(context, symbol, filename, start, end);
		sql_query_example(context, symbol, filename, start_str, end_str);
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



struct tick_data_t
{
	omd::timeval_t timestamp;
	std::vector<double> field_values;
};

void parse_input_file(std::string const& filename, std::vector<std::string>& field_names, std::vector<tick_data_t>& ticks)
{
	std::ifstream file(filename);

	if (!file.is_open())
		throw std::invalid_argument("Error: Cannot open file " + filename);

	std::vector<omd::OT_int64> timestamps;
	std::vector<std::vector<double>> field_values;
	bool title_line_parsed = false;

	std::string line;

	auto is_space = [](std::string const& token)
	{
		for (int i = 0; i < token.size(); ++i)
		{
			if (!std::isspace(token[i]))
				return false;
		}
		return true;
	};

	while (std::getline(file, line)) {

		if (line.empty()) continue;
		if (title_line_parsed && line[0] == '#') continue;

		if (!title_line_parsed && line[0] == '#')
		{
			std::stringstream ss(line);
			std::string token;
			std::getline(ss, token, ',');

			if (token != "#TIMESTAMP")
				throw std::invalid_argument("Error: failed to parse title line \"" + line + "\": the first column name should be TIMESTAMP");
			while (std::getline(ss, token, ','))
			{
				if (!is_space(token))
					field_names.push_back(token);
			}
			if (field_names.empty())
				throw std::invalid_argument("Error: failed to parse file " + filename + ": there should be at least two columns");

			title_line_parsed = true;
			continue;
		}

		if (!title_line_parsed)
			throw std::invalid_argument("Error: failed to parse file " + filename + ": the first line should be title line");


		std::stringstream ss(line);
		std::string token;

		if (!std::getline(ss, token, ','))
			throw std::invalid_argument("Error: failed to parse line \"" + line + "\"");

		long long timestamp = std::stoll(token);

		std::vector<double> row;
		while (std::getline(ss, token, ','))
		{
			if (!is_space(token))
				row.push_back(std::stod(token));
		}

		if (row.size() != field_names.size())
			throw std::invalid_argument("Error: failed to parse line \"" + line + "\": invalid number of columns");

		timestamps.push_back(timestamp);
		field_values.push_back(row);
	}

	for (size_t i = 0; i < field_values.size(); i++)
	{
		tick_data_t tick_data;
		tick_data.timestamp = omd::timeval_t(timestamps[i], 0);
		tick_data.field_values = field_values[i];
		ticks.push_back(tick_data);
	}

}

void submit_ticks_to_request_group_from_file(omd::Connection& conn
	, omd::RequestGroup& request_group
	, std::string const& filename
	, std::string const& symbol
)
{
	omd::StoredProc stored_proc;
	request_group.create_stored_proc(stored_proc, conn);
	omd::CEPInput* input = stored_proc.expose_cep_input();

	std::vector<std::string> field_names;
	std::vector<tick_data_t> ticks;

	parse_input_file(filename, field_names, ticks);

	omd::TickDescriptorDynamic tick_descriptor("trd", false);
	for (auto const& field_name : field_names)
	{
		tick_descriptor.add_field(field_name.c_str(), omd::DataType::TYPE_DOUBLE);
	}

	omd::CEPInput::TickDescriptorHandle handle = input->submit_tick_descriptor(tick_descriptor);

	for (size_t i = 0; i < ticks.size(); ++i)
	{
		omd::DynamicTick tick_to_submit(handle);
		std::vector<double> const& field_values = ticks[i].field_values;

		for (size_t j = 0; j < field_names.size(); ++j)
		{
			tick_to_submit.set_value(field_names[j].c_str(), field_values[j]);
		}
		input->submit_tick(symbol.c_str(), ticks[i].timestamp, tick_to_submit);
	}

	// Inform analytics that there will be no more events for this time series
	input->done();
}
