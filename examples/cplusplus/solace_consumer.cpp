#include "client_lib/onetick.h"
#include "client_lib/OneTickSolaceConsumer.h"
#include "client_lib/OneTickLibVersionCheck.h"
#include "client_lib/OneTickUtil.h"

//#include <winsock.h>
#include "solClient.h"
#include "solClientMsg.h"

// #include "solClient.h"
// #include "solClientMsg.h"


#include <cstdio>
#include <iostream>
#include <cstring>
//#include <windows.h>
#include <sstream>
#include <memory>
#include <exception>


namespace Global
{
	int timeout = 0;
	std::string log_file;
	std::string error_file;

	std::string hostname;
	std::string username;
	std::string password;
	std::string vpn_name;
	omd::OT_vector <omd::OT_string> topics;
	std::string queue_name;
	std::string context_name;
	std::string db_name;
	std::string location;
	std::string mount_name;
}

void sleep_milli(unsigned milliseconds)
{
	omd::OneTickUtil::sleep_msec(milliseconds);
}

class OTSolaceConsumer : public OneTickSolaceConsumer
{
public:
	OTSolaceConsumer(omd::SerializedBufferReader *reader, const char *hostname, const char *username, const char *password, const char *vpn)
		: OneTickSolaceConsumer(reader, hostname, username, password, vpn)
		, tick_dump_writer(Global::context_name.c_str(), Global::db_name.c_str(), Global::location.c_str(), Global::mount_name.c_str())
		, tick_descriptor("TICK", false)
		, is_first_tick(true)
	{
		tick_dump_writer.set_auto_flush_interval(1000);
	}

private:
	struct Field
	{
		std::string name;
		std::string value;
	};

	virtual void process_solace_message(const OneTickSolaceMessage &message);
	bool split_and_check_if_changed(const std::string& s, std::vector<Field>* result);
	omd::TickDumpWriter tick_dump_writer;
	omd::TickDescriptorDynamic tick_descriptor;
	omd::TickDumpWriter::TickDescriptorHandle tick_descriptor_handle;

	bool is_first_tick;
	std::vector<std::string> last_message_feilds_;
};

class DummyReader : public omd::SerializedBufferReader
{
public:
	DummyReader(omd::EventProcessorOutputCallback& callback)
	{}

private:
	virtual void process_tick_descriptor(const char* buffer, int buffer_size, omd::OT_int64 closure, omd::timeval_t timestamp)
	{}
	virtual void process_tick(const char* message_type, const omd::tick_type_t &tick_type, const char* symbol_name, const char* buffer, int buffer_size, omd::OT_int64 closure, omd::timeval_t timestamp, const omd::Consumer::Message::MetadataGetter* metadata_getter)
	{}
	virtual void process_data_quality_change(const char* symbol_name, const char* tick_type, const char* buffer, int buffer_size, omd::timeval_t timestamp)
	{}

	virtual void done()
	{}

	virtual void processs_error(const char* msg)
	{
		std::cerr << msg << std::endl;
	}
};

void main_func();
static void parse_options(int argc, char const * const *argv);


int main(int argc, char **argv)
{
	try
	{
		parse_options(argc, argv);
		main_func();
	}
	catch (omd::Exception const & error)
	{
		std::cerr << "Exception was thrown: " << error.what();
		exit(EXIT_FAILURE);
	}
	catch (std::exception const & error)
	{
		std::cerr << "Exception was thrown: " << error.what();
		exit(EXIT_FAILURE);
	}
	catch (...)
	{
		std::cerr << "Unrecognized exception was thrown";
		exit(EXIT_FAILURE);
	}
	exit(EXIT_SUCCESS);
}

