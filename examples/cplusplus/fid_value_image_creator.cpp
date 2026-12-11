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
 * under the <DB> tag:                                                        *
 *                                                                            *
 * <DB ID="TEST" SYMBOLOGY="TEST">                                            *
 * ...                                                                        *
 *     <RAW_DATA>                                                             *
 *          <RAW_DB ID="PRIMARY" prefix="VEND.">                              *
 *               <LOCATIONS>                                                  *
 *                    <location mount="mount1"                                *
 *                            location="MY_PATH" start_time="20010101000000"  *
 *                            end_time="20200101000000" />                    *
 *               </LOCATIONS>                                                 *
 *          </RAW_DB>                                                         *
 *     </RAW_DATA>                                                            *
 * ...                                                                        *
 * </DB>                                                                      *
 *                                                                            *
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
	char* value;
};

void main_func(char const *context_name, char const *db_name, char const* location, char const* mount_name);
static void parse_options(int argc, char const * const *argv);
static void usage(char const *program_name);
static void write_image(char const *symbol_name,omd::FidValueDumpWriter &dump_writer);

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
	omd::OneTickLib lib(NULL);
	ONE_TICK_LIB_VERSION_CHECK

	omd::FidValueDumpWriter dump_writer(context_name, db_name, location, mount_name);
	dump_writer.dump_ticks_synchronously();
	dump_writer.compress_output();
	dump_writer.record_all_values_as_strings();
	dump_writer.do_not_add_omdseq();

	write_image("NGD_w",dump_writer);

}
void write_image(char const *symbol_name,omd::FidValueDumpWriter &dump_writer)
{
	
	omd::OT_int64 time_sec=omd::YYYYMMDDhhmmss_to_gmt_seconds(20080716000000,"GMT");
	

	omd::timeval_t ot(time_sec, 0); 
	FidValue fids[] = {
				{1, "64"},
				{2, "64"},
				{3, "NEW GOLD WI"},
				{4, "1"},
				{6, "+0.00"},
				{7, "+0.00"},
				{8, "+0.00"},
				{9, "+0.00"},
				{10, "+0.00"},
				{11, "+0.00"},
				{12, "+0.00"},
				{13, "+0.00"},
				{14, "0"},
				{15, "840"},
				{16,"           "},
				{18,"  :  "},
				{19,"+0.00"},
				{21,"+0.00"},
				{22,"+0.00"},
				{23,"+0"},
				{24,"+0"},
				{25,"+0.00"},
				{26,"+0"},
				{27,"+0"},
				{28,"YYYY"},
				{29,"00:27"},
				{30,"+0"},
				{31,"+0"},
				{32,"+0"},
				{34,"+0.00"},
				{35,"+0.00"},
				{36,"+0.00"},
				{37,"0"},
				{38,"           "},
				{39,"           "},
				{40,"0"},
				{42,"+0"},
				{43,"+0"},
				{44,"0"},
				{53,"2"},
				{55,"+0"},
				{56,"+0.00"},
				{57,"+0"},
				{58,"  :  "},
				{60,"+0"},
				{61,"+0"},
				{70,"+0.00"},
				{71,"+0.00"},
				{77,"+0"},
				{78,"000644535106"},
				{79,"           "},
				{90,"+0.00"},
				{91,"+0.00"},
				{100,"+0.00"},
				{104,"0"},
				{105,""},
				{110,"0"},
				{111,"0"},
				{114,"+0"},
				{115,"0"},
				{117,"0"},
				{118,"94"},
				{119,"0"},
				{131,"0"},
				{178,"+0"},
				{288,"16 JUL 2008"},
				{379,"  :  :  "},
				{1067,"  :  :  "}
			 };


	/// For each symbol, the first message should be an 'image' tick, containing the snapshot
	/// values for all fields.
	dump_writer.begin_record(omd::FidValueDumpWriter::RECORD_IMAGE, ot, symbol_name, strlen(symbol_name)+1);
	
	for(int i = 0; i < 12; i++)
		dump_writer.add_value(fids[i].fid, fids[i].value, strlen(fids[i].value));
	dump_writer.add_value(4, 999); /// Add value is overloaded function
	
	dump_writer.end_record();

	/// After the image the status of security should be reported. Usually the status is 'OK'.
	dump_writer.report_security_status(ot, symbol_name, strlen(symbol_name)+1, omd::SECURITY_STATUS_OK_OMD, "");

	/// When the memory loader reads the collected files in real time, this will need to be called fast
	/// enough to make sure the collected files are updated on the disk but not so fast that it affects 
	/// the performance of the collector. Every half second or so should be fine.
	dump_writer.flush();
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
