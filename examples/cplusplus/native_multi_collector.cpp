#include "client_lib/onetick.h"
#include "client_lib/OneTickMultiCollectorBase.h"

#include "NativeAdapterExample.h"
#include "ExampleUtil.h"

#include <iostream>
#include <sstream>
#include <fstream>
#include <signal.h>

// In this example we will run NativeAdapter in multi collector mode.
// Multi collector interface always use symbol monitor.
// SubscriptionMonitoringParams class will be used to pass monitoring parameters.
// CollectorParams class will be used to pass parameters to multi collector.

namespace Global
{
	int sleep_time = 1000;
	bool exit_requested = false;
	std::string collector_name = "native_multi_collector";
}


class NativeAdapterMultiCollector : public omd::MultiCollectorBase
{
public:
	NativeAdapterMultiCollector(const omd::CollectorParams& collector_params,
								const omd::SubscriptionMonitoringParams& monitoring_params)
		: MultiCollectorBase(collector_params, monitoring_params)
	{

	}

	virtual ~NativeAdapterMultiCollector()
	{

	}

	virtual omd::AdapterBase* create_adapter(const char* context, const char* db_name, const char* mount, bool is_multi)
	{
		NativeAdapterExample* adapter = new NativeAdapterExample();
		return adapter;
	}
};


static void sigint(int signal)
{
	Global::exit_requested = true;
}


int main(int argc, const char* argv[])
{
	try
	{
		// The OneTickLib shall be initialilzed before any call to OneTick API.
		omd::OneTickLib lib(NULL);

		ExampleUtil::CmdLine options(argc,argv);
		// Getting collector parameters from command line.
		std::string context = options.getValue("context", "DEFAULT");
		std::string db_name = options.getValue("dbname", "TEST");
		std::string location = options.getValue("location", "PRIMARY");
		std::string comma_separated_mounts = options.getValue("mounts", "");
		std::string	symbol_file = options.getValue("symbol_file");
		std::string timeout_msec = options.getValue("timeout", "0");

		if (symbol_file.empty())
		{
			std::stringstream s;
			s << "Symbol file is not specified.";
			throw ExampleUtil::Exception(s.str());
		}
		
		// converting string into int milliseconds
		int msecs_to_run;
		std::istringstream (timeout_msec) >> msecs_to_run;

		bool collector_mode = true;
		unsigned char delimiter = 0;
		bool enable_unsubscription = true;
		int resubscription_interval = 0;
		omd::SubscriptionMonitoringParams monitoring_params(symbol_file.c_str(), collector_mode,
															resubscription_interval, delimiter,
															enable_unsubscription);

		monitoring_params.set_context_name(context.c_str());
		monitoring_params.set_db_name(db_name.c_str());

		omd::CollectorParams multi_collector_params(Global::collector_name.c_str(), context.c_str(),
													db_name.c_str(), location.c_str(),
													comma_separated_mounts.c_str());

		NativeAdapterMultiCollector native_multi_collector(multi_collector_params, monitoring_params);
		
		std::cout << "Starting native multi collector." << std::endl;
		native_multi_collector.start();

		signal(SIGINT, sigint);
		signal(SIGTERM, sigint);

		int already_running_msec = 0;
		while (false == native_multi_collector.multi_collector_exit_requested() &&
				false == Global::exit_requested)
		{
			omd::OneTickUtil::sleep_msec(Global::sleep_time);
			already_running_msec += Global::sleep_time;
			
			if (msecs_to_run && (msecs_to_run <= already_running_msec))
			{
				Global::exit_requested = true;
			}
		}

		native_multi_collector.stop();
	}
	catch (const ExampleUtil::Exception &ex)
	{
		std::cout << "CmdLine::Exception was thrown: " << ex.what() << std::endl;
		return -1;
	}
	catch (omd::Exception& err)
	{
		std::cout << "Exception was thrown: " << err.what() << std::endl;
		return -1;
	}
	catch (std::exception& err)
	{
		std::cout << "Exception was thrown: " << err.what() << std::endl;
		return -1;
	}

	std::cout << "Native multi collector finished." << std::endl;
	return 0;
}