void main_func()
{
	omd::OneTickLib one_tick_lib(NULL);
	ONE_TICK_LIB_VERSION_CHECK

		omd::EventProcessor::EmptyOutputCallback empty_callback;
	DummyReader dummy_reader(empty_callback);

	// create Solace consumer
	OTSolaceConsumer consumer(&dummy_reader, Global::hostname.c_str(), Global::username.c_str(), Global::password.c_str(), Global::vpn_name.c_str());

	omd::OT_string error_string;

	// only topic was specified, we wait for direct messages
	if (!Global::topics.empty() && Global::queue_name.empty())
	{
		if (consumer.subscribe_to_direct_msgs(Global::topics, Global::vpn_name.c_str(), &error_string) == false)
		{
			throw std::runtime_error(error_string.c_str());
		}
	}
	else if (Global::topics.empty() && !Global::queue_name.empty()) // only queue name was specified, we wait for guaranteed messages
	{
		int index = 0;
		const char *endpoint_props[7] = { 0, };
		endpoint_props[index++] = SOLCLIENT_ENDPOINT_PROP_ID;
		endpoint_props[index++] = SOLCLIENT_ENDPOINT_PROP_QUEUE;
		endpoint_props[index++] = SOLCLIENT_ENDPOINT_PROP_NAME;
		endpoint_props[index++] = Global::queue_name.c_str();
		endpoint_props[index++] = SOLCLIENT_ENDPOINT_PROP_PERMISSION;
		//endpoint_props[index++] = SOLCLIENT_ENDPOINT_PERM_DELETE; TODO make this configurable
		endpoint_props[index++] = SOLCLIENT_ENDPOINT_PERM_CONSUME;
		if (consumer.subscribe_to_guaranteed_msgs(Global::queue_name.c_str(), (const char **)endpoint_props, Global::vpn_name.c_str(), &error_string) == false)
		{
			throw std::runtime_error(error_string.c_str());
		}
	}
	// both topic and queue name were specified, topic to queue mapping will be used
	else if (consumer.subscribe_with_topic_to_queue_mapping(Global::queue_name.c_str(), Global::vpn_name.c_str(), Global::topics, &error_string) == false)
	{
		throw std::runtime_error(error_string.c_str());
	}

	if (Global::timeout)
	{
		sleep_milli(Global::timeout);
		//consumer.process_fatal_error("Timed out");
		//sleep_milli(2000);
	}
	else
	{
		int sleep_time = 1000;
		while (false == consumer.stop_requested())
		{
			sleep_milli(sleep_time);
		}
	}
}

static void parse_options(int argc, char const * const *argv)
{
	for (int i = 1; i < argc; ++i)
	{
		if (strcmp(argv[i], "-hostname") == 0)
		{
			++i;
			if (i >= argc)
			{
				throw std::invalid_argument("Invalid parameters: no value provided for -hostname");
			}
			Global::hostname = argv[i];
		}
		else if (strcmp(argv[i], "-username") == 0)
		{
			++i;
			if (i >= argc)
			{
				throw std::invalid_argument("Invalid parameters: no value provided for -username");
			}
			Global::username = argv[i];
		}
		else if (strcmp(argv[i], "-password") == 0)
		{
			++i;
			if (i >= argc)
			{
				throw std::invalid_argument("Invalid parameters: no value provided for -password");
			}
			Global::password = argv[i];
		}
		else if (strcmp(argv[i], "-vpn") == 0)
		{
			++i;
			if (i >= argc)
			{
				throw std::invalid_argument("Invalid parameters: no value provided for -vpn");
			}
			Global::vpn_name = argv[i];
		}
		else if (strcmp(argv[i], "-topic") == 0)
		{
			++i;
			if (i >= argc)
			{
				throw std::invalid_argument("Invalid parameters: no value provided for -topic");
			}
			Global::topics.push_back(argv[i]);
		}
		else if (strcmp(argv[i], "-queue") == 0)
		{
			++i;
			if (i >= argc)
			{
				throw std::invalid_argument("Invalid parameters: no value provided for -queue");
			}
			Global::queue_name = argv[i];
		}
		else if (strcmp(argv[i], "-context") == 0)
		{
			++i;
			if (i >= argc)
			{
				throw std::invalid_argument("Invalid parameters: no value provided for -context");
			}
			Global::context_name = argv[i];
		}
		else if (strcmp(argv[i], "-dbname") == 0)
		{
			++i;
			if (i >= argc)
			{
				throw std::invalid_argument("Invalid parameters: no value provided for -dbname");
			}
			Global::db_name = argv[i];
		}
		else if (strcmp(argv[i], "-location") == 0)
		{
			++i;
			if (i >= argc)
			{
				throw std::invalid_argument("Invalid parameters: no value provided for -location");
			}
			Global::location = argv[i];
		}
		else if (strcmp(argv[i], "-mount_name") == 0 || strcmp(argv[i], "-mount") == 0)
		{
			++i;
			if (i >= argc)
			{
				throw std::invalid_argument("Invalid parameters: no value provided for -mount_name/-mount");
			}
			Global::mount_name = argv[i];
		}
		else if (strcmp(argv[i], "-timeout") == 0)
		{
			++i;
			Global::timeout = std::stoi(argv[i]);
			if (Global::timeout <= 0)
			{
				throw std::invalid_argument("Invalid parameters: -timeout");
			}
		}
	}
	if (Global::db_name.empty())
	{
		throw std::invalid_argument("dbname was not specified");
	}
	if (Global::queue_name.empty() && Global::topics.empty())
	{
		throw std::runtime_error("Either queue or topic should be specified.");
	}
	if (Global::hostname.empty())
	{
		throw std::runtime_error("hostname was not specified.");
	}
	if (Global::username.empty())
	{
		throw std::runtime_error("username was not specified.");
	}
	if (Global::password.empty())
	{
		throw std::runtime_error("password was not specified.");
	}
	if (Global::vpn_name.empty())
	{
		throw std::runtime_error("vpn was not specified.");
	}
	if (Global::context_name.empty())
	{
		Global::context_name = "DEFAULT";
	}
	if (Global::mount_name.empty())
	{
		Global::mount_name = "mount1";
	}
	if (Global::location.empty())
	{
		Global::location = "PRIMARY";
	}
}


