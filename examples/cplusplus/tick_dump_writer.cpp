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
struct trd_struct1_t
{
	double price;
	int size;
	char cond_code[8];
	int seq_num;	

};
struct trd_struct2_t
{
	double price;
	int size;
	int irgcond;
};
struct quote_struct_t
{
	double bid_price;
	int bid_size;
	double ask_price;
	int ask_size;
};
void main_func(char const *context_name, char const *db_name,char const *location,char const *mount_name)
{
	trd_struct1_t trd_struct1={90.00,100,"AAAAAAA",0};
	trd_struct1.cond_code[7]='A'; 
	trd_struct2_t trd_struct2={25.00,300,10};
	
	quote_struct_t quote_struct1={89.90,1000,90.05,100};
	quote_struct_t quote_struct2={24.80,200,25.2,100};
	
	omd::OneTickLib one_tick_app(NULL);	
	ONE_TICK_LIB_VERSION_CHECK
	bool track_changes_flag=true;
	omd::TickDumpWriter tick_dump_writer(context_name,db_name,location,mount_name);	

	// Set the frequency of automatic flushing to 1 sec.
	// By default, automatic flushing is disabled. Calling method flush() explicitely is prefered,
	// because automatic flushing introduces synchronization, and is therefore more CPU-intensive. 
	tick_dump_writer.set_auto_flush_interval(1000);
	//	tick_dump_writer.compress_output();

//use macro to add fields
	omd::TickDescriptorForStruct<trd_struct1_t> tick_descriptor1("trd_struct1",track_changes_flag);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor1,price);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor1,size);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor1,cond_code);
	TICK_DESCRIPTOR_ADD_UNCOMPRESSED_FIELD(tick_descriptor1,seq_num);

	omd::TickDumpWriter::TickDescriptorHandle tick_descriptor_handle1=tick_dump_writer.submit_tick_descriptor(tick_descriptor1);


//use macro to add fields
	omd::TickDescriptorForStruct<trd_struct2_t> tick_descriptor2("trd_struct2",track_changes_flag);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor2,price);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor2,size);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor2,irgcond);

	omd::TickDumpWriter::TickDescriptorHandle tick_descriptor_handle2=tick_dump_writer.submit_tick_descriptor(tick_descriptor2);

	track_changes_flag=false;
	omd::TickDescriptorForStruct<quote_struct_t> tick_descriptor3("quote_struct",track_changes_flag);

//use macro to add fields
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor3,bid_price);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor3,bid_size);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor3,ask_price);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor3,ask_size);

	omd::TickDumpWriter::TickDescriptorHandle tick_descriptor_handle3=tick_dump_writer.submit_tick_descriptor(tick_descriptor3);

	int num_ticks=3600*7;
	
	omd::timeval_t timeval(0,0);
#ifdef _WIN32
	struct _timeb timer;
	_ftime(&timer);	
	timeval.tv_usec=timer.millitm*1000;
	timeval.tv_sec=timer.time-num_ticks;
#else
	struct timeval cur_time;
	gettimeofday(&cur_time,NULL);
	timeval.tv_sec=cur_time.tv_sec-num_ticks;
	timeval.tv_usec=0;
#endif


	for (int i=0;i<num_ticks;++i)
	{
		trd_struct1.price+=0.01;
		if (trd_struct1.price > 92.0)
		{
			trd_struct1.price=90.00;
		}

		quote_struct1.bid_price+=0.01;
		if (quote_struct1.bid_price >= trd_struct1.price)
		{
			quote_struct1.bid_price=89.90;
		}

		quote_struct1.ask_price+=0.01;
		if (quote_struct1.ask_price > 92.50)
		{
			quote_struct1.ask_price=trd_struct1.price+0.05;
		}

		trd_struct1.size+=10;
		if (trd_struct1.size==400)
		{
			trd_struct1.size=100;
		}

		quote_struct1.bid_size+=10;
		if (quote_struct1.bid_size >= 3000)
		{
			quote_struct1.bid_size=100;
		}

		quote_struct1.ask_size+=10;
		if (quote_struct1.ask_size >= 3000)
		{
			quote_struct1.ask_size=100;
		}
		if (trd_struct1.cond_code[0]=='A')
		{
			memcpy(trd_struct1.cond_code,"BBBBBBBB",sizeof(trd_struct1.cond_code));
		}
		else
		{
			memcpy(trd_struct1.cond_code,"AAAAAAAA",sizeof(trd_struct1.cond_code));
		}
		++trd_struct1.seq_num;
		tick_dump_writer.submit_tick("IBM.N-TRD",tick_descriptor_handle1,timeval,&trd_struct1);
		tick_dump_writer.submit_tick("IBM.N-QTE",tick_descriptor_handle3,timeval,&quote_struct1);

		trd_struct2.price+=0.1;
		if (trd_struct2.price > 28.0)
		{
			trd_struct2.price=25.00;
		}

		quote_struct2.bid_price+=0.01;
		if (quote_struct2.bid_price >= trd_struct2.price)
		{
			quote_struct2.bid_price=24.8;
		}

		quote_struct2.ask_price+=0.01;
		if (quote_struct2.ask_price > 28.2)
		{
			quote_struct2.ask_price=trd_struct2.price+0.2;
		}
		tick_dump_writer.submit_tick("A.N-TRD",tick_descriptor_handle2,timeval,&trd_struct2);
		tick_dump_writer.submit_tick("A.N-QTE",tick_descriptor_handle3,timeval,&quote_struct2);
		++timeval.tv_sec;
	}
	trd_struct1.seq_num=1;	
	trd_struct1.price=89.95;
	tick_dump_writer.submit_correction("IBM.N-TRD",tick_descriptor_handle1,timeval,&trd_struct1,omd::CorrectionType::CORRECT);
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
	}
	if (global_db_name.size()==0)
	{
		usage(argv[0]);
		throw std::invalid_argument("dbname was not specified");
	}
	
}
static void usage(char const *program_name)
{
	printf("usage: %s [-context_name/-context <context_name>] -dbname <dbname> [-location <location>] [-mount_name/-mount <mount_name>] \n",program_name);
}
