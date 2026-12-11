#include "client_lib/onetick.h"
#include "client_lib/OneTickPartitionerModule.h"
#include "client_lib/OneTickLibVersionCheck.h"


#include <fstream>
#include <cstdio>
#include <sstream>
#include <iterator>

/*
This example implements a simple virtual database partitioner module to demonstrate
OneTick partitioning API. With this API, one can develop custom partitioner modules
that could use any 3rd party to define partitioning logic.
The code using this API must be built as a shared library with name that has '_partitioner' ending.
Our applications will load the shared library and call methods from library as needed.

To run this example,
- Build this code as shared library using command specified in README.txt
- copy the resulted custom_partitioner.dll or (custom_partitioner.so, depending on system) to "\bin" directory of your OneTick distribution
e.g. OMD\one_market_data\one_tick\bin
- configure you virtual database section to have PARTITIONING_METHOD="custom" (see "docs\virtual_databases.html" document)
and add CONFIG_FILE="<path to config file>" parameter in TIME_INTERVAL tag.
- for each MAPPING_PARAMS section specify PARTITION=<partition name> DB_NAME="<db name> attributes and you are done.
- Now you can execute a query against your virtual database and it will do partitioning according to your custom logic that you
can write in get_partition_name() method.
*/

template<typename Out>
void split(const std::string &s, char delim, Out result) {
	std::stringstream ss(s);
	std::string item;
	while (std::getline(ss, item, delim)) {
		*(result++) = item;
	}
}

std::vector<std::string> split(const std::string &s, char delim) {
	std::vector<std::string> elems;
	split(s, delim, std::back_inserter(elems));
	return elems;
}

#define MAX_ERROR_LENGTH 256

class CustomPartitionerModule : public omd::PartitionerModule
{
	typedef std::map<std::pair<std::string, std::string>, std::string> partitioning_info_t;
	partitioning_info_t partitioning_info;

public:
	CustomPartitionerModule(const char *db_name, const char *config_file_path) :omd::PartitionerModule(db_name)
	{
		/*
		 * This module does simple partitioning. It reads configuration file,
		 * where each line stores <symbol>,<username>,<partition_name> triple.
		 * Each line specifies partition name for a specific symbol and username.
		 */
		std::ifstream f(config_file_path);
		if (!f)
		{
			char error_buffer[MAX_ERROR_LENGTH] = { 0 };
			sprintf(error_buffer, "failed to read format configuration file %s", config_file_path);
			throw omd::Exception(error_buffer);
		}

		int cnt = 0;
		
		std::string line;
		while (std::getline(f, line))
		{
			++cnt;

			// Handle windows config files under unix.
			if (line.size() && line[line.size() - 1] == '\r')
				line.resize(line.size() - 1);
			if (line.empty())
				continue;
			if (line[0] == '#')
				continue;
			
			std::vector<std::string> tokens = split(line, ',');
			if (tokens.size() != 3)
			{
				char error_buffer[MAX_ERROR_LENGTH] = { 0 };
				sprintf(error_buffer, "invalid line, there must be 3 comma separated strings on a line:  %s at %s:%d", line.c_str(), config_file_path, cnt);
				throw omd::Exception(error_buffer);
			}

			partitioning_info[std::make_pair(tokens[0], tokens[1])] = tokens[2];
		}
	}
	virtual const char *get_partition_name(const char *symbol, const char *username) const
	{
		std::pair<std::string, std::string> key(symbol, username);
		partitioning_info_t::const_iterator it = partitioning_info.find(key);
		if (it != partitioning_info.end())
			return it->second.c_str();
		return NULL;
	}
};

extern "C" _OMD_USER_DLL_ENTRY_POINT omd::PartitionerModule *register_partitioner_module(const char *db_name, const char *config_file_path)
{
	ONE_TICK_LIB_VERSION_CHECK_FOR_MODULE(__FILE__);
	return new CustomPartitionerModule(db_name, config_file_path);
}
