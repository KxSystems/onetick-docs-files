#include "client_lib/onetick.h"
#include "client_lib/OneTickMultiCollectorBase.h"

#include "RTAdapterExample.h"
#include "ExampleUtil.h"

#include <iostream>
#include <sstream>
#include <signal.h>


// In this example we will run RTAdapter in multi collector mode.
// Multi collector interface always use symbol monitor.
// SubscriptionMonitoringParams class will be used to pass monitoring parameters.
// CollectorParams class will be used to pass parameters to multi collector.


namespace Global
{
	bool exit_requested = false;
}


class RTAdapterMultiCollector : public omd::MultiCollectorBase
{
public:
	RTAdapterMultiCollector(const omd::CollectorParams& collector_params,
							const omd::SubscriptionMonitoringParams& monitoring_params)
		: MultiCollectorBase(collector_params, monitoring_params)
	{}
	
	virtual ~RTAdapterMultiCollector()
	{}
	
	virtual omd::AdapterBase* create_adapter(const char* context, const char* db_name, const char* mount, bool is_multi)
	{
		RTAdapterExample* adapter = new RTAdapterExample();
		adapter->enable_auto_heartbeat_generation();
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
		// The OneTickLib shall be initialized before any call to OneTick API.
		omd::OneTickLib lib(NULL);

		ExampleUtil::CmdLine options(argc,argv);
		// Getting collector parameters from command line.
		std::string context = options.getValue("context", "DEFAULT");
		std::string db_name = options.getValue("dbname", "TEST");
		std::string location = options.getValue("location", "PRIMARY");
		std::string comma_separated_mounts = options.getValue("mounts", "");
		std::string	symbol_file = options.getValue("symbol_file");
		std::string timeout_msec = options.getValue("timeout", "0");
		std::string collector_name = options.getValue("collector_name", "rt_multi_collector");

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

		omd::CollectorParams multi_collector_params(collector_name.c_str(), context.c_str(),
													db_name.c_str(), location.c_str(),
													comma_separated_mounts.c_str());

		RTAdapterMultiCollector rt_multi_collector(multi_collector_params, monitoring_params);
		
		std::cout << "Starting rt multi collector." << std::endl;
		rt_multi_collector.start();

		signal(SIGINT, sigint);
		signal(SIGTERM, sigint);

		int already_running_msec = 0;
		int sleep_time = 1000;
		while (false == rt_multi_collector.multi_collector_exit_requested() &&
				false == Global::exit_requested)
		{
			omd::OneTickUtil::sleep_msec(sleep_time);
			already_running_msec += sleep_time;
			
			if (msecs_to_run && (msecs_to_run <= already_running_msec))
			{
				Global::exit_requested = true;
			}
		}

		rt_multi_collector.stop();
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

	std::cout << "RT multi collector finished." << std::endl;
	return 0;
}
