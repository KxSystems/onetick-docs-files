#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <exception>
#include <stdexcept>
#include <iostream>
#include <string>
#include <time.h>

#include "client_lib/onetick.h"
#include "client_lib/OneTickLibVersionCheck.h"


namespace
{
std::string global_context;	
std::string global_dbname;
};


void main_func(char const *context, char const * dbname);
static void parse_options(int argc, char const * const *argv);
static void usage(char const *program_name);

int main (int argc, char const * const *argv)
{
	try
	{
		parse_options(argc,argv);
		main_func(global_context.c_str(), global_dbname.c_str());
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


void main_func(char const *context, char const * dbname)
{
	trd_struct1_t trd_struct1={90.00,100,"AAAAAAA",0};
	trd_struct1.cond_code[7]='A'; 
	trd_struct2_t trd_struct2={25.00,300,10};

	quote_struct_t quote_struct1={89.90,1000,90.05,100};
	quote_struct_t quote_struct2={24.80,200,25.2,100};
	
	omd::OneTickLib one_tick_app(NULL);	
	ONE_TICK_LIB_VERSION_CHECK
	omd::MemoryLoader memory_loader(context,dbname);	

	bool track_changes_flag=true;
	omd::TickDescriptorForStruct<trd_struct1_t> tick_descriptor1("trd_struct1",track_changes_flag);

//use macro to add fields
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor1,price);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor1,size);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor1,cond_code);
	TICK_DESCRIPTOR_ADD_UNCOMPRESSED_FIELD(tick_descriptor1,seq_num);

	omd::MemoryLoader::TickDescriptorHandle tick_descriptor_handle1=memory_loader.submit_tick_descriptor(tick_descriptor1);

	omd::TickDescriptorForStruct<trd_struct2_t> tick_descriptor2("trd_struct2",track_changes_flag);

//use method add_field explicitely to add fields
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor2,price);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor2,size);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor2,irgcond);

	omd::MemoryLoader::TickDescriptorHandle tick_descriptor_handle2=memory_loader.submit_tick_descriptor(tick_descriptor2);

	track_changes_flag=false;
	omd::TickDescriptorForStruct<quote_struct_t> tick_descriptor3("quote_struct",track_changes_flag);

	//use macro to add fields
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor3,bid_price);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor3,bid_size);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor3,ask_price);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor3,ask_size);

	omd::MemoryLoader::TickDescriptorHandle tick_descriptor_handle3=memory_loader.submit_tick_descriptor(tick_descriptor3);

	int num_ticks=3600*7;

	struct tm *time_struct_ptr;
	time_t cur_time=time(NULL);
	time_struct_ptr=localtime(&cur_time);
	time_struct_ptr->tm_hour=9;
	time_struct_ptr->tm_min=30;
	time_struct_ptr->tm_sec=0;
	time_t time_sec=mktime(time_struct_ptr);
	time_t time_msec=100;	
	omd::timeval_t timeval(time_sec,time_msec*1000);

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
		memory_loader.submit_tick("IBM.N-TRD",tick_descriptor_handle1,timeval,&trd_struct1);
		memory_loader.submit_tick("IBM.N-QTE",tick_descriptor_handle3,timeval,&quote_struct1);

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
	
		memory_loader.submit_tick("A.N-TRD",tick_descriptor_handle2,timeval,&trd_struct2);
		memory_loader.submit_tick("A.N-QTE",tick_descriptor_handle3,timeval,&quote_struct2);
		++timeval.tv_sec;
	}
	trd_struct1.seq_num=1;	
	trd_struct1.price=89.95;
	memory_loader.submit_correction("IBM.N-TRD",tick_descriptor_handle1,timeval,&trd_struct1,omd::CorrectionType::CORRECT);


}
static void parse_options(int argc, char const * const *argv)
{	
	char option;
	for (int i=1; i < argc;++i)
	{
		if (strcmp(argv[i],"-context")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters");
			}
			global_context=argv[i];
		}
		else if(strcmp(argv[i],"-dbname")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters");
			}
			global_dbname=argv[i];
		}
	}
	if (global_dbname.size()==0)
	{
		usage(argv[0]);
		throw std::invalid_argument("dbname not specified");
	}
	if(global_context.empty())
	{
		global_context = "DEFAULT";
	}

}
static void usage(char const *program_name)
{
	printf("usage: %s -context <context> -dbname <dbname>\n",program_name);
}

	
