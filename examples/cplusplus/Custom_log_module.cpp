#include <sstream>
#include "client_lib/onetick.h"
#include "client_lib/OneTickLibVersionCheck.h"


/*
    This example implements a simple log module to demonstrate 
    OneTickLoggingModule API. With this API, one can develop custom logging module which can intercept log messages submitted by OneTick daemon processes and process them in an arbitrary way 
    The code using this API must be built as a shared library.

    The tick_server will load the shared library and call methods from library as needed.
	
    To run this example,
    - Build this code as shared library using command specified in README.txt
    - copy the resulted Custom_log_module.dll or (Custom_log_module.so, depending on system) to "\bin" directiory of your OneTick destribution
        e.g. OMD\one_market_data\one_tick\bin
    - add the following line to $ONE_TICK_CONFIG file used by OneTick daemon processes:
	SERVER_LOGGING_MODULE=Custom_log_module	
	SERVER_LOGGING_MODULE_PARAMETERS="LogFileSuffix=Custom_"
    
	This particular module logs the messages in the files named Custom_<log_filename_base>, where <log_filename_base> is supplied by OneTick daemon via set_log_filename_base method.
		
	- run tick_server and issue several queries  against it. Check the contents of the file named Custom_<log_filename_base> under the directory specified by SERVER_LOG_DIR parametere in $ONE_TICK_CONFIG file.
 
*/

class Custom_log_module: public omd::LoggingModule
{
	std::string log_file_suffix;
	std::string log_file_dir;
	FILE *log_file;
	public:
	
	virtual void set_instance_name(char const *instance_name)
	{
		std::string log_file_name=this->log_file_dir+"/"+std::string(instance_name)+this->log_file_suffix;
		this->log_file=fopen(log_file_name.c_str(),"w+");
		if (this->log_file==NULL)
		{
			std::stringstream msg;
			msg << "In Custom_log_module: error opening file ";
			msg << log_file_name.c_str();
			throw std::runtime_error(msg.str());
		}
	}
	virtual void destroy(void)
	{
		delete this;
	}
	virtual void notify(omd::Logger::severity_t severity,char const *msg)
	{
		fprintf(this->log_file,"%s\n",msg);
		fflush(this->log_file);
	}
	virtual bool should_disable_default_logging(void) const
	{
		return false;
	}
	Custom_log_module(omd::NameValuePairs const & name_value_pairs):log_file(NULL)
	{
		int num_name_value_pairs=name_value_pairs.size();
		for (int i=0;i<num_name_value_pairs;++i)
		{
			omd::NameValuePair const &name_value_pair=name_value_pairs.get_name_value_pair(i);
			if (strcmp(name_value_pair.get_name(),"LogFileSuffix")==0)
			{
				this->log_file_suffix=name_value_pair.get_value();
			}
			else if (strcmp(name_value_pair.get_name(),"LogFileDir")==0)
			{
				this->log_file_dir=name_value_pair.get_value();
			}
		}
		if (this->log_file_suffix.size()==0)
		{
			std::stringstream msg;
			msg << "In Custom_log_module: parameter LogFileSuffix was not specified. Please check the value of configuration parameter SERVER_LOGGING_MODULE_PARAMETERS";
			throw std::runtime_error(msg.str());
		}
		if (this->log_file_dir.size()==0)
		{
			std::stringstream msg;
			msg << "In Custom_log_module: parameter LogFileDir was not specified. Please check the value of configuration parameter SERVER_LOGGING_MODULE_PARAMETERS";
			throw std::runtime_error(msg.str());
		}
	}
	~Custom_log_module(void)
	{
		if (this->log_file!=NULL)
		{
			fclose(this->log_file);
		}
	}	
};

#ifdef _WIN32
#define DLL_EXPORT __declspec(dllexport)
#else
#define DLL_EXPORT
#endif //_WIN32

// library entry point
extern "C" DLL_EXPORT omd::LoggingModule *register_logging_module(omd::NameValuePairs const & name_value_pairs)
{
	ONE_TICK_LIB_VERSION_CHECK_FOR_MODULE(__FILE__);
	return new Custom_log_module(name_value_pairs);	
}
