#include "client_lib/onetick.h"
#include "client_lib/OneTickUtil.h"
#include "RTAdapterExample.h"
#include "ExampleUtil.h"
#include <iostream>
#include <fstream>

// In this example we will run RTAdapter in collector mode.
// Subscription monitoring feature will be used to monitor symbol file.
// It will automatically trigger calls to 'add_symbol()' and 'remove_symbol()' methods of adapter class when new entries are
//  added to symbol file or old ones are deleted from it.
// CollectorParams class will be used to pass parameters to adapter.
int main(int argc, const char* argv[])
{
	try
	{
		std::cout << "rtadapter_collector started." << std::endl;

		// The OneTickLib shall be initialilzed before any call to OneTick API.
		omd::OneTickLib lib(NULL);

		ExampleUtil::CmdLine options(argc,argv);

		// Getting collector parameters from command line.
		std::string context =	options.getValue("context",	"DEFAULT");
		std::string dbname =	options.getValue("dbname",	"TEST");
		std::string location =	options.getValue("location","PRIMARY");
		std::string mount =		options.getValue("mount",	"mount1");
		std::string	symbol_file_name	= options.getValue("symbol_file");

		std::string	collector_name		= "rtadapter_collector";

		//Symbol file contains symbol names to subscribe to.
		// Adding sample symbol name to symbol file.
		std::ofstream outFile;
		outFile.open(symbol_file_name.c_str(), std::ios_base::app);
		outFile << "B" << ',' << std::endl;
		outFile.flush();
		outFile.close();

		// Initializing subscription monitoring parameter.
		bool collector_mode = true;
		int resubscription_interval_sec = 120;
		unsigned char delimiter = ',';
		bool enable_unsubscription = false;
	
		omd::SubscriptionMonitoringParams params(symbol_file_name.c_str(), collector_mode, resubscription_interval_sec, delimiter, enable_unsubscription);

		params.set_context_name(context.c_str());
		params.set_db_name(dbname.c_str());

		// This will result monitor to check modifications of symbol file every second.
		int seconds = 1;
		params.set_symbol_file_check_interval_sec(seconds);

		// Creating RTAdapter
		RTAdapterExample adapter;

		// Enabling subscription monitoring in the adapter.
		adapter.enable_subscription_monitoring(params);
		
		// Initializing collector parameters.
		omd::CollectorParams parameters(collector_name.c_str(), context.c_str(), dbname.c_str(), location.c_str(), mount.c_str());
		parameters.set_flush_interval_msec (1000);

		// Configuring adapter to run in the collector mode.
		// This automatically creates the corresponding Dump Writers with specified set of parameters.
		adapter.configure_collector(parameters);
		
		// Starting the adapter. This will call RTAdapterExample::run() method in a separate thread.
		adapter.start();

		// In this example we will start adapter and after that we will start adding new entries to symbol file.
		// The subscription monitor will calls 'add_symbol()' method of adapter class after symbol file modification.
		std::string symbol = "";
		for (int l=0; l < 2; l++){
			omd::OneTickUtil::sleep_msec(2000);
			symbol += "A";

			// Writing symbols to symbol file.
			std::ofstream outFile;
			outFile.open(symbol_file_name.c_str(), std::ios_base::app);
			outFile << symbol << ',' << std::endl;
			outFile.flush();
			outFile.close();

			omd::OneTickUtil::sleep_msec(4000);
		}
		
		// Stopping the adapter manually. This will result in 'adapter_stop_requested()' returning true.
		// And will wait for run() method to exit.
		adapter.stop();
	}
	catch (const ExampleUtil::Exception &ex)
	{
		std::cout << "CmdLine::Exception was thrown: " << ex.what() << std::endl;
		return -1;
	}
	catch (const omd::Exception &ex)
	{
		std::cout << "omd::Exception was thrown: " << ex.what() << "; exception code: " << ex.get_error_code() << std::endl;
		return -1;
	}
	catch(const std::exception& ex)
	{
		std::cout << "Exception occurred: " << ex.what() << std::endl;
		return -1;
	}

	std::cout << "rtadapter_collector finished." << std::endl;
	return 0;
}
