//################################################################
//
//      TickArchiveLoader.cpp
//
// This example illustrates how to use ArchiveLoader to create
// a new file-based archive.
//
//################################################################

#pragma warning (disable:4251)

#include <stdlib.h>
#include <string.h>
#include <iostream>

#include "client_lib/onetick.h"
#include "client_lib/OneTickLibVersionCheck.h"

#include "ExampleUtil.h"

//================================================================
// C structures that represent ticks used in this example.
//================================================================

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

//================================================================
// Classes for tick generation.
//================================================================

class IbmTick
{
	trd_struct1_t trade;
	quote_struct_t quote;
public:
	IbmTick();
	void nextTrade(trd_struct1_t& trd);
	void nextQuote(quote_struct_t& qte);
};

class ATick
{
	trd_struct2_t trade;
	quote_struct_t quote;
public:
	ATick();
	void nextTrade(trd_struct2_t& trd);
	void nextQuote(quote_struct_t& qte);
};

//================================================================
//    Function TickArchiveLoaderExample.
//  Creates a new archive for given date.
//  context_name -  context to use.  
//  db_name - database name
//  date         - a date for which the archive is created in form YYYYMMDD  
//================================================================

void TickArchiveLoaderExample(char const *context_name, char const *db_name, int yyyymmdd)
{
    // Initialize OneTick API
    omd::OneTickLib lib(NULL);
	ONE_TICK_LIB_VERSION_CHECK

	// Create and initialize loader object
	omd::ArchiveLoader::TuningParams *tuning_params=NULL;
	omd::ArchiveLoader archive_loader(yyyymmdd,context_name,db_name,tuning_params);

	// Construct and initialize tick descriptors.
	// Each tick descriptor must have a unique name. 
    // Macros are used to add fields.

	// Setting track_changes_flag to true for the 2 next descriptors, indicates that
	// additional fields need to be added to a tick to support handling of corrections and cancellations.  
	bool track_changes_flag=true;

	omd::TickDescriptorForStruct<trd_struct1_t> tick_descriptor1("trd_struct1",track_changes_flag);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor1,price);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor1,size);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor1,cond_code);
	TICK_DESCRIPTOR_ADD_UNCOMPRESSED_FIELD(tick_descriptor1,seq_num);
	omd::ArchiveLoader::TickDescriptorHandle tick_descriptor_handle1=archive_loader.submit_tick_descriptor(tick_descriptor1);

	omd::TickDescriptorForStruct<trd_struct2_t> tick_descriptor2("trd_struct2",track_changes_flag);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor2,price);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor2,size);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor2,irgcond);
	omd::ArchiveLoader::TickDescriptorHandle tick_descriptor_handle2=archive_loader.submit_tick_descriptor(tick_descriptor2);

	track_changes_flag=false;
	omd::TickDescriptorForStruct<quote_struct_t> tick_descriptor3("quote_struct",track_changes_flag);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor3,bid_price);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor3,bid_size);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor3,ask_price);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor3,ask_size);
	omd::ArchiveLoader::TickDescriptorHandle tick_descriptor_handle3=archive_loader.submit_tick_descriptor(tick_descriptor3);

	// Construct C struct for ticks
	trd_struct1_t trd_struct_IBM;
	quote_struct_t qte_struct_IBM;

	trd_struct2_t trd_struct_A;
	quote_struct_t qte_struct_A;

	IbmTick ibm_tick;
	ATick a_tick;
	int num_ticks=3600*7;

    omd::OT_int64 tt = (omd::OT_int64)yyyymmdd * 1000000 + 93000;
	omd::OT_int64 sec = omd::YYYYMMDDhhmmss_to_gmt_seconds(tt, "EST5EDT");
	omd::timeval_t timeval(sec, 100);

	for (int i=0;i<num_ticks;++i)
	{
		// Generating and submitting the next trade and quote for IBM.N

		ibm_tick.nextTrade(trd_struct_IBM);
		ibm_tick.nextQuote(qte_struct_IBM);
		archive_loader.submit_tick("IBM.N-TRD",tick_descriptor_handle1,timeval,&trd_struct_IBM);
		archive_loader.submit_tick("IBM.N-QTE",tick_descriptor_handle3,timeval,&qte_struct_IBM);

		// Generating and submitting the next trade and quote for A.N

		a_tick.nextTrade(trd_struct_A);
		a_tick.nextQuote(qte_struct_A);
		archive_loader.submit_tick("A.N-TRD",tick_descriptor_handle2,timeval,&trd_struct_A);
		archive_loader.submit_tick("A.N-QTE",tick_descriptor_handle3,timeval,&qte_struct_A);

		++timeval.tv_sec;
	}

	// Correct first trade for IBM.N
	trd_struct_IBM.seq_num=1;	
	trd_struct_IBM.price=89.95;
	archive_loader.submit_correction("IBM.N-TRD",tick_descriptor_handle1,timeval,&trd_struct_IBM,omd::CorrectionType::CORRECT);

	archive_loader.all_ticks_submitted();	
}

