#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <exception>
#include <stdexcept>
#include <iostream>
#include <string>
#include <time.h>
#include <vector>

#include "client_lib/onetick.h"
#include "client_lib/OneTickLibVersionCheck.h"


namespace
{
int global_date=0;
std::string global_database_name;
std::string global_config_file_name;
std::string global_context_name;
};


void main_func(int date,char const *database_name,char const *config_file_name,char const *context_name);
void shutdown_server(char const *server_location,char const *context_name);
static void parse_options(int argc, char const * const *argv);
static void usage(char const *program_name);

int main (int argc, char const * const *argv)
{
	try
	{
		parse_options(argc,argv);
		char const *config_file_name=global_config_file_name.c_str();
		if (config_file_name[0]==0)
		{
			config_file_name=NULL;
		}
		char const *context_name=global_context_name.c_str();
		if (context_name[0]==0)
		{
			context_name="DEFAULT";
		}
		main_func(global_date,global_database_name.c_str(),config_file_name,context_name);
	}
	catch (omd::Exception const & error)
	{
		std::cerr << "Exception was thrown: " << error.what();
		exit (EXIT_FAILURE);
	}
	catch (std::exception const & error)
	{
		std::cerr << "Exception was thrown: " << error.what();
		exit (EXIT_FAILURE);
	}
	catch ( ... )
	{
		std::cerr << "Unrecognized exception was thrown" ;
		exit (EXIT_FAILURE);
	}
	exit (EXIT_SUCCESS);
	
}

//if ALLOW_REMOTE_CONTROL is set, tick server can be brought down remotely
void shutdown_server(char const *server_location,char const *context_name)
{
	omd::Connection connection;
	connection.connect(context_name); 
	omd::TickServer tick_server;
	tick_server.shutdown_server(server_location,connection);
}
void print_all_symbol_names(char const *context_name,char const *database_name,int date)
{
	omd::Connection connection;
	connection.connect(context_name); 

	omd::FunctionInfo function_info;
	omd::FunctionDescriptions function_descriptions;
	omd_FunctionInfo_get_function_descriptions(function_info,&function_descriptions,connection);
	omd::FunctionDescriptions::const_iterator function_descriptions_it=function_descriptions.begin();
	omd::FunctionDescriptions::const_iterator function_descriptions_end_it=function_descriptions.end();
	for (;function_descriptions_it!=function_descriptions_end_it;++function_descriptions_it)
	{
		printf("Function name: %s\n",function_descriptions_it->get_name());
		int num_parameter_descriptions=function_descriptions_it->get_num_parameters();
		for (int i=0;i<num_parameter_descriptions;++i)
		{
			omd::FunctionDescription::ParameterDescription const &parameter_description=function_descriptions_it->get_parameter_description(i);
			printf("parameter %s\n",parameter_description.get_name());
		}
	}
	
	omd::DbInfo db_info(context_name,database_name);

	std::list<omd::DbInfo::TickType> tick_types;
	omd_DbInfo_get_all_tick_types(db_info,connection,&tick_types);
	std::list<omd::DbInfo::TickType>::const_iterator tick_type_it=tick_types.begin();
	std::list<omd::DbInfo::TickType>::const_iterator tick_type_end_it=tick_types.end();
	for (;tick_type_it!=tick_type_end_it;++tick_type_it)
	{
		printf("tick type name %s\n",tick_type_it->get_tick_type_name());
		std::list<omd::TickField> fields;
		omd_DbInfo_TickType_get_fields(*tick_type_it,&fields);
		std::list<omd::TickField>::const_iterator field_it=fields.begin();
		std::list<omd::TickField>::const_iterator field_end_it=fields.end();
		for (;field_it!=field_end_it;++field_it)
		{
			printf("field name %s\n",field_it->get_name());
		}
	}

	omd::DbInfo::RealtimeDbStat realtime_db_stat;
	db_info.get_realtime_db_statistics(connection,&realtime_db_stat);
	if (realtime_db_stat.realtime_db_present()==true)
	{
		printf("The latest timestamp loaded into in-mempry database is %d\n",(int)realtime_db_stat.get_latest_tick_time().tv_sec);
	}

	omd::DbInfo::loaded_date_ranges_t loaded_date_ranges;
	omd_DbInfo_get_loaded_date_ranges(db_info,connection,&loaded_date_ranges);
	omd::DbInfo::loaded_date_ranges_t::const_iterator date_range_it=loaded_date_ranges.begin();
	omd::DbInfo::loaded_date_ranges_t::const_iterator date_range_end_it=loaded_date_ranges.end();
	for (;date_range_it!=date_range_end_it;++date_range_it)
	{
		printf("Database %s was loaded between %d and %d\n",database_name,date_range_it->get_start_date(),date_range_it->get_end_date());
	}

	printf("symbols for database %s\n",database_name);
	std::vector<std::string> symbol_names;
	omd_DbInfo_get_all_symbols(db_info,connection,date,&symbol_names);
	std::vector<std::string>::const_iterator symbol_it=symbol_names.begin();
	std::vector<std::string>::const_iterator symbol_end_it=symbol_names.end();
	for (;symbol_it!=symbol_end_it;++symbol_it)
	{
		printf("\t%s\n",symbol_it->c_str());	
	}
}
void main_func(int date,char const *database_name,char const *config_file_name,char const *context_name)
{
//initialize One Tick client library
	omd::OneTickLib one_tick_app(config_file_name);
	ONE_TICK_LIB_VERSION_CHECK

	std::vector<std::string> context_names;
	omd_ContextInfo_get_all_context_names(&context_names);
	std::vector<std::string>::const_iterator it=context_names.begin();
	std::vector<std::string>::const_iterator end_it=context_names.end();
	for (;it!=end_it;++it)
	{
		printf("context %s\n",it->c_str());
		typedef std::vector<omd::DbInfo> DbInfos;
		DbInfos databases;
		omd_DbInfo_get_all_databases(it->c_str(),&databases);
		DbInfos::const_iterator db_it=databases.begin();
		DbInfos::const_iterator db_end_it=databases.end();
		for (;db_it!=db_end_it;++db_it)
		{
			printf("db name %s\n",db_it->get_database_name());
		}
	}

	print_all_symbol_names(context_name,database_name,date);

}
static void parse_options(int argc, char const * const *argv)
{
	for (int i=1; i < argc;++i)
	{
		if (strcmp(argv[i],"-date")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters");
			}
			char *end_ptr;
			global_date=strtol(argv[i],&end_ptr,10);
			if (end_ptr-argv[i]!=8)
			{
				throw std::invalid_argument("Invalid time specification. -date is expected to be presented as YYYYMMDD");
			}
		}
		else if (strcmp(argv[i],"-db_name")==0 || strcmp(argv[i],"-dbname")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters");
			}
			global_database_name=argv[i];
		}
		else if (strcmp(argv[i],"-config_file")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters");
			}
			global_config_file_name=argv[i];
		}
		else if (strcmp(argv[i],"-context_name")==0 || strcmp(argv[i],"-context")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters");
			}
			global_context_name=argv[i];
		}
	}
	if (global_date==0 || global_database_name.size()==0 )
	{
		usage(argv[0]);
		throw std::invalid_argument("Invalid parameters");
	}
	
}
static void usage(char const *program_name)
{
	printf("usage: %s -date <date> -db_name/-dbname <database name> [-config_file <config file name>] [-context_name/-context <context_name>]\n",program_name);
}
