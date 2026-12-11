#include <string>
#include <iostream>
#include <stdexcept>
#include <iostream>
#include "client_lib/onetick.h"
#include "client_lib/OneTickLibVersionCheck.h"

#include "ExampleUtil.h"
#include "InfoCallback.h"

namespace
{
std::string global_context_name="DEFAULT";	
std::string global_db_name;
int global_date=0;
};

//================================================================
// C structures that represent news ticks.
//================================================================

struct news_struct_t
{
	char header[256];
	omd::VarString body;
	omd::VarString dummy; // just to show, that a variable-length string is empty by default
};

void main_func(char const *context_name,char const *db_name,int date);
void load(char const *context_name,char const *db_name,int date);
void query(char const *context_name,char const *db_name,int date);
static void parse_options(int argc, char const * const *argv);
static void usage(char const *program_name);

int main (int argc, char const * const *argv)
{
	try
	{
		parse_options(argc,argv);
		main_func(global_context_name.c_str(),global_db_name.c_str(),global_date);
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
void main_func(char const *context_name,char const *db_name,int date)
{
    // Initialize OneTick API
    omd::OneTickLib lib(NULL);
	ONE_TICK_LIB_VERSION_CHECK

	load(context_name,db_name,date);
	query(context_name,db_name,date);
}
void load(char const *context_name,char const *db_name,int date)
{
	// Create and initialize loader object
	omd::ArchiveLoader::TuningParams *tuning_params=NULL;
	omd::ArchiveLoader archive_loader(date,context_name,db_name,tuning_params);

	// Construct and initialize tick descriptors.
	// Each tick descriptor must have a unique name. 
    // Macros are used to add fields.

	// Setting track_changes_flag to false for the tick descriptor, indicating that
	// additional fields don't have to be added to a tick to support handling of corrections and cancellations.  
	bool track_changes_flag=false;

	omd::TickDescriptorForStruct<news_struct_t> tick_descriptor("news_struct",track_changes_flag);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,header);
	TICK_DESCRIPTOR_ADD_UNCOMPRESSED_FIELD(tick_descriptor,body); //variable-length string fields are always uncompressed
	TICK_DESCRIPTOR_ADD_UNCOMPRESSED_FIELD(tick_descriptor,dummy); //variable-length string fields are always uncompressed
	omd::ArchiveLoader::TickDescriptorHandle tick_descriptor_handle=archive_loader.submit_tick_descriptor(tick_descriptor);

	// Submit a couple of news
    omd::OT_int64 tt = (omd::OT_int64)date * 1000000 + 93000;
	omd::OT_int64 sec = omd::YYYYMMDDhhmmss_to_gmt_seconds(tt, "GMT");
	omd::timeval_t timeval(sec, 100);

	news_struct_t news_struct;

	sprintf(news_struct.header, "Euro Set for 3-Week Slide Before German Sentiment, EU Elections.", sizeof("Euro Set for 3-Week Slide Before German Sentiment, EU Elections."));
	news_struct.body.set("The euro was set for a three-week decline before data that may show German business confidence fell, adding to signs of regional weakness that may prompt the European Central Bank to boost stimulus as soon as next month.");
	archive_loader.submit_tick("NEWS_FEED-TXT",tick_descriptor_handle,timeval,&news_struct);

	sprintf(news_struct.header, "Treasuries Head for Weekly Loss as Home Sales Seen Reboundin..", sizeof("Treasuries Head for Weekly Loss as Home Sales Seen Rebounding."));
	news_struct.body.set("Treasuries headed for their steepest weekly loss in a month before a government report economists predict will show U.S. sales of new homes rebounded in April from a decline in March.");
	archive_loader.submit_tick("NEWS_FEED-TXT",tick_descriptor_handle,timeval,&news_struct);

	sprintf(news_struct.header, "Sensex Jumps to Record as Cyclical Stocks Extend Election Rally.", sizeof("Sensex Jumps to Record as Cyclical Stocks Extend Election Rally."));
	news_struct.body.set("India's benchmark stock-index climbed to a record, heading for a third straight weekly gain, on growing investor confidence that new Prime Minister Narendra Modi will take steps to boost economic growth.");
	archive_loader.submit_tick("NEWS_FEED-TXT",tick_descriptor_handle,timeval,&news_struct);

	archive_loader.all_ticks_submitted();	
}
void query(char const *context_name,char const *db_name,int date)
{
	//connect to One Tick database. 
	omd::Connection connection;
	connection.connect(context_name); 

	//create top level graph
	omd::Graph graph;

	InfoCallback callback_object("GMT");

	//add PASSTHROUGH
	omd::EventProcessor &passthrough =
		graph.add_root("PASSTHROUGH", callback_object);

	std::string symbol_name=db_name;
	symbol_name+="::NEWS_FEED";
	passthrough.bind(symbol_name.c_str());
	passthrough.bind_tick_type("TXT");

	//add all requests to the request group
    omd::OT_int64 start_tt = (omd::OT_int64)date * 1000000 + 93000;
	omd::OT_int64 start_sec = omd::YYYYMMDDhhmmss_to_gmt_seconds(start_tt, "GMT");
	omd::timeval_t start_datetime(start_sec, 0);

    omd::OT_int64 end_tt = (omd::OT_int64)date * 1000000 + 93500;
	omd::OT_int64 end_sec = omd::YYYYMMDDhhmmss_to_gmt_seconds(end_tt, "GMT");
	omd::timeval_t end_datetime(end_sec, 0);

	omd::RequestGroup request_group;
	request_group.add_request(graph,start_datetime,end_datetime);

	//process requests
	request_group.process_requests(connection);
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
		else if (strcmp(argv[i],"-date")==0)	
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
	}
	if (global_db_name.size()==0)
	{
		usage(argv[0]);
		throw std::invalid_argument("dbname was not specified");
	}
	if (global_date==0)
	{
		usage(argv[0]);
		throw std::invalid_argument("date was not specified");
	}
}
static void usage(char const *program_name)
{
	printf("usage: %s [-context_name/-context <context_name>] -dbname <dbname> -date <YYYYMMDD>\n",program_name);
}