//================================================================
//
// Function int main(int argc, const char* argv[])
// Defines the entry point for the console application.
//
//================================================================

  const char* usage = "Usage: TickArchiveLoader.exe OPTION ...\n\
  [-context_name <name of the context to use>]\n\
  -dbname <database to load>\n\
  -date <date as YYYYMMDD>\n\
  [-help]\n";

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
	    std::string context_name = options.getValue("context_name","DEFAULT");
		std::string db_name = options.getValue("dbname", "");
		if (db_name.empty())
		{
			db_name = options.getValue("db_name", "");
			if (db_name.empty())
			{
				throw ExampleUtil::Exception("Mandatory parameter dbname is missing");
			}
		}
	    std::string date = options.getValue("date");
		int yyyymmdd = atoi(date.c_str());

		TickArchiveLoaderExample(context_name.c_str(), db_name.c_str(), yyyymmdd);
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

IbmTick::IbmTick()
{
	trade.price=90.0;
	trade.size=100;
	memset(&trade.cond_code, 'A', 8); 
	trade.seq_num=0;
	quote.ask_price=89.9;
	quote.ask_size=1000;
	quote.bid_price=90.05;
	quote.bid_size=100;
}

void IbmTick::nextTrade(trd_struct1_t& trd)
{
	memcpy(&trd, &trade, sizeof(trd_struct1_t));
	FieldGenerator::generateNumericField(trade.price, 90.0, 92.0, 0.01);
	FieldGenerator::generateNumericField(trade.size, 100, 400, 10);
	trade.seq_num++;
	FieldGenerator::rotateStringField(trade.cond_code, 8, 'A', 'B');
}

void IbmTick::nextQuote(quote_struct_t& qte)
{
	memcpy(&qte, &quote, sizeof(quote_struct_t));
	FieldGenerator::generateNumericField(quote.ask_price, trade.price+0.05, 92.50, 0.01);
	FieldGenerator::generateNumericField(quote.ask_size, 100, 3000, 10);
	FieldGenerator::generateNumericField(quote.bid_price, 89.90, trade.price, 0.01);
	FieldGenerator::generateNumericField(quote.bid_size, 100, 3000, 10);
}

ATick::ATick()
{
	trade.price=25.0;
	trade.size=30;
	trade.irgcond=10;
	quote.ask_price=24.8;
	quote.ask_size=200;
	quote.bid_price=25.2;
	quote.bid_size=100;
}

void ATick::nextTrade(trd_struct2_t& trd)
{
	memcpy(&trd, &trade, sizeof(trd_struct2_t));
	FieldGenerator::generateNumericField(trade.price, 25.0, 28.0, 0.1);
	FieldGenerator::generateNumericField(trade.size, 100, 400, 10);
}
void ATick::nextQuote(quote_struct_t& qte)
{
	memcpy(&qte, &quote, sizeof(quote_struct_t));
	FieldGenerator::generateNumericField(quote.ask_price, trade.price+0.2, 28.2, 0.01);
	FieldGenerator::generateNumericField(quote.bid_price, 24.8, trade.price, 0.01);
}

	