bool OTSolaceConsumer::split_and_check_if_changed(const std::string& s, std::vector<Field>* result)
{
	std::istringstream iss(s);
	std::string item;
	while (std::getline(iss, item, '|')) {
		Field field;
		std::istringstream iss(item);
		std::getline(std::getline(iss, field.name, '=') >> std::ws, field.value);
		if (0 == field.name.compare("TICK_STATUS"))
		{
			// skip special fields
		}
		else
		{
			result->push_back(field);
		}
	}

	bool fields_changed = false;
	std::size_t curr_num_of_fields = result->size();
	if (this->last_message_feilds_.size() == curr_num_of_fields)
	{
		for (std::size_t i = 0; i < curr_num_of_fields; ++i)
		{
			if (this->last_message_feilds_[i].compare((*result)[i].name) != 0)
			{
				this->last_message_feilds_[i] = (*result)[i].name;
				fields_changed = true;
			}
		}
	}
	else
	{
		fields_changed = true;
		this->last_message_feilds_.clear();
		this->last_message_feilds_.reserve(curr_num_of_fields);
		for (std::size_t i = 0; i < curr_num_of_fields; ++i)
		{
			this->last_message_feilds_.push_back((*result)[i].name);
		}
	}

	return fields_changed;
}


void OTSolaceConsumer::process_solace_message(const OneTickSolaceMessage &msg)
{
	if (0 != msg.message_type.compare(omd::OT_string("MESSAGE_NAME_VALUE_PAIRS")))
	{
		throw std::runtime_error("Invalid message type. Solace consumer expects name value pairs only.");
	}

	// For this particular example each message should have on solace field
	//  containing name=value pairs, splitted by '|' delimiter
	if (1 != msg.message_fields.size() || omd::DataType::TYPE_STRING != msg.message_fields[0].data_type)
	{
		throw std::runtime_error("Only 1 solace string field is expected in solace consumer example.");
	}

	std::vector < Field > splitted_feilds;
	std::string solace_string_buffer = std::string(msg.message_fields[0].string_field_value.c_str());
	if (split_and_check_if_changed(solace_string_buffer, &splitted_feilds) && false == this->is_first_tick)
	{
		throw std::runtime_error("Tick descriptor change is not supported.");
	}

	if (this->is_first_tick)
	{
		this->tick_descriptor = omd::TickDescriptorDynamic("TICK", false);
		for (int i = 0; i < splitted_feilds.size(); ++i)
		{
			this->tick_descriptor.add_varstring_field(splitted_feilds[i].name.c_str());
		}
		this->tick_descriptor_handle = this->tick_dump_writer.submit_tick_descriptor(this->tick_descriptor);
		this->is_first_tick = false;
	}

	std::unique_ptr<omd::DynamicTick> tick_ptr(new omd::DynamicTick(this->tick_descriptor_handle));
	std::string symbol_name;
	std::string tick_type;

	symbol_name = (msg.symbol_name.empty() ? "DUMMY" : msg.symbol_name);
	tick_type = (msg.tick_type.empty() ? "TRD" : msg.tick_type);
	symbol_name = symbol_name + "-" + tick_type;
	if (msg.tick_type.empty())
	{
		tick_type = "TRD";
	}
	for (int i = 0; i < splitted_feilds.size(); ++i)
	{
		tick_ptr->set_value(splitted_feilds[i].name.c_str(), splitted_feilds[i].value);
	}

	this->tick_dump_writer.submit_tick(symbol_name.c_str(), this->tick_descriptor_handle, msg.timestamp, *tick_ptr);
}
