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


void main_func(const char* context, const char* dbname);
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


void main_func(char const *context, char const* dbname)
{
	double trd_price1=90.00;
	int trd_size1=100;
	char trd_cond_code1[8]="AAAAAAA";
	trd_cond_code1[7]='A';
	unsigned int trd_seq_num1=0;

	double trd_price2=25.00;
	int trd_size2=300;
	int trd_irg_cond2=10;
	
	double qte_bid_price1=89.90;
	int qte_bid_size1=1000;
	double qte_ask_price1=90.05;
	int qte_ask_size1=100;

	double qte_bid_price2=89.90;
	int qte_bid_size2=1000;
	double qte_ask_price2=90.05;
	int qte_ask_size2=100;

	omd::OneTickLib one_tick_app(NULL);
	ONE_TICK_LIB_VERSION_CHECK

	omd::MemoryLoader memory_loader(context, dbname);	

	bool track_changes_flag=true;
	omd::TickDescriptorDynamic tick_descriptor1("trd_struct1",track_changes_flag);

	int current_index=0;
	tick_descriptor1.add_field("PRICE",omd::DataType::TYPE_DOUBLE);
	int trd_price1_index=current_index++;
	tick_descriptor1.add_field("SIZE",omd::DataType::TYPE_INT32);
	int trd_size1_index=current_index++;
	tick_descriptor1.add_field("SEQ_NUM",omd::DataType::TYPE_UINT32,true);
	int trd_seq_num1_index=current_index++;
	tick_descriptor1.add_string_field("COND_CODE",sizeof(trd_cond_code1));
	int trd_cond_code1_index=current_index;

	omd::MemoryLoader::TickDescriptorHandle tick_descriptor_handle1=memory_loader.submit_tick_descriptor(tick_descriptor1);

	omd::DynamicTick trd_tick1(tick_descriptor_handle1);

	omd::TickDescriptorDynamic tick_descriptor2("trd_struct2",track_changes_flag);

	current_index=0;
	tick_descriptor2.add_field("PRICE",omd::DataType::TYPE_DOUBLE);
	int trd_price2_index=current_index++;
	tick_descriptor2.add_field("SIZE",omd::DataType::TYPE_INT32);
	int trd_size2_index=current_index++;
	tick_descriptor2.add_field("IRGCOND",omd::DataType::TYPE_INT16);
	int trd_irg_cond2_index=current_index;

	omd::MemoryLoader::TickDescriptorHandle tick_descriptor_handle2=memory_loader.submit_tick_descriptor(tick_descriptor2);
	omd::DynamicTick trd_tick2(tick_descriptor_handle2);

	track_changes_flag=false;
	omd::TickDescriptorDynamic tick_descriptor3("quote_struct",track_changes_flag);

	tick_descriptor3.add_field("ASK_PRICE",omd::DataType::TYPE_DOUBLE);
	current_index=0;
	int qte_ask_price_index=current_index++;
	tick_descriptor3.add_field("ASK_SIZE",omd::DataType::TYPE_INT32);
	int qte_ask_size_index=current_index++;
	tick_descriptor3.add_field("BID_PRICE",omd::DataType::TYPE_DOUBLE);
	int qte_bid_price_index=current_index++;
	tick_descriptor3.add_field("BID_SIZE",omd::DataType::TYPE_INT32);
	int qte_bid_size_index=current_index;

	omd::MemoryLoader::TickDescriptorHandle tick_descriptor_handle3=memory_loader.submit_tick_descriptor(tick_descriptor3);
	omd::DynamicTick qte_tick(tick_descriptor_handle3);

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
		trd_price1+=0.01;
		if (trd_price1 > 92.0)
		{
			trd_price1=90.00;
		}

		qte_bid_price1+=0.01;
		if (qte_bid_price1 >= trd_price1)
		{
			qte_bid_price1=89.90;
		}

		qte_ask_price1+=0.01;
		if (qte_ask_price1 > 92.50)
		{
			qte_ask_price1=trd_price1+0.05;
		}

		trd_size1+=10;
		if (trd_size1==400)
		{
			trd_size1=100;
		}

		qte_bid_size1+=10;
		if (qte_bid_size1 >= 3000)
		{
			qte_bid_size1=100;
		}		

		qte_ask_size1+=10;
		if (qte_ask_size1 >= 3000)
		{
			qte_ask_size1=100;
		}

		if (trd_cond_code1[0]=='A')
		{
			memcpy(trd_cond_code1,"BBBBBBBB",sizeof(trd_cond_code1));
		}
		else
		{
			memcpy(trd_cond_code1,"AAAAAAAA",sizeof(trd_cond_code1));
		}
		++trd_seq_num1;

//set field values in trd_tick1
		trd_tick1.set_value(trd_price1_index,trd_price1);
		trd_tick1.set_value(trd_size1_index,trd_size1);
		int num_written_bytes;
		trd_tick1.set_value(trd_cond_code1_index,trd_cond_code1,sizeof(trd_cond_code1),&num_written_bytes);
		trd_tick1.set_value(trd_seq_num1_index,(int)trd_seq_num1);

		memory_loader.submit_tick("IBM.N-TRD",tick_descriptor_handle1,timeval,trd_tick1);

//set field values in qte_tick
		qte_tick.set_value(qte_ask_price_index,qte_ask_price1);
		qte_tick.set_value(qte_bid_price_index,qte_bid_price1);
		qte_tick.set_value(qte_ask_size_index,qte_ask_size1);
		qte_tick.set_value(qte_bid_size_index,qte_bid_size1);

		memory_loader.submit_tick("IBM.N-QTE",tick_descriptor_handle3,timeval,qte_tick);

		trd_price2+=0.1;
		if (trd_price2 > 28.0)
		{
			trd_price2=25.00;
		}

		qte_bid_price2+=0.01;
		if (qte_bid_price2 >= trd_price2)
		{
			qte_bid_price2=24.8;
		}

		qte_ask_price2+=0.01;
		if (qte_ask_price2 > 28.2)
		{
			qte_ask_price2=trd_price2+0.2;
		}
	
//set field values in trd_tick2
		trd_tick2.set_value(trd_price2_index,trd_price2);
		trd_tick2.set_value(trd_size2_index,trd_size2);
		trd_tick2.set_value(trd_irg_cond2_index,trd_irg_cond2);
		memory_loader.submit_tick("A.N-TRD",tick_descriptor_handle2,timeval,trd_tick2);


//set field values in qte_tick
		qte_tick.set_value(qte_ask_price_index,qte_ask_price2);
		qte_tick.set_value(qte_bid_price_index,qte_bid_price2);
		qte_tick.set_value(qte_ask_size_index,qte_ask_size2);
		qte_tick.set_value(qte_bid_size_index,qte_bid_size2);
		memory_loader.submit_tick("A.N-QTE",tick_descriptor_handle3,timeval,qte_tick);
		++timeval.tv_sec;

	}
	trd_seq_num1=1;	
	trd_price1=89.95;

//set field values in trd_tick1
	trd_tick1.set_value(trd_price1_index,trd_price1);
	trd_tick1.set_value(trd_seq_num1_index,(int)trd_seq_num1);

	memory_loader.submit_correction("IBM.N-TRD",tick_descriptor_handle1,timeval,trd_tick1,omd::CorrectionType::CORRECT);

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
