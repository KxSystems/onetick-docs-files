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
void print_all_symbol_names(char const *context_name,char const *database_name,int date)
{
	omd::Connection connection;
	connection.connect(context_name); 
	
	omd::DbInfo db_info(context_name,database_name);

	printf("symbols for database %s\n",database_name);
	std::vector<std::string> symbol_names;
//	db_info.get_all_symbols(connection,date,&symbol_names);
	db_info.get_all_symbol_roots(connection,date,&symbol_names);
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
