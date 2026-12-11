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


/******************************************************************************
 * To run this example, we need to specify RAW_DATA tag in the locator file.  *
 * For example, if our database name is "TEST", we need to add the following  *
 * <RAW_DATA> section in the locator file (client_data/config/locator.server),*
 * under the <DB> tag:                                                    
                                                                         
<DB ID="TEST" SYMBOLOGY="TEST">                                           
# LOCATIONS SECTION HERE
  <RAW_DATA>                                                            
		<RAW_DB ID="PRIMARY" prefix="VEND.">                             
		 <LOCATIONS>                                                 
			 <location mount="mount1" location="MY_PATH" start_time="20010101000000" end_time="20300101000000" />                   
		 </LOCATIONS>                                                
		</RAW_DB>                                                        
  </RAW_DATA>                                                           
</DB>                                                                     
                                                                          
 * The files created will have names VEND.mount1.YYYYMMDDhhmmss. The trailing *
 * timestamp is the creation time. 'VEND' identifies the vendor. Mount name   *
 * identifies an instance of the collector.                                   *
 *                                                                            *
 ******************************************************************************/

namespace
{
std::string global_context_name("DEFAULT");
std::string global_db_name;
std::string global_location("PRIMARY");
std::string global_mount_name("mount1");
}

// 
struct FidValue {
	int fid;
	const char* value;
};

void main_func(char const *context_name, char const *db_name, char const* location, char const* mount_name);
static void parse_options(int argc, char const * const *argv);
static void test_auxiliary_functions(omd::FidValueDumpWriter &dump_writer);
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
void main_func(char const *context_name, char const *db_name, char const* location, char const* mount_name)
{
	std::string symbol("IBM");

	omd::timeval_t ot(1200001308, 97); /// 20080110
	FidValue fids[] = {
				{5, "IBM"},
				{8, "107.96"},
				{9, "200"},
				{16, "1202923321.497"},
				{18, "1202923321.497"},
				{22, "2342848"},
				{55, "122201484"},
				{361, "1.43"},
				{361, "1"},
				{854, "t"},
				{2500, "0"},
				{3171, "1"}
			 };

	omd::OneTickLib lib(NULL);
	ONE_TICK_LIB_VERSION_CHECK

	omd::FidValueDumpWriter dump_writer(context_name, db_name, location, mount_name);
	dump_writer.dump_ticks_synchronously();
	dump_writer.compress_output();
	dump_writer.record_all_values_as_strings();
	dump_writer.do_not_add_omdseq();

	test_auxiliary_functions(dump_writer); //this is just to show the use of some available methods

	/// For each symbol, the first message should be an 'image' tick, containing the snapshot
	/// values for all fields.
	dump_writer.begin_record(omd::FidValueDumpWriter::RECORD_IMAGE, ot, symbol.c_str(), symbol.size());
	
	for(int i = 0; i < 12; i++)
		dump_writer.add_value(fids[i].fid, fids[i].value, strlen(fids[i].value));
	dump_writer.add_value(4, 558); /// Add value is overloaded function
	
	dump_writer.end_record();

	/// After the image the status of security should be reported. Usually the status is 'OK'.
	dump_writer.report_security_status(ot, symbol.c_str(), symbol.size(), omd::SECURITY_STATUS_OK_OMD, "");

	/// 5 update ticks. Updates can carry a subset of a the fields.
	for (int i = 0; i < 5; i++) {

		omd::timeval_t ot(1200001308 + 17 * i + 29, 97 * i + 11); /// just some growing time sequence
		dump_writer.begin_record(omd::FidValueDumpWriter::RECORD_UPDATE, ot, symbol.c_str(), symbol.size());

		for(int j = 0; j < i+2; j++)
			dump_writer.add_value(fids[j].fid, fids[j].value, strlen(fids[j].value));

		dump_writer.end_record();
	}

	/// When the memory loader reads the collected files in real time, this will need to be called fast
	/// enough to make sure the collected files are updated on the disk but not so fast that it affects 
	/// the performance of the collector. Every half second or so should be fine.
	dump_writer.flush();
}
static void test_auxiliary_functions(omd::FidValueDumpWriter &dump_writer)
{
	dump_writer.persist_last_timestamp(true);
	omd::timeval_t timestamp=dump_writer.get_last_timestamp();
	if (timestamp.tv_sec!=0)
	{
		std::string filename=dump_writer.get_filename_for_first_timestamp(timestamp);
		printf("File name that would be used for the latest previously recorded timestamp is %s\n",filename.c_str());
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
				throw std::invalid_argument("Invalid parameters");
			}
			global_context_name=argv[i];
		}
		else if (strcmp(argv[i],"-db_name")==0 || strcmp(argv[i],"-dbname")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters");
			}
			global_db_name=argv[i];
		}
		else if (strcmp(argv[i],"-location")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters");
			}
			global_location=argv[i];
		}
		else if (strcmp(argv[i],"-mount_name")==0 || strcmp(argv[i],"-mount")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters");
			}
			global_mount_name=argv[i];
		}
	}
	if (global_db_name.size()==0)
	{
		usage(argv[0]);
		throw std::invalid_argument("Invalid parameters");
	}
	
}
static void usage(char const *program_name)
{
	printf("usage: %s [-context_name/-context <context name (Default: \"DEFAULT\")>] -db_name/-dbname <DB name> [-location <location (Default: \"PRIMARY\")>] [-mount_name/-mount <mount name (Default: \"mount1\")>] \n",program_name);
}
