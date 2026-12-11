#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <exception>
#include <stdexcept>
#include <iostream>
#include <string>
#include <time.h>
#ifdef _WIN32
#include <sys/timeb.h>
#else
#include <sys/time.h>
#include <unistd.h>
#endif

#include "client_lib/onetick.h"
#include "client_lib/OneTickLibVersionCheck.h"


namespace
{
std::string global_context_name="DEFAULT";	
std::string global_db_name;
std::string global_location="PRIMARY";
std::string global_mount_name="mount1";
bool global_do_not_add_omdseq=false;
};


void main_func(char const *context_name, char const *db_name,char const *location,char const *mount_name);
static void parse_options(int argc, char const * const *argv);
static void usage(char const *program_name);

int main (int argc, char const * const *argv)
{
	try
	{
		parse_options(argc,argv);
		main_func(global_context_name.c_str(),global_db_name.c_str(),global_location.c_str(),global_mount_name.c_str());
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
struct quote_struct_t
{
	double bid_price;
	int bid_size;
	double ask_price;
	int ask_size;
};

struct prl_struct_t
{
	double price;
	omd::OT_int32 size;
	omd::OT_int8 buy_sell_flag; //0 means buy, 1 means sell
	omd::OT_int8 tick_status;
	omd::OT_int64 deleted_time; 
	char record_type[1];
	char contributor[8];
};
void main_func(char const *context_name, char const *db_name,char const *location,char const *mount_name)
{
	
	prl_struct_t buy_struct={90.00,100,0,0,0,"","AAAAAAA"};
	buy_struct.record_type[0]='R';
	buy_struct.contributor[7]='A'; 
	prl_struct_t sell_struct={100.00,200,1,0,0,"","BBBBBBB"};
	sell_struct.record_type[0]='R';
	sell_struct.contributor[7]='B'; 
	
	prl_struct_t zero_tick_struct={0,0,0,0,0,"",""};
	zero_tick_struct.record_type[0]='Z';

	omd::OneTickLib one_tick_app(NULL);	
	ONE_TICK_LIB_VERSION_CHECK
	omd::TickDumpWriter tick_dump_writer(context_name,db_name,location,mount_name);	

	tick_dump_writer.dump_ticks_synchronously();
	tick_dump_writer.compress_output();
	tick_dump_writer.set_auto_flush_interval(100);
	if (global_do_not_add_omdseq)
	{
		tick_dump_writer.do_not_add_omdseq();
	}

//use macro to add fields
	bool track_changes_flag=false; // we will not send corrections to PRL ticks
	omd::TickDescriptorForStruct<prl_struct_t> tick_descriptor1("prl_struct",track_changes_flag);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor1,price);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor1,size);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor1,buy_sell_flag);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor1,tick_status);
	TICK_DESCRIPTOR_ADD_FIELD_WITH_TYPE(tick_descriptor1,deleted_time,omd::DataType::TYPE_TIME_MSEC64);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor1,record_type);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor1,contributor);

	char const * state_key_field_names[2]={"PRICE","CONTRIBUTOR"};
	tick_descriptor1.set_state_key_fields(state_key_field_names,2);

	omd::TickDumpWriter::TickDescriptorHandle tick_descriptor_handle1=tick_dump_writer.submit_tick_descriptor(tick_descriptor1);


	int num_ticks=3600*7;

	omd::timeval_t timeval(0,0);
#ifdef _WIN32
	struct _timeb timer;
	_ftime(&timer);	
	timeval.tv_usec=timer.millitm*1000;
	timeval.tv_sec=timer.time;
#else
	struct timeval cur_time;
	gettimeofday(&cur_time,NULL);
	timeval.tv_sec=cur_time.tv_sec;
	timeval.tv_usec=0;
#endif

	
	tick_dump_writer.submit_tick("IBM.N-PRL",tick_descriptor_handle1,timeval,&zero_tick_struct);

	for (int i=0;i<num_ticks;++i)
	{
		if (i%2==0)
		{	
			buy_struct.price+=0.01;
			if (buy_struct.price > 92.0)
			{
				buy_struct.price=90.00;
			}
			buy_struct.size+=10;
			if (buy_struct.size==400)
			{
				buy_struct.size=100;
			}
		}
		if (buy_struct.contributor[0]=='A')
		{
			memcpy(buy_struct.contributor,"BBBBBBBB",sizeof(buy_struct.contributor));
		}
		else
		{
			memcpy(buy_struct.contributor,"AAAAAAAA",sizeof(buy_struct.contributor));
		}

		if (i%2==0)
		{	
			sell_struct.price-=0.01;
			if (sell_struct.price < 97.0)
			{
				sell_struct.price=100.00;
			}
			sell_struct.size+=10;
			if (sell_struct.size==1000)
			{
				sell_struct.size=100;
			}
		}
		if (sell_struct.contributor[0]=='A')
		{
			memcpy(sell_struct.contributor,"BBBBBBBB",sizeof(sell_struct.contributor));
		}
		else
		{
			memcpy(sell_struct.contributor,"AAAAAAAA",sizeof(sell_struct.contributor));
		}

		tick_dump_writer.submit_tick("IBM.N-PRL",tick_descriptor_handle1,timeval,&buy_struct);
		tick_dump_writer.submit_tick("IBM.N-PRL",tick_descriptor_handle1,timeval,&sell_struct);

		++timeval.tv_sec;
	}
}
static void parse_options(int argc, char const * const *argv)
{
	for (int i=1; i < argc;++i)
	{
		if (strcmp(argv[i],"-context_name")==0 || strcmp(argv[i],"-context")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: no value provided for -context_name/-context");
			}
			global_context_name=argv[i];
		}
		else if (strcmp(argv[i],"-dbname")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: no value provided for -dbname");
			}
			global_db_name=argv[i];
		}
		else if (strcmp(argv[i],"-location")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: no value provided for -location");
			}
			global_location=argv[i];
		}
		else if (strcmp(argv[i],"-mount_name")==0 || strcmp(argv[i],"-mount")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: no value provided for -mount_name/-mount");
			}
			global_mount_name=argv[i];
		}
		else if (strcmp(argv[i],"-do_not_add_omdseq")==0)	
		{
			++i;
			global_do_not_add_omdseq=true;
		}
	}
	if (global_db_name.size()==0)
	{
		usage(argv[0]);
		throw std::invalid_argument("dbname was not specified");
	}
	
}
static void usage(char const *program_name)
{
	printf("usage: %s [-context_name/-context <context_name>] -dbname <dbname> [-location <location>] [-mount_name/-mount <mount_name>] [-do_not_add_omdseq]\n",program_name);
}
