#include <algorithm>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>
#include <exception>
#include <stdexcept>
#include <iostream>
#include <string>
#include <time.h>
#include <vector>
#include <map>
#include <memory>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <cctype>

#include "client_lib/onetick.h"
#include "client_lib/OneTickTickBlock.h"
#include "client_lib/OneTickPerTickScriptQuery.h"
#include "client_lib/OneTickCEPRequestPoolProcessor.h"
#include "client_lib/OneTickNetworking.h"
#include "client_lib/OneTickQInterface.h"
#include "client_lib/OneTickLibVersionCheck.h"


#ifdef WIN32

#include <windows.h>
#include <sys/timeb.h>

#define snprintf _snprintf
#define atoll _atoi64
#define LL_FORMAT_STRING "I64"

void get_current_time(omd::timeval_t *timeval)
{
	struct _timeb timer;
	_ftime(&timer);	
	timeval->tv_usec=timer.millitm*1000;
	timeval->tv_sec=timer.time;
}


void sleep_milli(unsigned milliseconds)
{
	Sleep((DWORD)(milliseconds));
}

#else

#include <sys/time.h>
#include <unistd.h>

#define LL_FORMAT_STRING "ll"

void get_current_time(omd::timeval_t *timeval)
{
	struct timeval cur_time;
	gettimeofday(&cur_time,NULL);
	timeval->tv_sec=cur_time.tv_sec;
	timeval->tv_usec=cur_time.tv_usec;
}
void sleep_milli(unsigned milliseconds)
{
	usleep(milliseconds * (omd::OT_int64)1000);
}

#endif


struct pool_test_params_t
{
	bool query_latest_time_range_flag;
	bool bypass_pool_flag;
	bool show_execution_time_flag;
	bool show_request_summary_only_flag;
	bool apply_times_daily_flag;
	std::string otq_query_names;
	std::string file_with_requests;
	std::string request_timezone;
	int num_worker_threads;
	int requests_per_sec;

	pool_test_params_t(void):query_latest_time_range_flag(false),bypass_pool_flag(false),show_execution_time_flag(true),show_request_summary_only_flag(false),apply_times_daily_flag(false),num_worker_threads(3),requests_per_sec(-1)
	{
	}
};

struct query_with_cursor_test_params_t
{
	std::string otq_query_name;
	std::string sql_query;
	std::string symbol_file_name;
	std::string request_timezone;
	omd::OT_int64 start_sec;
	omd::OT_int64 end_sec;
	omd::OT_int64 queue_size;
	omd::OT_int64 event_timeout_msec;
	bool bypass_cursor_flag;
	bool per_symbol_cursor_flag;
	bool show_execution_time_flag;

	query_with_cursor_test_params_t(void):start_sec(-1),end_sec(-1),queue_size(1000),event_timeout_msec(0),bypass_cursor_flag(false),per_symbol_cursor_flag(false),show_execution_time_flag(true)
	{
	}
};

struct dynamic_config_test_params_t
{
	std::string tick_servers_location;
	std::string otq_query_name;
	std::string otq_file_path;

	dynamic_config_test_params_t(void)
	{
	}
}; 

struct describe_otq_test_params_t
{
	std::string otq_file_name;
};

struct save_and_load_otq_test_params_t
{
	std::string otq_file_name;
};

struct save_and_load_chain_query_test_params_t
{
	std::string otq_file_name;
};

struct save_and_load_sql_query_test_params_t
{
	std::string otq_file_name;
};

struct corp_actions_q_interface_test_params_t
{
	std::string symbology;
	std::string symbol;
	omd::OT_int64 symbol_date;
	omd::OT_int64 adjustment_date;
	std::string adjustment_rule;
	std::string adjustment_types;
	std::string input_file;
};

struct graph_test_params_t
{
	std::vector <std::string> symbols;
	std::string start_time_str;
	std::string end_time_str;
	std::string timezone;
	std::string otq_save_dir;
};

struct server_monitor_test_params_t 
{
	std::string username;
};

struct create_multistage_query_otq_test_params_t
{
	std::vector <std::string> symbols;
	std::string symbol_file_name;
	std::string start_time_str;
	std::string end_time_str;
	int symbol_date;
	std::string timezone;
	bool apply_times_daily_flag;
	bool running_query_flag;
	std::string otq_file_name;

	create_multistage_query_otq_test_params_t(void):symbol_date(-1),apply_times_daily_flag(false),running_query_flag(false)
	{
	}
}; 

struct multistage_query_test_params_t
{
	std::vector <std::string> symbols;
	std::string symbol_file_name;
	std::string start_time_str;
	std::string end_time_str;
	int symbol_date;
	std::string timezone;
	bool apply_times_daily_flag;
	bool running_query_flag;

	multistage_query_test_params_t(void):symbol_date(-1),apply_times_daily_flag(false),running_query_flag(false)
	{
	}
};

struct show_fields_of_last_raw_tick_test_params_t
{
	std::string mount_name;
	std::string fields;

};

struct collector_with_ticks_as_structures_test_params_t
{
	std::string mount_name;
	int date;
	bool allow_concurrent_writes_into_other_days_flag;

	collector_with_ticks_as_structures_test_params_t(void):date(-1),allow_concurrent_writes_into_other_days_flag(false)
	{
	}
};

struct logging_test_params_t
{
	std::string rolling_log_filename_base;
};

struct sql_query_test_params_t
{
	std::string sql;
};

struct tick_collection_test_params_t
{
	std::string otq_query_name;
};

struct time_expression_test_params_t
{
	std::string time_expression;
};

struct time_formatting_test_params_t
{
	std::string time_format;
	std::string timezone;
	omd::OT_int64 seconds;
	int nanos;
};

struct time_parsing_test_params_t
{
	std::string time_format;
	std::string timezone;
	std::string formatted_time;
};

struct serialize_tick_test_params_t
{
	std::string otq_query_name;
};

struct ot_expression_test_params_t
{
	std::string ot_expression;
};

struct query_level_callback_test_params_t
{
	std::string otq_query_name;
};

struct config_section_load_test_params_t
{
	std::string serialized_config_section;
};

struct user_provided_resource_limits_test_params_t
{
	std::string otq_file;
	std::string resource_limits;
};

struct query_auto_termination_test_params_t
{
	std::string otq_file;
	omd::OT_int64 auto_termination_limit;
	bool set_time_limit_via_otq_query_properties;
};

struct cep_request_pool_test_params_t
{
	std::string otq_file;
	std::string chain_query;
	std::string file_with_requests;
	std::string start_time_str;
	std::string symbol_start_time_offset_msec_str;
	std::string symbol_end_time_offset_msec_str;
	int max_expected_symbols;
	int max_symbols_per_query;
	int num_threads_per_db;
	int timeout_msec;
	bool unsubscribe_by_symbol_name_flag;
};

enum network_packets_type_t
{
	UDP = 1,
	TCP = 2
};

struct network_packet_analyzer_api_test_params_t
{
	std::string input_file;
	omd::Networking::NetworkPacketParser::record_type_t input_format;
	network_packets_type_t packets_type;

	network_packet_analyzer_api_test_params_t()
		: input_format(omd::Networking::NetworkPacketParser::RECORD_TYPE_PCAP)
		, packets_type(UDP)
	{
	}
};

struct code_ep_via_api_test_params_t
{
	std::string language;
	std::string udf_type;
	std::string code_entry_method;
	std::string source_file_path;
	std::string code_name;
	std::string code_parameters;
	std::string support_multiple_sources;
	std::string remove_gen_code_when_done;
	std::string tick_type;
	std::string code_hash;
};

struct otq_query_time_expressions_test_params_t
{
	std::string otq_query;
	std::string start_time;
	std::string end_time;
	std::string start_expression;
	std::string end_expression;
};

struct in_memory_py_files_test_params_t
{
	std::string otq_query;
};

namespace
{
int global_date=0;
std::string global_database_name;
std::string global_config_file_name;
std::string global_context_name;
std::string global_username;
bool global_configured_time_ranges_test_flag=false;
bool global_corp_actions_q_interface_test_flag = false;
bool global_describe_otq_test_flag=false;
bool global_save_and_load_otq_test_flag=false;
bool global_save_and_load_chain_query_test_flag=false;
bool global_save_and_load_sql_query_test_flag=false;
bool global_graph_test_flag=false;
bool global_use_server_monitor_flag=false;
bool global_multistage_query_flag=false;
bool global_create_multistage_query_otq_flag=false;
bool global_show_fields_of_last_raw_tick_test_flag=false;
bool global_collector_with_ticks_as_structures_test_flag=false;
bool global_logging_test_flag=false;
bool global_sql_query_test_flag=false;
bool global_tick_collection_test_flag=false;
bool global_time_expression_test_flag=false;
bool global_time_formatting_test_flag=false;
bool global_time_parsing_test_flag=false;
bool global_serialize_tick_test_flag=false;
bool global_ot_expression_test_flag=false;
bool global_dynamic_config_test_flag=false;
bool global_show_config_test_flag=false;
bool global_request_pool_test_flag=false;
bool global_query_with_cursor_test_flag=false;
bool global_nested_otq_ep_test_flag = false;
bool global_special_query_properties_test_flag = false;
bool global_otq_as_ep_test_flag = false;
std::string global_nested_otq_save_dir;
std::string global_otq_as_ep_save_dir;
std::string global_otq_as_ep_username;
bool global_named_queue_test_flag=false;
bool global_remote_named_queue_test_flag=false;
bool global_per_tick_script_query_test_flag=false;
std::string global_otq_query_names;
bool global_chain_to_graph_conversion_flag=false;
bool global_query_level_callback_test_flag=false;
bool global_synchronous_cancellation_test_flag=false;
bool global_config_section_load_test_flag=false;
bool global_user_provided_resource_limits_test_flag=false;
bool global_query_auto_termination_test_flag=false;
bool global_cep_request_pool_test_flag=false;
bool global_load_context_test_flag=false;
bool global_load_main_config_test_flag=false;
bool global_encrypted_otq_test_flag=false;
bool global_network_packet_analyzer_api_test_flag=false;
bool global_yyyymmddhhmmss_to_timeval_test_flag=false;
bool global_request_group_save_to_memory_test_flag = false;
bool global_otq_query_ep_with_save_to_memory_test_flag = false;
bool global_code_ep_via_api_test_flag = false;
bool global_otq_query_time_expressions_test_flag = false;
bool global_in_memory_py_files_test_flag = false;
bool global_db_index_info_test_flag = false;
bool global_show_db_tick_types_test_flag = false;
bool global_block_processing_test_flag = false;
corp_actions_q_interface_test_params_t global_corp_actions_q_interface_test_params;
pool_test_params_t global_pool_test_params;
query_with_cursor_test_params_t global_query_with_cursor_test_params;
dynamic_config_test_params_t global_dynamic_config_test_params;
describe_otq_test_params_t global_describe_otq_test_params;
save_and_load_otq_test_params_t global_save_and_load_otq_test_params;
save_and_load_chain_query_test_params_t global_save_and_load_chain_query_test_params;
save_and_load_sql_query_test_params_t global_save_and_load_sql_query_test_params;
graph_test_params_t global_graph_test_params;
server_monitor_test_params_t global_server_monitor_test_params;
create_multistage_query_otq_test_params_t global_create_multistage_query_otq_test_params;
multistage_query_test_params_t global_multistage_query_test_params;
show_fields_of_last_raw_tick_test_params_t global_show_fields_of_last_raw_tick_test_params;
collector_with_ticks_as_structures_test_params_t global_collector_with_ticks_as_structures_test_params;
logging_test_params_t global_logging_test_params;
sql_query_test_params_t global_sql_query_test_params;
tick_collection_test_params_t global_tick_collection_test_params;
time_expression_test_params_t global_time_expression_test_params;
time_formatting_test_params_t global_time_formatting_test_params;
time_parsing_test_params_t global_time_parsing_test_params;
serialize_tick_test_params_t global_serialize_tick_test_params;
ot_expression_test_params_t global_ot_expression_test_params;
query_level_callback_test_params_t global_query_level_callback_test_params;
config_section_load_test_params_t global_config_section_load_test_params;
user_provided_resource_limits_test_params_t global_user_provided_resource_limits_test_params;
query_auto_termination_test_params_t global_query_auto_termination_test_params;
cep_request_pool_test_params_t global_cep_request_pool_test_params;
network_packet_analyzer_api_test_params_t global_network_packet_analyzer_api_test_params;
code_ep_via_api_test_params_t global_code_ep_via_api_test_params;
otq_query_time_expressions_test_params_t global_otq_query_time_expressions_test_params;
in_memory_py_files_test_params_t global_in_memory_py_files_test_params;
};


static void main_func(int date, bool configured_time_ranges_test_flag, bool corp_actions_q_interface_test_flag, bool describe_otq_test_flag, bool save_and_load_otq_test_flag, bool save_and_load_chain_query_test_flag, bool save_and_load_sql_query_test_flag, bool graph_test_flag, bool use_server_monitor_test_flag, bool multistage_query_test_flag, bool create_multistage_query_otq_test_flag, bool show_fields_of_last_raw_tick_test_flag, bool collector_with_ticks_as_structures_test_flag, bool logging_test_flag, bool sql_query_test_flag, bool tick_collection_test_flag, bool time_expression_test_flag, bool time_formatting_test_flag, bool time_parsing_test_flag, bool serialize_tick_test_flag, bool ot_expression_test_flag, bool dynamic_config_test_flag, bool show_config_test_flag, bool request_pool_test_flag, bool query_with_cursor_test_flag, bool nested_otq_ep_test, bool special_query_properties_test_flag, bool otq_as_ep, bool named_queue_test_flag, bool remote_named_queue_test_flag, bool per_tick_scirpt_query_test_flag, bool chain_to_graph_conversion_test, bool query_level_callback_test_flag, bool config_section_load_test_flag, bool synchronous_cancellation, bool user_provided_resource_limits_test_flag, bool query_auto_termination_test_flag, bool cep_request_pool_test_flag, bool load_context_test_flag, bool load_main_config_test_flag, bool encrypted_otq_test_flag, bool network_packet_analyzer_api_test_flag, bool yyyymmddhhmmss_to_timeval_test_flag, bool request_group_save_to_memory_test_flag, bool otq_query_ep_with_save_to_memory_test_flag, bool code_ep_via_api_test_flag, bool otq_query_time_expressions_test_flag, bool in_memory_py_files_test_flag, bool db_index_info_test_flag, bool show_db_tick_types_test_flag, corp_actions_q_interface_test_params_t const& corp_actions_q_interface_test_params, describe_otq_test_params_t const &describe_otq_test_params, save_and_load_otq_test_params_t const &save_and_load_otq_test_params, save_and_load_chain_query_test_params_t const &save_and_load_chain_query_test_params, save_and_load_sql_query_test_params_t const &save_and_load_sql_query_test_params, graph_test_params_t const &graph_test_params, server_monitor_test_params_t const &server_monitor_test_params, multistage_query_test_params_t const &multistage_query_test_params, create_multistage_query_otq_test_params_t const &create_multistage_query_otq_test_params, show_fields_of_last_raw_tick_test_params_t const &show_fields_of_last_raw_tick_test_params, collector_with_ticks_as_structures_test_params_t const &collector_with_ticks_as_structures_test_params, logging_test_params_t const &logging_test_params, sql_query_test_params_t const &sql_query_test_params, tick_collection_test_params_t const &tick_collection_test_params, time_expression_test_params_t const &time_expression_test_params, time_formatting_test_params_t const &time_formatting_test_params, time_parsing_test_params_t const &time_parsing_test_params, serialize_tick_test_params_t const& serialize_tick_test_params, ot_expression_test_params_t const &ot_expression_test_params, dynamic_config_test_params_t const &dynamic_config_test_params, pool_test_params_t const &pool_test_params, query_with_cursor_test_params_t const &query_with_cursor_test_params, query_level_callback_test_params_t const &query_level_callback_test_params, config_section_load_test_params_t const &config_section_load_test_params, user_provided_resource_limits_test_params_t const &user_provided_resource_limits_test_params, query_auto_termination_test_params_t const &query_auto_termination_test_params, cep_request_pool_test_params_t const &cep_request_params, network_packet_analyzer_api_test_params_t const &network_packet_analyzer_api_test_params, code_ep_via_api_test_params_t const & code_ep_via_api_test_params, otq_query_time_expressions_test_params_t const & otq_query_time_expressions_test_params, in_memory_py_files_test_params_t const & in_memory_py_files_test_params, char const *database_name, char const *config_file_name, char const *context_name);

static void process_request_directly(omd::Connection &connection,char const *otq_query_name,omd::RequestGroup::TimeIntervalProperties const &time_interval_properties,omd::RequestPoolProcessor::RequestParameters const &request_parameters,omd::EventProcessor::OutputCallback &my_callback_object);
static void process_query_with_cursor(omd::Connection &connection,query_with_cursor_test_params_t const &query_with_cursor_test_params,omd::EventProcessor::OutputCallback &my_callback_object,omd::OT_int64 *tick_counter);
static void process_sql_query_with_cursor(omd::Connection& connection, query_with_cursor_test_params_t const& query_with_cursor_test_params, omd::EventProcessor::OutputCallback& callback_object, omd::OT_int64* tick_counter);
static void extract_otq_query_parameters_from_string(char const *buffer_start,char const *buffer_end,omd::RequestGroup::otq_parameters_t *otq_parameters);
static void extract_symbols_names_from_file(char const *filename,std::list<std::string> *symbol_names);
static void run_corp_actions_q_interface_test(corp_actions_q_interface_test_params_t const& corp_actions_q_interface_test_params, char const* context_name);
static void run_dynamic_config_test(dynamic_config_test_params_t const &dynamic_config_test_params,char const *context_name);
static void run_describe_otq_test(describe_otq_test_params_t const &describe_otq_test_params,omd::Connection &connection);
static void run_save_and_load_otq_test(save_and_load_otq_test_params_t const &save_and_load_otq_test_params,omd::Connection &connection);
static void run_save_and_load_chain_query_test(save_and_load_chain_query_test_params_t const &save_and_load_chain_query_test_params,omd::Connection &connection);
static void run_save_and_load_sql_query_test(save_and_load_sql_query_test_params_t const &save_and_load_sql_query_test_params,omd::Connection &connection);
static void run_graph_test(graph_test_params_t const &graph_test_params,omd::Connection &connection);
void run_block_processing_test(omd::Connection &connection);
static void run_show_fields_of_last_raw_tick_test(show_fields_of_last_raw_tick_test_params_t const &show_fields_of_last_raw_tick_test_params,char const *context_name,char const *database_name);
void run_collector_with_ticks_as_structures_test(collector_with_ticks_as_structures_test_params_t const &collector_with_ticks_as_structures_test_params,char const *context_name,char const *database_name);
static void run_logging_test(logging_test_params_t const &logging_test_params,char const *context_name,char const *config_file_name);
static void run_sql_query_test(sql_query_test_params_t const &sql_query_test_params,char const *context_name);
static void run_tick_collection_test(tick_collection_test_params_t const &tick_collection_test_params,char const *context_name);
static void run_time_expression_test(time_expression_test_params_t const &time_expression_test_params);
static void run_time_formatting_test(time_formatting_test_params_t const &time_formatting_test_params);
static void run_time_parsing_test(time_parsing_test_params_t const &time_parsing_test_params);
static void run_serialize_tick_test(serialize_tick_test_params_t const &serialize_tick_test_params,char const *context_name);
static void run_ot_expression_test(ot_expression_test_params_t const &ot_expression_test_params);
static void parse_options(int argc, char const * const *argv);
static void usage(char const *program_name);
static void test_nested_otq_ep(omd::Connection &connection);
static void test_special_query_properties(omd::Connection &connection);
static void test_otq_as_ep(const char * context_name);
static void test_named_queues(omd::Connection &connection);
static void test_symbol_tick_collections_for_remote_named_queues_1(omd::Connection &connection);
static void test_symbol_tick_collections_for_remote_named_queues_2(omd::Connection &connection);
static void test_symbol_tick_collections_for_remote_named_queues_3(omd::Connection &connection);
#ifndef _UNIX_FLAVOR_SunOS
static void test_per_tick_script_query(omd::Connection &connection);
#endif
static void test_chain_to_graph_conversion(omd::Connection &connection);
static void run_server_monitor_test(server_monitor_test_params_t server_monitor_test_params, char const * context_name);
static void run_multistage_query_test(multistage_query_test_params_t multistage_query_test_params, const char * context, omd::Connection& connection);
static void run_create_multistage_query_otq_test(create_multistage_query_otq_test_params_t create_multistage_query_otq_test_params, const char * context, omd::Connection& connection);
static void run_query_level_callback_test(query_level_callback_test_params_t query_with_cursor_test_params, const char * context);
static void run_synchronous_kill_test(query_level_callback_test_params_t query_level_callback_test_params, const char * context);
static void run_config_section_load_test(config_section_load_test_params_t const &config_section_load_test_params);
static void convert_config_section_to_string(omd::OneTickConfig::ConfigSection const &config_section,std::string *result_config_str);
static void run_user_provided_resource_limits_test(user_provided_resource_limits_test_params_t const &params,char const *context_name);
static void run_query_auto_termination_test(query_auto_termination_test_params_t const &params,char const *context_name);
static void run_cep_request_pool_test(cep_request_pool_test_params_t const &params,char const *context_name);
static void run_load_context_test(char const *context_name);
static void run_load_main_config_test(void);
static void run_encrypted_otq_test(omd::Connection &connection);
static void run_network_packet_analyzer_api_test(network_packet_analyzer_api_test_params_t const &params);
static void run_yyyymmddhhmmss_to_timeval_test(void);
static void run_request_group_save_to_memory_test(void);
static void run_otq_query_ep_with_save_to_memory_test(void);
static void run_code_ep_via_api_test(code_ep_via_api_test_params_t const &params, const char *context_name);
static void run_otq_query_time_expressions_test(otq_query_time_expressions_test_params_t const &params, const char *context_name);
static void run_in_memory_py_files_test(in_memory_py_files_test_params_t const &params, const char *context_name);
static void run_db_index_info_test(const char *context_name, const char *db_name);
static void chack_access_show_db_tick_types_test(const char *context_name, const char *db_name);

class MyCallbackObject : public omd::EventProcessor::OutputCallback
{
	std::string _symbol_name;
	std::string _query_name;
	std::string _label;
	omd::OT_int64 _num_ticks;
	omd::timeval_t _start_time;

	omd::TickDescriptor *tick_descriptor;
	bool show_request_summary_only_flag;
	bool skip_timestamps_in_output_flag;

	public:

	void process_symbol_name(char const *symbol_name)
	{
//		printf("setting symbol_name=%s\n",symbol_name);
		_symbol_name=symbol_name;
	}
	void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor_param)
	{
		if (this->show_request_summary_only_flag==true)
		{
			return;
		}
		delete this->tick_descriptor;
		this->tick_descriptor=new omd::TickDescriptor(tick_descriptor_param);
/*
		printf("processing tick descriptor for %s %s %s\n",_symbol_name.c_str(),_query_name.c_str(),_label.c_str());
		int num_fields=tick_descriptor_param.get_num_of_fields();
		for (int i=0;i<num_fields;++i)
		{
			omd::TickField field=tick_descriptor_param.get_field(i);
			if (i>0)
			{
				printf(",");	
			}
			printf("%s",field.get_name());
			
		}
		printf("\n");
*/
		
	}
	void process_event(omd::Tick const &tick,omd::timeval_t const &time)
	{
		if (this->show_request_summary_only_flag==true)
		{
			++_num_ticks;
			return;
		}
		char tick_msg[2056];
		char *current_str=tick_msg;
		int written_bytes=0;
		if (this->skip_timestamps_in_output_flag==false)
		{
			written_bytes+=snprintf(tick_msg+written_bytes,sizeof(tick_msg)-written_bytes,"processing tick for %s,%s,%s,%" LL_FORMAT_STRING "d.%06d",_symbol_name.c_str(),_label.c_str(),_query_name.c_str(),time.tv_sec,time.tv_usec);
		}
		else
		{
			written_bytes+=snprintf(tick_msg+written_bytes,sizeof(tick_msg)-written_bytes,"processing tick for %s,%s,%s",_symbol_name.c_str(),_label.c_str(),_query_name.c_str());
		}
		int num_fields=this->tick_descriptor->get_num_of_fields();
		for (int i=0;i<num_fields;++i)
		{
			written_bytes+=snprintf(tick_msg+written_bytes,sizeof(tick_msg)-written_bytes,",");	
			omd::TickField const &field=this->tick_descriptor->get_field(i);
			if (field.get_type()==omd::DataType::TYPE_STRING)
			{
				char string_field_buf[256];		
				int num_read_bytes; 
				tick.get_bytes(i,string_field_buf,sizeof(string_field_buf)-1,&num_read_bytes);
				string_field_buf[num_read_bytes]=0;
				written_bytes+=snprintf(tick_msg+written_bytes,sizeof(tick_msg)-written_bytes,"%s",string_field_buf);	
			}
			else
			{
				written_bytes+=snprintf(tick_msg+written_bytes,sizeof(tick_msg)-written_bytes,"%f",tick.get_double(i));	
			}
		}
		printf("%s\n",tick_msg);
	}
	void done(void)
	{
//		printf("processing done for %s %s %s\n",_symbol_name.c_str(),_query_name.c_str(),_label.c_str());
		if (this->show_request_summary_only_flag==true)
		{
			omd::timeval_t end_time;	
			get_current_time(&end_time);
			int expired_msec=(end_time.tv_sec-_start_time.tv_sec)*1000+(end_time.tv_usec-_start_time.tv_usec)/1000;
			printf("%s,%s,%s,%d,%d\n",_symbol_name.c_str(),_query_name.c_str(),_label.c_str(),(int)_num_ticks,expired_msec);
		}
	}
	void process_error(int error_code,char const *error_msg)
	{
		printf("processing error %d for %s %s %s :%s\n",error_code,_symbol_name.c_str(),_query_name.c_str(),_label.c_str(),error_msg);
	}

	virtual OutputCallback *replicate(void) const
	{
		MyCallbackObject *replica=new MyCallbackObject(this->_label.c_str(),this->show_request_summary_only_flag,this->skip_timestamps_in_output_flag);
		replica->set_query_name(this->_query_name.c_str());
		
		return replica;
	}
	virtual void destroy(void)
	{
		delete this;
	}
	void set_query_name(char const *query_name)
	{
		_query_name=query_name;
	}
	~MyCallbackObject(void)
	{
		delete this->tick_descriptor;
	}
	MyCallbackObject(char const *label,bool show_request_summary_only_flag):_label(label),tick_descriptor(NULL),show_request_summary_only_flag(show_request_summary_only_flag),_num_ticks(0),skip_timestamps_in_output_flag(false)
	{
		get_current_time(&_start_time);
	}
	MyCallbackObject(char const *label,bool show_request_summary_only_flag,bool skip_timestamps_in_output_flag):_label(label),tick_descriptor(NULL),show_request_summary_only_flag(show_request_summary_only_flag),_num_ticks(0),skip_timestamps_in_output_flag(skip_timestamps_in_output_flag)
	{
		get_current_time(&_start_time);
	}
};

class SerializeTickCallbackObject : public omd::EventProcessor::OutputCallback
{
	omd::TickDescriptor* tick_descriptor;
	omd::OT_int64 total_byte_sum;
	omd::OT_int64 total_written_bytes;

	virtual OutputCallback *replicate(void) const
	{
		SerializeTickCallbackObject *replica=new SerializeTickCallbackObject;
		
		return replica;
	}
	virtual void destroy(void)
	{
		delete this;
	}
	void process_event(omd::Tick const &tick,omd::timeval_t const &time)
	{
		char buffer[10000];
		bool network_byte_order_flag=true;
		int full_tick_size;
		int written_bytes=tick.serialize(*this->tick_descriptor,time,buffer,sizeof(buffer),network_byte_order_flag,&full_tick_size);
		omd::OT_int64 byte_sum=0;
		for (int i=0;i<written_bytes;++i)
		{
			byte_sum+=buffer[i];
		}
		this->total_byte_sum+=byte_sum;
		this->total_written_bytes+=written_bytes;
	}

	virtual void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor_param)
	{
		delete this->tick_descriptor;
		this->tick_descriptor = new omd::TickDescriptor(tick_descriptor_param);
	}

	void done(void)
	{
		printf("In serialize tick test:\n");
		printf("Total byte sum:%" LL_FORMAT_STRING "d\n",this->total_byte_sum);
		printf("Total written bytes:%" LL_FORMAT_STRING "d\n",this->total_written_bytes);
	}

	public:
	SerializeTickCallbackObject(void):tick_descriptor(NULL),total_byte_sum(0),total_written_bytes(0)
	{
	}

	~SerializeTickCallbackObject(void)
	{
		delete this->tick_descriptor;
	}
};

/// Output callback for CREATE_TICK_BLOCKS (root EP): sums the \c IVAL integer field across ticks in each \ref omd::TickBlock in \c process_events.
class BlockSumTickBlockOutputCallback : public omd::EventProcessor::OutputCallback
{
	omd::TickDescriptor *tick_descriptor;
	omd::OT_int64 grand_total_int_sum;
	int num_blocks;

	virtual OutputCallback *replicate(void) const
	{
		return new BlockSumTickBlockOutputCallback;
	}
	virtual void destroy(void)
	{
		delete this;
	}
	virtual void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor_param)
	{
		delete this->tick_descriptor;
		this->tick_descriptor = new omd::TickDescriptor(tick_descriptor_param);
	}
	virtual void process_event(omd::Tick const &tick, omd::timeval_t const &time)
	{
	}
	virtual void process_events(omd::TickBlock const &block, omd::OT_vector<omd::timeval_t> const &timestamps)
	{
		int const n = block.get_num_ticks();
		if (n <= 0)
		{
			return;
		}
		omd::OT_int64 block_sum = 0;
		for (int t = 0; t < n; ++t)
		{
			block_sum += block.get_int("IVAL", t);
		}
		this->grand_total_int_sum += block_sum;
		++this->num_blocks;
		printf("block_processing_test: block %d int sum=%" LL_FORMAT_STRING "d (ticks in block=%d)\n",
			this->num_blocks, block_sum, n);
	}
	virtual void done(void)
	{
		printf("block_processing_test: %d blocks, cumulative sum of per-block sums=%" LL_FORMAT_STRING "d\n",
			this->num_blocks, this->grand_total_int_sum);
	}

public:
	BlockSumTickBlockOutputCallback(void)
		: tick_descriptor(NULL)
		, grand_total_int_sum(0)
		, num_blocks(0)
	{
	}
	~BlockSumTickBlockOutputCallback(void)
	{
		delete this->tick_descriptor;
	}
};

class TickCollectionCallbackObject : public omd::EventProcessor::OutputCallback
{
	omd::TickCollection tick_collection;
	int num_of_fields;
	virtual OutputCallback *replicate(void) const
	{
		TickCollectionCallbackObject *replica=new TickCollectionCallbackObject;
		
		return replica;
	}
	virtual void destroy(void)
	{
		delete this;
	}
	void process_event(omd::Tick const &tick,omd::timeval_t const &time)
	{
		this->tick_collection.add_tick(tick,time);
	}
	void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor)
	{
		this->num_of_fields=tick_descriptor.get_num_of_fields();
		this->tick_collection.add_tick_descriptor(tick_descriptor);
	}
	void done(void)
	{
		omd::TickCollection::const_iterator it=this->tick_collection.cbegin();
		omd::TickCollection::const_iterator end_it=this->tick_collection.cend();
		for (int i=0;it!=end_it;++it,++i)
		{
			printf("printing tick collection\n");
			omd::TickCollection::CollectionTick tick=*it;
			if (i < 2)
			{
				for (int field_index=0;field_index < num_of_fields;++field_index)
				{
					printf("field %d, type %d, value size %d\n",field_index,(int)tick.get_type(field_index),tick.get_size(field_index));
				}
			}
			//extract first field of the tick as a string. This is to add a reg test for get_string on numeric fields 
			std::string val;
			tick.get_string(0,val);
			printf("first field value is %s\n",val.c_str());
		}
	}

	public:
	TickCollectionCallbackObject(void):num_of_fields(0)
	{
	}
};

class MyQueryLevelCallback : public omd::QueryLevelCallback
{
	std::map<omd::OT_string , int> query_id_map;
	int counter;
	bool progress_received;
	std::string *global_query_id;

	bool report_progress()
	{
		return true;
	}
	bool report_query_splitting()
	{
		return true;
	}
	bool report_allocations()
	{
		return true;
	}

	virtual void process_child_creation(omd::OT_string const&  parent_query_id, omd::OT_string const&  child_query_id, omd::QueryLevelCallback::partition_type_t partition_type_param, const name_value_pairs_t& name_value_pairs)
	{
		int parent_query_number;
		if(query_id_map.empty()==true)
		{
			parent_query_number=++counter;
			query_id_map[parent_query_id]=parent_query_number;
		}
		else
		{
			parent_query_number=query_id_map[parent_query_id];
		}
		int child_query_number=++counter;
		query_id_map[child_query_id]=child_query_number;
		if(partition_type_param!=omd::QueryLevelCallback::SPLIT_BY_THREAD)
		{
			printf("parent query %d created child query %d, splitting reason number %d \n",parent_query_number,child_query_number,(int)partition_type_param);
		}
		else
		{
			printf("query %d created new thread \n",parent_query_number);
		}
	}
	virtual void process_allocations_report(omd::OT_string const&  query_id, omd::OT_int64 total_allocated, omd::OT_int64 total_deallocated, omd::OT_int64 peak_allocated)
	{
		printf("query %d allocation report received. \n",query_id_map[query_id]);
	}
	virtual void process_global_query_id(char const *global_query_id_param)
	{
		if (this->global_query_id!=NULL)
		{
			this->global_query_id->assign(global_query_id_param);
		}
	}
	virtual void process_query_progress(omd::OT_string const& query_id, double progress_percentage)
	{
		progress_received=true;
	}

public:
	MyQueryLevelCallback(std::string *global_query_id_param)
		: global_query_id(global_query_id_param)
		, counter(0)
		, progress_received(false)
	{}
	~MyQueryLevelCallback()
	{
		if(progress_received==true)
		{
			printf("progress received\n");
		}
	}
};

class TickCountCallbackObject : public omd::EventProcessor::OutputCallback
{
public:
	typedef std::map<omd::OT_int64, int> ticks_per_thread_t;
private:
	omd::OT_int64 *shared_tick_counter;
	ticks_per_thread_t *ticks_per_thread;
	omd::OneTickUtil::Mutex *per_thread_counter_mutex;
public:
	void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor_param)
	{
	}
	void process_symbol_name(char const *symbol_name)
	{
	}
	void process_event(omd::Tick const &tick,omd::timeval_t const &time)
	{
		(*this->shared_tick_counter)++;
		if (*this->shared_tick_counter % 100000==0)
		{
#ifdef WIN32
			printf("processed %I64d ticks\n",*this->shared_tick_counter);
#else
			printf("processed %lld ticks\n",*this->shared_tick_counter);
#endif
		}
		if (this->ticks_per_thread != NULL)
		{
			omd::OT_int64 current_thread_id = omd::OneTickUtil::get_current_thread_id();
			omd::OneTickUtil::MutexLocker l(*this->per_thread_counter_mutex);
			ticks_per_thread_t::iterator it = this->ticks_per_thread->insert(ticks_per_thread_t::value_type(current_thread_id, 0)).first;
			++it->second;			
		}
	}
	void done(void)
	{
	}
	virtual OutputCallback *replicate(void) const
	{
		return new TickCountCallbackObject(*this);
	}
	virtual void destroy(void)
	{
		delete this;
	}
	TickCountCallbackObject(omd::OT_int64 *shared_tick_counter):shared_tick_counter(shared_tick_counter),ticks_per_thread(NULL),per_thread_counter_mutex(NULL)
	{
	}
	TickCountCallbackObject(omd::OT_int64 *shared_tick_counter, ticks_per_thread_t *ticks_per_thread, omd::OneTickUtil::Mutex *per_thread_counter_mutex):shared_tick_counter(shared_tick_counter),ticks_per_thread(ticks_per_thread),per_thread_counter_mutex(per_thread_counter_mutex)
	{
	}

};

class AvgPriceCallback : public omd::EventProcessor::OutputCallback
{
	int price_field_index;
	omd::OT_int64 num_ticks;
	double sum_of_prices;
	std::string symbol_name;
public:
	void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor)
	{
		int num_fields=tick_descriptor.get_num_of_fields();
		if (num_fields==1)
		{
			this->price_field_index=0;
		}
		else
		{
			for (int i=0;i<num_fields;++i)
			{
				omd::TickField field=tick_descriptor.get_field(i);
				if (strcmp(field.get_name(),"PRICE")==0)
				{
					this->price_field_index=i;
				}
			}

		}
	}
	void process_symbol_name(char const *symbol_name_param)
	{
		this->symbol_name=symbol_name_param;
	}
	void process_event(omd::Tick const &tick,omd::timeval_t const &time)
	{
		double price=tick.get_double(this->price_field_index);
		this->sum_of_prices+=price;
		++this->num_ticks;
	}
	void done(void)
	{
		printf("avg price for symbol=%s is %f num_ticks %d\n",this->symbol_name.c_str(),this->sum_of_prices / this->num_ticks,(int)this->num_ticks);
	}
	virtual OutputCallback *replicate(void) const
	{
		return new AvgPriceCallback(*this);
	}
	virtual void destroy(void)
	{
		delete this;
	}
	AvgPriceCallback(void):price_field_index(0),num_ticks(0),sum_of_prices(0)
	{
	}
};

class CEPRequestPoolCallback : public omd::EventProcessor::OutputCallback
{
	std::string symbol_name;
	omd::OT_int64 num_ticks;
	bool td_processed;
	omd::OneTickUtil::Condition *operation_completion_condition;
	bool *done_in_request_thread_flag;
	int counter_field_index;
	omd::OT_int64 request_thread_id;

	public:
	void process_symbol_name(char const *symbol_name)
	{
		if(strcmp(this->symbol_name.c_str(),symbol_name)!=0)
		{
			std::string msg="CEPRequestPoolCallback is used to process data for a symbol other than the one specified in the constructor.";
			throw std::runtime_error(msg.c_str());
		}
	}
	void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor_param)
	{
		if(td_processed==false)
		{
			td_processed=true;
		}
		int num_fields=tick_descriptor_param.get_num_of_fields();
		for (int i=0;i<num_fields;++i)
		{
			omd::TickField field=tick_descriptor_param.get_field(i);
			if (strcmp(field.get_name(),"COUNTER")==0)
			{
				this->counter_field_index=i;
			}
		}
		if (this->counter_field_index < 0)
		{
			std::string msg="CEPRequestPoolCallback expects input ticks with field COUNTER";
			throw std::runtime_error(msg.c_str());
		}
	}
	void process_event(omd::Tick const &tick,omd::timeval_t const &time)
	{
		++this->num_ticks;
		if (this->num_ticks==1)
		{
			int first_counter_val=tick.get_int(this->counter_field_index);
			if (first_counter_val!=1)
			{
				printf("CEPRequestPoolCallback: first tick is with non-0 counter\n");
			}
		}
		else if (this->num_ticks==3)
		{
			if (this->operation_completion_condition!=NULL)
			{
				printf("CEPRequestPoolCallback: received 3 ticks from %s\n",this->symbol_name.c_str());
				omd::OneTickUtil::MutexLocker locker(this->operation_completion_condition->get_mutex());
				this->operation_completion_condition->signal();
			}
		}
	}
	void done(void)
	{
		if (this->operation_completion_condition!=NULL)
		{
			printf("CEPRequestPoolCallback: done with symbol %s\n",this->symbol_name.c_str());
			if (omd::OneTickUtil::get_current_thread_id()==this->request_thread_id)
			{
				*this->done_in_request_thread_flag=true;
			}
			else
			{
				omd::OneTickUtil::MutexLocker locker(this->operation_completion_condition->get_mutex());
				this->operation_completion_condition->signal();
			}
		}
	}
	void process_error(int error_code,char const *error_msg)
	{
	}

	virtual OutputCallback *replicate(void) const
	{
		return new CEPRequestPoolCallback(this->symbol_name.c_str(),this->request_thread_id,this->operation_completion_condition,this->done_in_request_thread_flag);
	}
	virtual void destroy(void)
	{
		delete this;
	}

	CEPRequestPoolCallback(char const *symbol,omd::OT_int64 request_thread_id,omd::OneTickUtil::Condition *operation_completion_condition,bool *done_in_request_thread_flag):symbol_name(symbol),request_thread_id(request_thread_id),operation_completion_condition(operation_completion_condition),done_in_request_thread_flag(done_in_request_thread_flag),num_ticks(0),td_processed(false),counter_field_index(-1)
	{
	}
	~CEPRequestPoolCallback(void)
	{
	}

};

struct  symbol_handle_holder_t
{
	int symbol_handle;

	symbol_handle_holder_t(int symbol_handle_param):symbol_handle(symbol_handle_param)
	{
	}
	symbol_handle_holder_t():symbol_handle(-1)
	{
	}
};

class NetworkPacketsCallback : public omd::Networking::TcpPacketAnalyzer::Callback, public omd::Networking::UdpPacketAnalyzer::Callback, public omd::Networking::NetworkPacketParser::Callback
{
public:
	typedef std::map < std::string, omd::OT_int32 > per_connection_direction_info_t;
	
private:
	typedef std::map< omd::OT_int32, std::string > per_connection_direction_internal_info_t;

public:
	NetworkPacketsCallback(per_connection_direction_info_t &per_connection_direction_info)
		: per_connection_direction_info_(per_connection_direction_info)
	{}

private:
	// omd::Networking::UdpPacketAnalyzer callbacks
	virtual void process_new_connection(omd::OT_uint32 connection_handle, char const *src_ip_address, omd::OT_uint32 src_port, char const *dest_ip_address, omd::OT_uint32 dest_port)
	{
		add_connection_if_needed(connection_handle, src_ip_address, src_port, dest_ip_address, dest_port);
	}
	virtual void process_payload(omd::OT_uint32 connection_handle, omd::timeval_t const &timestamp, char const *payload, omd::OT_uint32 payload_size)
	{
		++per_connection_direction_info_[per_connection_direction_internal_info_[connection_handle]];
	}

	// omd::Networking::TcpPacketAnalyzer callbacks
	virtual void process_connection_start(omd::OT_uint32 connection_handle, char const *src_ip_address, omd::OT_uint32 src_port, char const *dest_ip_address, omd::OT_uint32 dest_port)
	{
		add_connection_if_needed(connection_handle, src_ip_address, src_port, dest_ip_address, dest_port);
	}
	virtual void process_bytes(omd::OT_uint32 connection_handle, omd::timeval_t const &timestamp, char const *bytes, omd::OT_uint32 num_bytes)
	{
		++per_connection_direction_info_[per_connection_direction_internal_info_[connection_handle]];
	}
	virtual void process_error(omd::OT_uint32 connection_handle, omd::Networking::TcpPacketAnalyzer::error_code_t error_code, char const *error_msg)
	{
		throw std::runtime_error((std::string("Error while processing tcp connections") + error_msg).c_str());
	}
	virtual void process_connection_end(omd::OT_uint32 connection_handle)
	{
	}

	// omd::Networking::NetworkPacketParser::Callback callbacks
	virtual void process_ipv4_header(const omd::Networking::ipv4_header_t &header)
	{
		ipv4_header_ = header;
	}
	virtual void process_udp_header(const omd::Networking::udp_header_t &header)
	{
		udp_header_ = header;
	}
	virtual void process_payload(char const *payload, omd::OT_uint32 payload_size)
	{
		char connection_id[512];
		char src_address[128];
		char dest_address[128];

		omd::Networking::get_human_readable_ipv4_address(ipv4_header_.source_ip_address, src_address);
		omd::Networking::get_human_readable_ipv4_address(ipv4_header_.destination_ip_address, dest_address);
		sprintf(connection_id, "%s-%u-%s-%u", src_address, udp_header_.source_port, dest_address, udp_header_.destination_port);

		++per_connection_direction_info_[connection_id];
	}


	static std::string get_src_dst_info(char const  *src_ip_address, omd::OT_uint32 src_port, char const *dest_ip_address, omd::OT_uint32 dest_port)
	{
		char connection_id[512];
		char src_address[128];
		char dest_address[128];

		sprintf(src_address, "%s-%u", src_ip_address, src_port);
		sprintf(dest_address, "%s-%u", dest_ip_address, dest_port);
		sprintf(connection_id, "%s-%s", src_address, dest_address);

		return connection_id;
	}
	void add_connection_if_needed(omd::OT_uint32 connection_handle, char const  * src_ip_address, omd::OT_uint32 src_port, char const *dest_ip_address, omd::OT_uint32 dest_port)
	{
		const std::string connection_id = get_src_dst_info(src_ip_address, src_port, dest_ip_address, dest_port);
		per_connection_direction_internal_info_[connection_handle] = connection_id;
	}

private:
	per_connection_direction_info_t &per_connection_direction_info_;
	per_connection_direction_internal_info_t per_connection_direction_internal_info_;

	// for parser base
	omd::Networking::ipv4_header_t ipv4_header_;
	omd::Networking::udp_header_t udp_header_;
};

void extract_symbols_names_from_file(char const *filename,std::list<std::string> *symbol_names)
{
	FILE *file=fopen(filename,"r");
	if (file==NULL)
	{
		std::string msg=std::string("Can not open symbol file ")+filename;
		throw std::runtime_error(msg.c_str());
	}

	const static int max_line_length=2056;
	char buffer[max_line_length];
	while(fgets(buffer,max_line_length,file)!=NULL)
	{
		buffer[max_line_length-1]=0;
		if (buffer[0]=='#')
		{
			continue;
		}
		if (buffer[0]==0)
		{
			continue;
		}
		char *tmp_buffer=buffer;
		int symbol_name_length=0;

		//remove new line
		for (;*tmp_buffer!=0 ;++tmp_buffer,++symbol_name_length)
		{
			if (*tmp_buffer=='\n' || *tmp_buffer=='\r')
			{
				*tmp_buffer=0;
			}
		}
		symbol_names->push_back(buffer);
	}	
}

int main (int argc, char const * const *argv)
{
	try
	{
		parse_options(argc,argv);
		char const *config_file_name=global_config_file_name.c_str();
		if (config_file_name[0]==0)
		{
			config_file_name=NULL;
		}
		char const *context_name=global_context_name.c_str();
		if (context_name[0]==0)
		{
			context_name="DEFAULT";
		}
		main_func(global_date, global_configured_time_ranges_test_flag, global_corp_actions_q_interface_test_flag, global_describe_otq_test_flag, global_save_and_load_otq_test_flag, global_save_and_load_chain_query_test_flag, global_save_and_load_sql_query_test_flag, global_graph_test_flag, global_use_server_monitor_flag, global_multistage_query_flag, global_create_multistage_query_otq_flag, global_show_fields_of_last_raw_tick_test_flag, global_collector_with_ticks_as_structures_test_flag, global_logging_test_flag, global_sql_query_test_flag, global_tick_collection_test_flag, global_time_expression_test_flag, global_time_formatting_test_flag, global_time_parsing_test_flag, global_serialize_tick_test_flag, global_ot_expression_test_flag, global_dynamic_config_test_flag, global_show_config_test_flag, global_request_pool_test_flag, global_query_with_cursor_test_flag, global_nested_otq_ep_test_flag, global_special_query_properties_test_flag, global_otq_as_ep_test_flag, global_named_queue_test_flag, global_remote_named_queue_test_flag, global_per_tick_script_query_test_flag, global_chain_to_graph_conversion_flag, global_query_level_callback_test_flag, global_config_section_load_test_flag, global_synchronous_cancellation_test_flag, global_user_provided_resource_limits_test_flag, global_query_auto_termination_test_flag, global_cep_request_pool_test_flag, global_load_context_test_flag, global_load_main_config_test_flag, global_encrypted_otq_test_flag, global_network_packet_analyzer_api_test_flag, global_yyyymmddhhmmss_to_timeval_test_flag, global_request_group_save_to_memory_test_flag, global_otq_query_ep_with_save_to_memory_test_flag, global_code_ep_via_api_test_flag, global_otq_query_time_expressions_test_flag, global_in_memory_py_files_test_flag, global_db_index_info_test_flag, global_show_db_tick_types_test_flag, global_corp_actions_q_interface_test_params, global_describe_otq_test_params, global_save_and_load_otq_test_params, global_save_and_load_chain_query_test_params, global_save_and_load_sql_query_test_params, global_graph_test_params, global_server_monitor_test_params, global_multistage_query_test_params, global_create_multistage_query_otq_test_params, global_show_fields_of_last_raw_tick_test_params, global_collector_with_ticks_as_structures_test_params, global_logging_test_params, global_sql_query_test_params, global_tick_collection_test_params, global_time_expression_test_params, global_time_formatting_test_params, global_time_parsing_test_params, global_serialize_tick_test_params, global_ot_expression_test_params, global_dynamic_config_test_params, global_pool_test_params, global_query_with_cursor_test_params, global_query_level_callback_test_params, global_config_section_load_test_params, global_user_provided_resource_limits_test_params, global_query_auto_termination_test_params, global_cep_request_pool_test_params, global_network_packet_analyzer_api_test_params, global_code_ep_via_api_test_params, global_otq_query_time_expressions_test_params, global_in_memory_py_files_test_params, global_database_name.c_str(), config_file_name, context_name);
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

void main_func(int date, bool configured_time_ranges_test_flag, bool corp_actions_q_interface_test_flag, bool describe_otq_test_flag, bool save_and_load_otq_test_flag, bool save_and_load_chain_query_test_flag, bool save_and_load_sql_query_test_flag, bool graph_test_flag, bool use_server_monitor_flag, bool multistage_query_test_flag, bool create_multistage_query_otq_test_flag, bool show_fields_of_last_raw_tick_test_flag, bool collector_with_ticks_as_structures_test_flag, bool logging_test_flag, bool sql_query_test_flag, bool tick_collection_test_flag, bool time_expression_test_flag, bool time_formatting_test_flag, bool time_parsing_test_flag, bool serialize_tick_test_flag, bool ot_expression_test_flag, bool dynamic_config_test_flag, bool show_config_test_flag, bool request_pool_test_flag, bool query_with_cursor_test_flag, bool nested_otq_ep_test_flag, bool special_query_properties_test_flag, bool otq_as_ep_test_flag, bool named_queue_test_flag, bool remote_named_queue_test_flag, bool per_tick_script_query_test_flag, bool chain_to_graph_conversion_test_flag, bool query_level_callback_test_flag, bool config_section_load_test_flag, bool synchronous_cancellation, bool user_provided_resource_limits_test_flag, bool query_auto_termination_test_flag, bool cep_request_pool_test_flag, bool load_context_test_flag, bool load_main_config_test_flag, bool encrypted_otq_test_flag, bool network_packet_analyzer_api_test_flag, bool yyyymmddhhmmss_to_timeval_test_flag, bool request_group_save_to_memory_test_flag, bool otq_query_ep_with_save_to_memory_test_flag, bool code_ep_via_api_test_flag, bool otq_query_time_expressions_test_flag, bool in_memory_py_files_test_flag, bool db_index_info_test_flag, bool show_db_tick_types_test_flag, corp_actions_q_interface_test_params_t const& corp_actions_q_interface_test_params, describe_otq_test_params_t const &describe_otq_test_params, save_and_load_otq_test_params_t const &save_and_load_otq_test_params, save_and_load_chain_query_test_params_t const &save_and_load_chain_query_test_params, save_and_load_sql_query_test_params_t const &save_and_load_sql_query_test_params, graph_test_params_t const &graph_test_params, server_monitor_test_params_t const &server_monitor_test_params, multistage_query_test_params_t const &multistage_query_test_params, create_multistage_query_otq_test_params_t const &create_multistage_query_otq_test_params, show_fields_of_last_raw_tick_test_params_t const &show_fields_of_last_raw_tick_test_params, collector_with_ticks_as_structures_test_params_t const &collector_with_ticks_as_structures_test_params, logging_test_params_t const &logging_test_params, sql_query_test_params_t const &sql_query_test_params, tick_collection_test_params_t const &tick_collection_test_params, time_expression_test_params_t const &time_expression_test_params, time_formatting_test_params_t const &time_formatting_test_params, time_parsing_test_params_t const &time_parsing_test_params, serialize_tick_test_params_t const &serialize_tick_test_params, ot_expression_test_params_t const &ot_expression_test_params, dynamic_config_test_params_t const &dynamic_config_test_params, pool_test_params_t const &pool_test_params, query_with_cursor_test_params_t const &query_with_cursor_test_params, query_level_callback_test_params_t const &query_level_callback_test_params, config_section_load_test_params_t const &config_section_load_test_params, user_provided_resource_limits_test_params_t const &user_provided_resource_limits_test_params, query_auto_termination_test_params_t const &query_auto_termination_test_params, cep_request_pool_test_params_t const &cep_request_pool_test_params, network_packet_analyzer_api_test_params_t const &network_packet_analyzer_api_test_params, code_ep_via_api_test_params_t const &code_ep_via_api_test_params, otq_query_time_expressions_test_params_t const &otq_query_time_expressions_test_params, in_memory_py_files_test_params_t const &in_memory_py_files_test_params, char const *database_name, char const *config_file_name, char const *context_name)
{
	if(config_section_load_test_flag==true)
	{
		run_config_section_load_test(config_section_load_test_params);
		return;
	}
	if (dynamic_config_test_flag==true)
	{
		run_dynamic_config_test(dynamic_config_test_params,context_name);
		return;	
	}
	if (logging_test_flag==true)
	{
		run_logging_test(logging_test_params,context_name,config_file_name);
		return;
	}
	if (load_main_config_test_flag==true)
	{
		omd::OneTickLib::override_config_value("HIDDEN.PRELOADED_CONFIG_VALUE_VAL1","val1");
	}
//initialize One Tick client library
	omd::OneTickLib one_tick_app(config_file_name);
	ONE_TICK_LIB_VERSION_CHECK

	omd::Connection connection;
	connection.connect(context_name); 
	connection.use_connection_pool();

	omd::DbInfo db_info(context_name,database_name);

	if (show_config_test_flag==true)
	{
		omd::TickServer::ConfiguredTickServers configured_tick_servers;
		omd::TickServer::get_configured_tick_servers(context_name,&configured_tick_servers);
		int num_configured_tick_servers=configured_tick_servers.get_num_configured_tick_servers();
		printf("configured tick servers:\n");
		for (int i=0;i<num_configured_tick_servers;++i)
		{
			printf("%s\n",configured_tick_servers.get_tick_server_host_and_port(i));
		}
	}
	if (configured_time_ranges_test_flag==true)
	{
		omd::DbInfo::configured_time_ranges_t configured_time_ranges;
		omd_DbInfo_get_configured_time_ranges(db_info,connection,&configured_time_ranges);
		omd::DbInfo::configured_time_ranges_t::const_iterator configured_time_range_it=configured_time_ranges.begin();
		omd::DbInfo::configured_time_ranges_t::const_iterator configured_time_range_end_it=configured_time_ranges.end();
		for (;configured_time_range_it!=configured_time_range_end_it;++configured_time_range_it)
		{
			printf("Locations for database %s were configured between %d and %d\n",database_name,(int)(configured_time_range_it->start_time_msec/1000),(int)(configured_time_range_it->end_time_msec/1000));
		}
	}
	if (describe_otq_test_flag==true)
	{
		run_describe_otq_test(describe_otq_test_params,connection);
	}
	if (save_and_load_otq_test_flag==true)
	{
		run_save_and_load_otq_test(save_and_load_otq_test_params,connection);
	}
	if (save_and_load_chain_query_test_flag==true)
	{
		run_save_and_load_chain_query_test(save_and_load_chain_query_test_params,connection);
	}
	if (save_and_load_sql_query_test_flag==true)
	{
		run_save_and_load_sql_query_test(save_and_load_sql_query_test_params,connection);
	}
	if (graph_test_flag==true)
	{
		run_graph_test(graph_test_params,connection);
	}
	if (global_block_processing_test_flag == true)
	{
		run_block_processing_test(connection);
	}
	if (use_server_monitor_flag==true)
	{
		run_server_monitor_test(server_monitor_test_params, context_name);
	}
	if(query_level_callback_test_flag==true)
	{
		run_query_level_callback_test(query_level_callback_test_params, context_name);
	}
	if (synchronous_cancellation==true)
	{
		run_synchronous_kill_test(query_level_callback_test_params, context_name);
	}
	if (create_multistage_query_otq_test_flag==true)
	{
		run_create_multistage_query_otq_test(create_multistage_query_otq_test_params, context_name, connection);
	}
	if (multistage_query_test_flag==true)
	{
		run_multistage_query_test(multistage_query_test_params, context_name, connection);
	}
	if (show_fields_of_last_raw_tick_test_flag==true)
	{
		run_show_fields_of_last_raw_tick_test(show_fields_of_last_raw_tick_test_params,context_name,database_name);
	}
	if (collector_with_ticks_as_structures_test_flag==true)
	{
		run_collector_with_ticks_as_structures_test(collector_with_ticks_as_structures_test_params,context_name,database_name);
	}
	if (request_pool_test_flag==true)
	{
		int num_worker_threads=pool_test_params.num_worker_threads;
		typedef std::vector<std::string> otq_query_names_t;
		otq_query_names_t otq_query_names;
		if (pool_test_params.otq_query_names.size() > 0)
		{
			char const *otq_query_names_str=pool_test_params.otq_query_names.c_str();	
			int start_index=0;
			char const *tmp_str;
			while ( (tmp_str=strchr(otq_query_names_str,','))!=NULL)
			{
				otq_query_names.push_back(std::string(otq_query_names_str,tmp_str-otq_query_names_str));
				otq_query_names_str=tmp_str+1;
			}
			otq_query_names.push_back(std::string(otq_query_names_str));

			omd::RequestGroup::TimeIntervalProperties time_interval_properties;
			if (pool_test_params.apply_times_daily_flag==true)
			{
				time_interval_properties.apply_times_daily();
			}
			bool query_latest_time_range_flag=pool_test_params.query_latest_time_range_flag;
			bool bypass_pool_flag=pool_test_params.bypass_pool_flag;
			std::unique_ptr<omd::RequestPoolProcessor> request_pool_processor;
			if (bypass_pool_flag==false)
			{
				request_pool_processor=std::unique_ptr<omd::RequestPoolProcessor>(new omd::RequestPoolProcessor(num_worker_threads,query_latest_time_range_flag,time_interval_properties,connection));
			}

			typedef std::vector<int> query_handles_t;
			query_handles_t query_handles;
			query_handles.resize(otq_query_names.size());
			otq_query_names_t::const_iterator otq_filename_it=otq_query_names.begin();
			otq_query_names_t::const_iterator otq_filename_end_it=otq_query_names.end();
			for (int i=0;otq_filename_it!=otq_filename_end_it;++otq_filename_it,++i)
			{
				std::string const &otq_filename=*otq_filename_it;
				omd::OtqQuery otq_query(otq_filename.c_str());
				if (bypass_pool_flag==false)
				{
					query_handles[i]=request_pool_processor->register_otq_query(otq_query);
				}
			}
		
			if (bypass_pool_flag==false)
			{
				request_pool_processor->run();
			}

			const static int max_line_length=2056;
			char buffer[max_line_length];

			std::string const &request_file_name=pool_test_params.file_with_requests;
			FILE *request_file=fopen(request_file_name.c_str(),"r");
			if (request_file==NULL)
			{
				std::string msg=std::string("Can not open request file ")+request_file_name;
				throw std::runtime_error(msg.c_str());
			}
			int line_num=0;
			int sent_requests=0;

			omd::timeval_t first_request_time;
			get_current_time(&first_request_time);

			omd::timeval_t cur_time;

			while(fgets(buffer,max_line_length,request_file)!=NULL)
			{
				++line_num;
				buffer[max_line_length-1]=0;
				if (buffer[0]=='#')
				{
					continue;
				}
				if (buffer[0]==0)
				{
					continue;
				}
				omd::RequestPoolProcessor::RequestParameters request_parameters;
				char *tmp_buffer=buffer;
				//remove new line, so that label and tick are printed on a single line
				for (;*tmp_buffer!=0 ;++tmp_buffer)
				{
					if (*tmp_buffer=='\n' || *tmp_buffer=='\r')
					{
						*tmp_buffer=0;
					}
				}
				MyCallbackObject my_callback_object(buffer,pool_test_params.show_request_summary_only_flag);
				tmp_buffer=buffer;
				char const *tmp_buffer_start=buffer;
				int num_commas=0;
				bool inside_quotes_flag=false;
				for (;*tmp_buffer!=0 ;++tmp_buffer)
				{
					if (*tmp_buffer=='\"')
					{
						if (inside_quotes_flag==false)
						{
							inside_quotes_flag=true;
						}
						else
						{
							inside_quotes_flag=false;
						}
					}
					if (*tmp_buffer==',' && inside_quotes_flag==false)
					{
						++num_commas;
						*tmp_buffer=0;
						switch (num_commas)
						{
							case 1:
							{
								request_parameters.set_symbol_spec(omd::SymbolSpec(tmp_buffer_start));
								break;
							}
							case 2:
							{
								omd::OT_int64 start_sec=omd::YYYYMMDDhhmmss_to_gmt_seconds(atoll(tmp_buffer_start),pool_test_params.request_timezone.c_str());
								request_parameters.set_start_time(omd::timeval_t(start_sec,0));
								break;
							}
							case 3:
							{
								omd::OT_int64 end_sec=omd::YYYYMMDDhhmmss_to_gmt_seconds(atoll(tmp_buffer_start),pool_test_params.request_timezone.c_str());
								request_parameters.set_end_time(omd::timeval_t(end_sec,0));
								break;
							}
							case 4:
							{
								omd::RequestGroup::otq_parameters_t otq_parameters;
								if (tmp_buffer_start[0]!='\"')
								{
									char line_str[25];
									sprintf(line_str,"%d",line_num);
									std::string msg=std::string("Unexpected format of the request in file ") +request_file_name+" line "+line_str+": requests are expected to consist of 5 comma-separated fields with no extra space: symbol_name, start_time_YYYYMMDDhhmmss,end_time_YYYYMMDDhhmmss,otq_query_parameters(in format \"name=value,name2=value2,..\"), otq_query_index(starting from 1)";
									throw std::runtime_error(msg.c_str());
								}
								char const* otq_params_end=strchr(tmp_buffer_start+1,'\"');
								if (otq_params_end==NULL)
								{
									char line_str[25];
									sprintf(line_str,"%d",line_num);
									std::string msg=std::string("Unexpected format of the request in file ") +request_file_name+" line "+line_str+": requests are expected to consist of 5 comma-separated fields with no extra space: symbol_name, start_time_YYYYMMDDhhmmss,end_time_YYYYMMDDhhmmss,otq_query_parameters(in format \"name=value,name2=value2,..\"), otq_query_index(starting from 1)";
									throw std::runtime_error(msg.c_str());
								}
								extract_otq_query_parameters_from_string(tmp_buffer_start+1,otq_params_end-1,&otq_parameters);
								omd_RequestPoolProcessor_RequestParameters_set_otq_parameters(request_parameters,otq_parameters);
								tmp_buffer_start=otq_params_end;
								break;
							}
							default:
							{
								char line_str[25];
								sprintf(line_str,"%d",line_num);
								std::string msg=std::string("Unexpected format of the request in file ") +request_file_name+" line "+line_str+": requests are expected to consist of 5 comma-separated fields with no extra space: symbol_name, start_time_YYYYMMDDhhmmss,end_time_YYYYMMDDhhmmss,otq_query_parameters(in format \"name=value,name2=value2,..\"), otq_query_index(starting from 1)";
								throw std::runtime_error(msg.c_str());
							}
						}
						tmp_buffer_start=tmp_buffer+1;
					}
				}
				if (num_commas!=4)
				{
					char line_str[25];
					sprintf(line_str,"%d",line_num);
					std::string msg=std::string("Unexpected format of the request in file ") +request_file_name+" line "+line_str+": requests are expected to consist of 5 comma-separated fields with no extra space: symbol_name, start_time_YYYYMMDDhhmmss,end_time_YYYYMMDDhhmmss,otq_query_parameters(in format \"name=value,name2=value2,..\"),otq_query_index(starting from 1)";
					throw std::runtime_error(msg.c_str());
				}
				int request_index=atoi(tmp_buffer_start);
				if (request_index > query_handles.size() || request_index <= 0)
				{
					char line_str[25];
					sprintf(line_str,"%d",line_num);
					std::string msg=std::string("Unexpected value of request index:")+tmp_buffer_start+" in file " +request_file_name+" line "+line_str;
					throw std::runtime_error(msg.c_str());
				}
				int query_handle=query_handles[request_index-1];
				my_callback_object.set_query_name(otq_query_names[request_index-1].c_str());
				if (bypass_pool_flag==true)
				{
					process_request_directly(connection,otq_query_names[request_index-1].c_str(),time_interval_properties,request_parameters,my_callback_object);
				}
				else
				{
					request_pool_processor->add_request(query_handle,request_parameters,my_callback_object);
				}
				++sent_requests;
				if (pool_test_params.requests_per_sec > 0)
				{
					get_current_time(&cur_time);
					omd::OT_int64 expected_expired_time_msec=sent_requests*1000/(double)pool_test_params.requests_per_sec;
					omd::OT_int64 real_expired_msec=(cur_time.tv_sec - first_request_time.tv_sec)*1000+(cur_time.tv_usec-first_request_time.tv_usec)/1000;
					if (expected_expired_time_msec > real_expired_msec)
					{
						sleep_milli(expected_expired_time_msec-real_expired_msec);
					}
				}
			}
			if (feof(request_file)==0)
			{
				std::string msg=std::string("Error reading request file ")+request_file_name;
				throw std::runtime_error(msg.c_str());
			}
			fclose(request_file);


			get_current_time(&cur_time);
			if (pool_test_params.show_execution_time_flag==true)
			{
				printf ("start %d.%06d\n",(int)cur_time.tv_sec,cur_time.tv_usec);
			}

			bool process_outstanding_requests_flag=true;
			if (bypass_pool_flag==false)
			{
				request_pool_processor->stop(process_outstanding_requests_flag);
			}
			get_current_time(&cur_time);
			if (pool_test_params.show_execution_time_flag==true)
			{
				printf ("end %d.%06d\n",(int)cur_time.tv_sec,cur_time.tv_usec);
			}
		}

		else
		{
			omd::OT_int64 day_start_sec=omd::YYYYMMDDhhmmss_to_gmt_seconds((omd::OT_int64)20031201*1000000+93000,"EST5EDT");
			omd::OT_int64 day_end_sec=day_start_sec+1;
			omd::RequestGroup::TimeIntervalProperties time_interval_properties;
			if (pool_test_params.apply_times_daily_flag==true)
			{
				time_interval_properties.apply_times_daily();
			}
			bool query_latest_time_range_flag=pool_test_params.query_latest_time_range_flag;
			bool bypass_pool_flag=pool_test_params.bypass_pool_flag;
			std::unique_ptr<omd::RequestPoolProcessor> request_pool_processor;
			if (bypass_pool_flag==false)
			{
				request_pool_processor=std::unique_ptr<omd::RequestPoolProcessor>(new omd::RequestPoolProcessor(num_worker_threads,query_latest_time_range_flag,time_interval_properties,connection));
			}

			MyCallbackObject my_callback_object("num_ticks",pool_test_params.show_request_summary_only_flag);
			omd::Graph num_tick_graph;
			omd::EventProcessor &num_ticks_ep=num_tick_graph.add_root("NUM_TICKS",my_callback_object);
			num_ticks_ep.bind_tick_type("TRD");
			omd::RequestGroup num_ticks_request_group;
			omd::Request const &num_ticks_request=num_ticks_request_group.add_request("IBM",num_tick_graph,omd::timeval_t(day_start_sec,0),omd::timeval_t(day_end_sec,0));

			int num_ticks_request_query_handle=-1;
			if (bypass_pool_flag==false)
			{
				num_ticks_request_query_handle=request_pool_processor->register_query(num_ticks_request);
			}

			if (bypass_pool_flag==false)
			{
				request_pool_processor->run();
			}

			omd::RequestPoolProcessor::RequestParameters request_parameters;
			int offset_sec=0;
			omd::timeval_t cur_time;
			get_current_time(&cur_time);
			if (pool_test_params.show_execution_time_flag==true)
			{
				printf ("start %d.%06d\n",(int)cur_time.tv_sec,cur_time.tv_usec);
			}
			for (int i=0;i < 10000;++i)
			{
				if (i%100==0)
				{
//					sleep_milli(1);
				}
//				offset_sec=i*60 % 18000;
				if (i%4==0)
				{
					request_parameters.set_symbol_spec(omd::SymbolSpec("DEMO_L1::A"));
				}
				else if (i%4==1)
				{
					request_parameters.set_symbol_spec(omd::SymbolSpec("DEMO_L1::AA"));
				}
				else if (i%4==2)
				{
					request_parameters.set_symbol_spec(omd::SymbolSpec("DEMO_L1::AAA"));
				}
				else if (i%4==3)
				{
					request_parameters.set_symbol_spec(omd::SymbolSpec("DEMO_L1::AAPL"));
				}
				request_parameters.set_start_time(omd::timeval_t(day_start_sec+offset_sec,0));
//				request_parameters.set_end_time(omd::timeval_t(day_start_sec+offset_sec+60,0));
				request_parameters.set_end_time(omd::timeval_t(day_start_sec+offset_sec+3600,0));
				if (bypass_pool_flag==true)
				{
//					process_request_directly(connection,otq_query_names[request_index-1].c_str(),time_interval_properties,request_parameters,my_callback_object);
				}
				else
				{
					request_pool_processor->add_request(num_ticks_request_query_handle,request_parameters,my_callback_object);
				}
			}
			bool process_outstanding_requests_flag=true;
			if (bypass_pool_flag==false)
			{
				request_pool_processor->stop(process_outstanding_requests_flag);
			}
			get_current_time(&cur_time);
			if (pool_test_params.show_execution_time_flag==true)
			{
				printf ("end %d.%06d\n",(int)cur_time.tv_sec,cur_time.tv_usec);
			}
		}
	}
	if (query_with_cursor_test_flag==true)
	{
		omd::timeval_t cur_time;
		if (query_with_cursor_test_params.show_execution_time_flag==true)
		{
			get_current_time(&cur_time);
			printf ("start %d.%06d\n",(int)cur_time.tv_sec,cur_time.tv_usec);
		}
		omd::OT_int64 tick_counter=0;	
		AvgPriceCallback callback_object;

		if (query_with_cursor_test_params.otq_query_name.empty() == false)
		{
			process_query_with_cursor(connection, query_with_cursor_test_params, callback_object, &tick_counter);
		}
		else
		{
			process_sql_query_with_cursor(connection, query_with_cursor_test_params, callback_object, &tick_counter);
		}
		if (query_with_cursor_test_params.show_execution_time_flag == true)
		{
			get_current_time(&cur_time);
			printf("end %d.%06d\n", (int)cur_time.tv_sec, cur_time.tv_usec);
		}
	}

	if (nested_otq_ep_test_flag==true)
	{
		test_nested_otq_ep(connection);
	}
	if (special_query_properties_test_flag==true)
	{
		test_special_query_properties(connection);
	}

	if(otq_as_ep_test_flag == true)
	{
		test_otq_as_ep(context_name);
	}
	if (named_queue_test_flag==true)
	{
		test_named_queues(connection);
	}
	if (remote_named_queue_test_flag==true)
	{
		test_symbol_tick_collections_for_remote_named_queues_1(connection);
		test_symbol_tick_collections_for_remote_named_queues_2(connection);
		test_symbol_tick_collections_for_remote_named_queues_3(connection);
	}
	if (per_tick_script_query_test_flag==true)
	{
#ifndef _UNIX_FLAVOR_SunOS
		test_per_tick_script_query(connection);
#endif
	}
	if (sql_query_test_flag==true)
	{
		run_sql_query_test(sql_query_test_params,context_name);
	}
	if (corp_actions_q_interface_test_flag == true)
	{
		run_corp_actions_q_interface_test(corp_actions_q_interface_test_params, context_name);
	}
	if (tick_collection_test_flag==true)
	{
		run_tick_collection_test(tick_collection_test_params,context_name);
	}
	if (time_expression_test_flag==true)
	{
		run_time_expression_test(time_expression_test_params);
	}
	if (time_formatting_test_flag==true)
	{
		run_time_formatting_test(time_formatting_test_params);
	}
	if (time_parsing_test_flag==true)
	{
		run_time_parsing_test(time_parsing_test_params);
	}
	if (serialize_tick_test_flag==true)
	{
		run_serialize_tick_test(serialize_tick_test_params,context_name);
	}
	if (ot_expression_test_flag==true)
	{
		run_ot_expression_test(ot_expression_test_params);
	}
	if (chain_to_graph_conversion_test_flag==true)
	{
		test_chain_to_graph_conversion(connection);
	}
	if(user_provided_resource_limits_test_flag)
	{
		run_user_provided_resource_limits_test(user_provided_resource_limits_test_params,context_name);
	}
	if(query_auto_termination_test_flag==true)
	{
		run_query_auto_termination_test(query_auto_termination_test_params,context_name);
	}
	if(cep_request_pool_test_flag==true)
	{
		run_cep_request_pool_test(cep_request_pool_test_params,context_name);
	}
	if(load_context_test_flag==true)
	{
		run_load_context_test(context_name);
	}
	if(load_main_config_test_flag==true)
	{
		run_load_main_config_test();
	}
	if(encrypted_otq_test_flag)
	{
		run_encrypted_otq_test(connection);
	}
	if(network_packet_analyzer_api_test_flag)
	{
		run_network_packet_analyzer_api_test(network_packet_analyzer_api_test_params);
	}
	if (yyyymmddhhmmss_to_timeval_test_flag == true)
	{
		run_yyyymmddhhmmss_to_timeval_test();
	}
	if (request_group_save_to_memory_test_flag == true)
	{
		run_request_group_save_to_memory_test();
	}
	if (otq_query_ep_with_save_to_memory_test_flag == true)
	{
		run_otq_query_ep_with_save_to_memory_test();
	}
	if (code_ep_via_api_test_flag == true)
	{
		run_code_ep_via_api_test(code_ep_via_api_test_params, context_name);
	}
	if (otq_query_time_expressions_test_flag = true)
	{
		run_otq_query_time_expressions_test(otq_query_time_expressions_test_params, context_name);
	}
	if (in_memory_py_files_test_flag == true)
	{
		run_in_memory_py_files_test(in_memory_py_files_test_params, context_name);
	}
	if (db_index_info_test_flag == true)
	{
		run_db_index_info_test(context_name, database_name);
	}
	if (show_db_tick_types_test_flag == true)
	{
		chack_access_show_db_tick_types_test(context_name, database_name);
	}
}

void run_block_processing_test(omd::Connection &connection)
{
	printf("block_processing_test: 10-minute window, TICK_GENERATOR (BUCKET_INTERVAL=1, int IVAL) as source "
		"into CREATE_TICK_BLOCKS; custom callback on CREATE_TICK_BLOCKS sums IVAL in each tick block.\n");

	omd::Graph graph;
	BlockSumTickBlockOutputCallback block_sum_callback;
	omd::EventProcessor &create_tick_blocks = graph.add_root("CREATE_TICK_BLOCKS", block_sum_callback);

	omd::EventProcessor &tick_gen = create_tick_blocks.add_source("TICK_GENERATOR");
	tick_gen.set_parameter("BUCKET_INTERVAL", "1");
	tick_gen.set_parameter("FIELDS", "int IVAL=1");
	tick_gen.bind_tick_type("TRD");

	omd::timeval_t start_time;
	start_time.tv_sec = omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20230101090000LL), "GMT");
	start_time.tv_usec = 0;
	omd::timeval_t end_time;
	end_time.tv_sec = start_time.tv_sec + 600;
	end_time.tv_usec = 0;

	std::vector<std::string> symbols;
	symbols.push_back("LOCAL::");

	omd::RequestGroup request_group;
	omd::RequestGroup::TimeIntervalProperties tip;
	tip.set_timezone("GMT");
	int const symbol_date = 0;
	omd_RequestGroup_add_requests(request_group, symbols, graph, start_time, end_time, symbol_date);

	omd::RequestGroup::QueryProperties query_properties;
	query_properties.set_property_value(omd::RequestGroup::QueryProperties::QUERY_PROPERTY_ENABLE_TICK_BLOCK_SUPPORT, "true");
	request_group.process_requests(connection, tip, query_properties);
}

void run_logging_test(logging_test_params_t const &logging_test_params,char const *context_name,char const *config_file_name)
{
	omd::OneTickLib::set_rolling_log_filename_base(logging_test_params.rolling_log_filename_base.c_str());
	omd::OneTickLib one_tick_app(config_file_name);
	for (int i=0;i<10;++i)
	{
		omd::Logger::logf(omd::Logger::INFO_MSG,"test message %d",i);
	}
}
void run_sql_query_test(sql_query_test_params_t const &sql_query_test_params,char const *context_name)
{
	omd::SqlQuery sql_query;
	sql_query.set_sql_statement(sql_query_test_params.sql.c_str());

	bool show_request_summary_only_flag=false;
	MyCallbackObject my_callback_object("sql_query",show_request_summary_only_flag);
	omd::Connection connection;
	connection.connect(context_name); 
	omd::QueryCancellationHandle *cancellation_handle=NULL;
	omd::RequestGroup::process_sql_query(sql_query,my_callback_object,connection,cancellation_handle);
}
void run_tick_collection_test(tick_collection_test_params_t const &tick_collection_test_params,char const *context_name)
{
	omd::Connection connection;
	connection.connect(context_name);
	omd::OtqQuery otq_query(tick_collection_test_params.otq_query_name.c_str());
	TickCollectionCallbackObject tick_collection_callback;
	omd::RequestGroup::process_otq_file(otq_query,tick_collection_callback,connection);
}
void run_time_expression_test(time_expression_test_params_t const &time_expression_test_params)
{
	omd::timeval_t timestamp;
	omd::compute_time_expression(time_expression_test_params.time_expression.c_str(),&timestamp);
	printf("timestamp=%" LL_FORMAT_STRING "d.%06d\n",timestamp.tv_sec,timestamp.tv_usec);
}
void run_time_formatting_test(time_formatting_test_params_t const &time_formatting_test_params)
{
	omd::TimeFormatter time_formatter(time_formatting_test_params.time_format.c_str(),time_formatting_test_params.timezone.c_str());
	omd::timeval_t time;
	time.tv_sec=time_formatting_test_params.seconds;
	time.tv_usec=time_formatting_test_params.nanos/1000;
	time.tv_psec=time_formatting_test_params.nanos%1000*1000;
	printf("%s\n",time_formatter.format_time(time).c_str());
}
void run_time_parsing_test(time_parsing_test_params_t const &time_parsing_test_params)
{
	omd::TimeParser time_parser(time_parsing_test_params.time_format.c_str(),time_parsing_test_params.timezone.c_str());
	omd::timeval_t time=time_parser.parse_time(time_parsing_test_params.formatted_time.c_str());	
	printf("result=%" LL_FORMAT_STRING "d.%06d\n",time.tv_sec,time.tv_usec);
}
void run_serialize_tick_test(serialize_tick_test_params_t const &serialize_tick_test_params,char const *context_name)
{
	omd::Connection connection;
	connection.connect(context_name);
	omd::OtqQuery otq_query(serialize_tick_test_params.otq_query_name.c_str());
	SerializeTickCallbackObject serialize_tick_collection_callback;
	omd::RequestGroup::process_otq_file(otq_query,serialize_tick_collection_callback,connection);
}
void run_ot_expression_test(ot_expression_test_params_t const &ot_expression_test_params)
{
	omd::timeval_t timestamp;
	omd::variant_variable_t result=omd::compute_ot_expression(ot_expression_test_params.ot_expression.c_str());
	omd::DataType::data_type_t res_type = result.get_value_type();
	switch (res_type)
	{
	case omd::DataType::TYPE_TIME_NSEC64:
		{
			omd::timeval_t timestamp=result.get_time_value();
			printf("result is datetime, result=%" LL_FORMAT_STRING "d.%06d\n",timestamp.tv_sec,timestamp.tv_usec);
			break;
		}
	case omd::DataType::TYPE_DOUBLE:
		printf("result is double, result=%20.10f\n",result.get_double_value());
		break;
	case omd::DataType::TYPE_STRING:
		printf("result is string, result=%s\n",result.get_string_value().c_str());
		break;
	case omd::DataType::TYPE_INT64:
		printf("result is long, result=%" LL_FORMAT_STRING "d\n",result.get_long_value());
		break;
	default:
		throw omd::Exception("In omd::compute_ot_expression: expression evaluation returned value of unknown type");
	}
}
void run_show_fields_of_last_raw_tick_test(show_fields_of_last_raw_tick_test_params_t const &show_fields_of_last_raw_tick_test_params,char const *context_name,char const *database_name)
{
	std::vector<std::string> field_names;
	if (show_fields_of_last_raw_tick_test_params.fields.size() > 0)
	{
		char const *fields_str=show_fields_of_last_raw_tick_test_params.fields.c_str();	
		char const *tmp_str;
		while ( (tmp_str=strchr(fields_str,','))!=NULL)
		{
			field_names.push_back(std::string(fields_str,tmp_str-fields_str));
			fields_str=tmp_str+1;
		}
		field_names.push_back(std::string(fields_str));
	}

	omd::TickDumpWriter tick_dump_writer(context_name,database_name,"PRIMARY",show_fields_of_last_raw_tick_test_params.mount_name.c_str());
	std::vector<std::string> filenames;
	omd_TickDumpWriter_find_files_within_age(tick_dump_writer,&filenames,86400*100); //go back 100 days looking for the latest raw data file

	std::vector<std::string>::reverse_iterator it=filenames.rbegin();
	std::vector<std::string>::reverse_iterator end_it=filenames.rend();
	for (;it!=end_it;++it)
	{
		omd::timeval_t timestamp;
		std::vector<std::string> field_values;
		bool last_tick_found_flag;
		omd_TickDumpWriter_extract_values_from_last_tick(tick_dump_writer,it->c_str(),field_names,&field_values,&timestamp,&last_tick_found_flag);
		if (last_tick_found_flag==false)
		{
			continue;
		}
		std::vector<std::string>::const_iterator value_it=field_values.begin();
		std::vector<std::string>::const_iterator value_end_it=field_values.end();
		std::vector<std::string>::const_iterator name_it=field_names.begin();
		for (;value_it!=value_end_it;++value_it,++name_it)
		{
			printf("last tick: field %s value %s\n",name_it->c_str(),value_it->c_str());
		}
		printf("last tick seconds %d microseconds %d\n",(int)timestamp.tv_sec,(int)timestamp.tv_usec);
		break;
	}
	if (it==end_it)
	{
		printf("last tick was not found\n");
	}
	
}

void run_collector_with_ticks_as_structures_test(collector_with_ticks_as_structures_test_params_t const &collector_with_ticks_as_structures_test_params,char const *context_name,char const *database_name)
{
	struct trd_struct_t
	{
		double price;
		omd::OT_int16 size;
	};

	omd::TickDumpWriter tick_dump_writer(context_name,database_name,"PRIMARY",collector_with_ticks_as_structures_test_params.mount_name.c_str());
	tick_dump_writer.do_not_add_omdseq();
	if (collector_with_ticks_as_structures_test_params.allow_concurrent_writes_into_other_days_flag==true)
	{
		tick_dump_writer.allow_concurrent_writes_into_other_days();
	}

	bool track_changes_flag=false;
	omd::TickDescriptorForStruct<trd_struct_t> tick_descriptor("trd_struct",track_changes_flag);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,price);
	TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,size);

	omd::TickDumpWriter::TickDescriptorHandle tick_descriptor_handle=tick_dump_writer.submit_tick_descriptor(tick_descriptor);
	int num_ticks=50;
	omd::timeval_t timeval=omd::YYYYMMDDhhmmss_to_timeval(collector_with_ticks_as_structures_test_params.date*(omd::OT_int64)1000000,"GMT");

	trd_struct_t trd_struct;
	trd_struct.price=100;
	trd_struct.size=100;

	for (int i=0;i<num_ticks;++i)
	{
		trd_struct.price+=0.01;
		trd_struct.size+=10;
		timeval.tv_sec+=1;	
		tick_dump_writer.submit_tick("IBM.N-TRD",tick_descriptor_handle,timeval,&trd_struct);
	}
}

void run_save_and_load_otq_test(save_and_load_otq_test_params_t const &save_and_load_otq_test_params,omd::Connection &connection)
{
	char const *otq_file_name=save_and_load_otq_test_params.otq_file_name.c_str();

	omd::timeval_t start_time(0,0);
	omd::timeval_t end_time(0,0);
	omd::Graph graph;
	omd::RequestGroup request_group;
	MyCallbackObject callback_object1("graph_to_save", false);
	omd::EventProcessor &passthrough1= graph.add_root("PASSTHROUGH", callback_object1);
	passthrough1.bind_tick_type("TRD");
	omd::EventProcessor &passthrough2= passthrough1.add_source("PASSTHROUGH");
	omd::EventProcessor &num_ticks1= passthrough2.add_source("NUM_TICKS");
	num_ticks1.set_parameter("BUCKET_INTERVAL","600");
	omd::RequestGroup::TimeIntervalProperties tip;
	tip.set_timezone("EST5EDT");
	int symbol_date=0;
	std::vector <std::string> symbols;
	symbols.push_back("TAQ::IBM");
	symbols.push_back("TAQ::AA");
	omd_RequestGroup_add_requests(request_group,symbols, graph, start_time, end_time, symbol_date);
	omd::QueryConcurrency in_query_concurrency;
	in_query_concurrency.set_max_concurrency(2);
	in_query_concurrency.process_dbs_concurrently();
	request_group.set_query_concurrency(in_query_concurrency);
	
	request_group.save_to_file( otq_file_name, "graph_to_save", tip);
	omd::OtqQuery otq_query(otq_file_name);
	omd::RequestGroupsWithTIP request_groups_with_tip;
	otq_query.parse(connection,false);
	MyCallbackObject callback_object2("graph_to_retrieve", false);
	omd_OtqQuery_extract_queries(otq_query,&request_groups_with_tip,callback_object2);
	for (int i=0;i<request_groups_with_tip.size();++i)
	{
		omd::QueryConcurrency const &out_query_concurrency=request_groups_with_tip[i].get_request_group().get_query_concurrency();
		printf("process_dbs_concurrently=%d\n",out_query_concurrency.is_db_processing_concurrent());
		printf("max_concurrency=%d\n",out_query_concurrency.get_max_concurrency());
		
	}
}
void run_save_and_load_chain_query_test(save_and_load_chain_query_test_params_t const &save_and_load_chain_query_test_params,omd::Connection &connection)
{
	char const *otq_file_name=save_and_load_chain_query_test_params.otq_file_name.c_str();

	omd::timeval_t start_time(0,0);
	omd::timeval_t end_time(0,0);
	//omd::Graph graph;
	omd::RequestGroup::ChainQueryGroup chain_query_group;
	std::vector<std::string> chain_queries;
	chain_queries.push_back("NUM_TICKS(BUCKET_INTERVAL=600),PASSTHROUGH,PASSTHROUGH;TRD");
	chain_query_group.set_chain_queries(chain_queries);
	chain_query_group.set_otq_query_name("chain");
	MyCallbackObject callback_object1("graph_to_save", false);
	omd::RequestGroup::TimeIntervalProperties tip;
	tip.set_timezone("EST5EDT");
	int symbol_date=0;
	std::vector <std::string> symbols;
	symbols.push_back("TAQ::IBM");
	symbols.push_back("TAQ::AA");
	omd::QueryConcurrency in_query_concurrency;
	in_query_concurrency.set_max_concurrency(2);
	in_query_concurrency.process_dbs_concurrently();
	chain_query_group.set_query_concurrency(in_query_concurrency);
	chain_query_group.set_time_interval_properties(tip);
	chain_query_group.set_symbol_date(symbol_date);
	chain_query_group.set_start_time(start_time);
	chain_query_group.set_end_time(end_time);
	chain_query_group.set_symbol_names(symbols);
	omd::RequestGroupWithTIP request_group_with_tip;
	request_group_with_tip.set_chain_query_group(chain_query_group);
	
	request_group_with_tip.save_to_file(otq_file_name);
	
	omd::OtqQuery otq_query(otq_file_name);
	omd::RequestGroupsWithTIP request_groups_with_tip;
	otq_query.parse(connection,false);
	MyCallbackObject callback_object2("graph_to_retrieve", false);
	omd_OtqQuery_extract_queries(otq_query,&request_groups_with_tip,callback_object2);
	for (int i=0;i<request_groups_with_tip.size();++i)
	{
		omd::QueryConcurrency const &out_query_concurrency=request_groups_with_tip[i].get_chain_query_group().get_query_concurrency();
		printf("process_dbs_concurrently=%d\n",out_query_concurrency.is_db_processing_concurrent());
		printf("max_concurrency=%d\n",out_query_concurrency.get_max_concurrency());
		
	}
}

void run_save_and_load_sql_query_test(save_and_load_sql_query_test_params_t const &save_and_load_sql_query_test_params,omd::Connection &connection)
{
	char const *otq_file_name=save_and_load_sql_query_test_params.otq_file_name.c_str();

	omd::timeval_t start_time(1041379200,0);
	omd::timeval_t end_time(1280597605,0);
	//omd::Graph graph;
	omd::SqlQuery sql_query;
	sql_query.set_sql_statement("select * from OTQ_CHAIN.\"NUM_TICKS;TRD\" where symbol_name='DEMO_L1::A'");
	sql_query.set_otq_query_name("sql");
	omd::RequestGroup::TimeIntervalProperties tip;
	tip.set_timezone("EST5EDT");
	sql_query.set_start_time(start_time);
	sql_query.set_end_time(end_time);
	omd::RequestGroupWithTIP request_group_with_tip;
	request_group_with_tip.set_sql_query(sql_query);
	request_group_with_tip.set_time_interval_properties(tip);

	request_group_with_tip.save_to_file(otq_file_name);
	
	omd::OtqQuery otq_query(otq_file_name);
	omd::RequestGroupsWithTIP request_groups_with_tip;
	otq_query.parse(connection,false);
	MyCallbackObject callback_object2("graph_to_retrieve", false);
	omd_OtqQuery_extract_queries(otq_query,&request_groups_with_tip,callback_object2);

	if(request_groups_with_tip.size() != 1)
	{
		std::string msg=std::string("Expected only 1 query inside otq file ") + otq_file_name + ". Found " + std::to_string(request_groups_with_tip.size());
		throw std::runtime_error(msg.c_str());
	}

	const char * tz = request_groups_with_tip[0].get_time_interval_properties().get_timezone();
	if(strcmp(tz, "EST5EDT") != 0 && strcmp(tz, "America/New_York") != 0)
	{
		std::string msg=std::string("Timezone in the otq file ") + otq_file_name + " expected to be either EST5EDT or America/New_York. Found: " + tz;
		throw std::runtime_error(msg.c_str());
	}

	printf("Query name=%s\n",request_groups_with_tip[0].get_description().get_query_name());
}

void run_corp_actions_q_interface_test(corp_actions_q_interface_test_params_t const& corp_actions_q_interface_test_params, char const* context_name)
{
	char const* adjustment_rule_str = (corp_actions_q_interface_test_params.adjustment_rule.size() != 0
		? corp_actions_q_interface_test_params.adjustment_rule.c_str()
		: NULL);
	char const* adjustment_types_str = (corp_actions_q_interface_test_params.adjustment_types.size() != 0
		? corp_actions_q_interface_test_params.adjustment_types.c_str()
		: NULL);
	std::unique_ptr<QInterfaceCorpActionsState, void(*)(QInterfaceCorpActionsState*)> corp_actions_state(
		q_if_create_corp_actions_state(context_name
			, corp_actions_q_interface_test_params.symbology.c_str()
			, corp_actions_q_interface_test_params.symbol.c_str()
			, corp_actions_q_interface_test_params.symbol_date
			, corp_actions_q_interface_test_params.adjustment_date
			, adjustment_rule_str
			, adjustment_types_str)
		, q_if_destroy_corp_actions_state);

	std::string const& filename = corp_actions_q_interface_test_params.input_file;
	std::ifstream file(filename);

	if (!file.is_open())
		throw std::invalid_argument("Error: Cannot open file " + filename);

	std::vector<std::string> field_names;
	std::vector<omd::OT_int64> timestamps;
	std::vector<std::vector<double>> field_values;
	std::vector<std::vector<double>> converted_field_values;
	bool title_line_parsed = false;

	std::string line;

	auto is_space = [](std::string const& token)
	{
		for (int i = 0; i < token.size(); ++i)
		{
			if (!std::isspace(token[i]))
				return false;
		}
		return true;
	};

	while (std::getline(file, line)) {

		if (line.empty()) continue;
		if (title_line_parsed && line[0] == '#') continue;

		if (!title_line_parsed && line[0] == '#')
		{
			std::stringstream ss(line);
			std::string token;
			while (std::getline(ss, token, ','))
			{
				if (!is_space(token))
					field_names.push_back(token);
			}
			if (field_names.size() < 2)
				throw std::invalid_argument("Error: failed to parse file " + filename + ": there should be at least two columns");

			title_line_parsed = true;
			field_values.resize(field_names.size() - 1);
			converted_field_values.resize(field_names.size() - 1);
			continue;
		}

		if (!title_line_parsed)
			throw std::invalid_argument("Error: failed to parse file " + filename + ": the first line should be title line");
		

		std::stringstream ss(line);
		std::string token;

		if (!std::getline(ss, token, ','))
			throw std::invalid_argument("Error: failed to parse line \"" + line + "\"");

		long long timestamp = std::stoll(token);

		std::vector<double> row;
		while (std::getline(ss, token, ',')) 
		{
			if (!is_space(token)) 
				row.push_back(std::stod(token));
		}

		if (row.size() != field_values.size())
			throw std::invalid_argument("Error: failed to parse line \"" + line + "\": invalid number of columns");

		timestamps.push_back(timestamp);

		for (size_t i = 0; i < row.size(); ++i) 
			field_values[i].push_back(row[i]);
	}

	int const num_values = timestamps.size();
	for (int i = 0; i < field_values.size(); ++i)
	{
		converted_field_values[i].resize(num_values);
		q_if_corp_actions(corp_actions_state.get(), num_values, timestamps.data(), field_values[i].data(), converted_field_values[i].data());
	}

	
	for (int i = 0; i < field_names.size(); ++i)
		std::cout << field_names[i] << ',';

	std::cout << '\n';
	std::cout << std::fixed << std::setprecision(5);

	for (int i = 0; i < num_values; ++i)
	{
		std::cout << timestamps[i];
		for (int j = 0; j < converted_field_values.size(); ++j)
			std::cout << ',' << std::setprecision(5) << converted_field_values[j][i];
		std::cout << '\n';
	}
}

void run_describe_otq_test(describe_otq_test_params_t const &describe_otq_test_params,omd::Connection &connection)
{
	char const *filename=describe_otq_test_params.otq_file_name.c_str();
	FILE *file=fopen(filename,"rb");
	if (file==NULL)
	{
		std::string msg=std::string("Can not open file ")+filename+":"+strerror(errno);
		throw std::runtime_error(msg.c_str());
	}
		
	struct stat file_stat;
	if (stat(filename,&file_stat)!=0)
	{
		std::string msg=std::string("Can not stat file ")+filename+":"+strerror(errno);
		throw std::runtime_error(msg.c_str());
	}
	omd::OT_int64 file_size=file_stat.st_size;
	char *otq_file_buffer=new char[file_size+1];
	if (fread(otq_file_buffer,file_size,1,file)!=1)
	{
		std::string msg=std::string("Error reading file ")+filename;
		delete []otq_file_buffer;
		throw std::runtime_error(msg.c_str());
	}
	otq_file_buffer[file_size]=0;
	try
	{
		omd::OtqQuery otq_query(otq_file_buffer,file_size+1);
		bool convert_chain_queries_to_graph_flag=false;
		otq_query.parse(connection,convert_chain_queries_to_graph_flag);
		omd::RequestGroupsWithTIP request_groups_with_tip;
		omd::EventProcessor::EmptyOutputCallback callback;
		omd_OtqQuery_extract_queries(otq_query,&request_groups_with_tip,callback);
		omd::RequestGroupsWithTIP::const_iterator it=request_groups_with_tip.begin();
		omd::RequestGroupsWithTIP::const_iterator end_it=request_groups_with_tip.end();
		for (;it!=end_it;++it)
		{
			omd::RequestGroup::Description const &description=it->get_description();
			if (it->is_chain_query()==true)
			{
				printf("Chain query %s, description: %s\n",description.get_query_name(),description.get_query_description());
			}
			else if (it->is_sql_query()==true)
			{
				printf("Sql query %s, description: %s\n",description.get_query_name(),description.get_query_description());
			}
			else
			{
				printf("Graph query %s, description: %s\n",description.get_query_name(),description.get_query_description());
			}
			char const *start_time_expression=it->get_start_time_expression();
			char const *end_time_expression=it->get_end_time_expression();
			if (start_time_expression[0]!=0)
			{
				printf("start time expression:%s\n",start_time_expression);
			}
			if (end_time_expression[0]!=0)
			{
				printf("end time expression:%s\n",end_time_expression);
			}
	
			int num_parameters=description.get_num_parameters();
			for (int i=0;i<num_parameters;++i)
			{
				omd::RequestGroup::Parameter const &parameter=description.get_parameter(i);
				printf("query parameter %s, default value %s, current value %s\n",parameter.get_name(),parameter.get_default_value(),parameter.get_current_value());
			}
			if (it->is_chain_query()==true)
			{
				omd::RequestGroup::ChainQueryGroup const &chain_query_group= it->get_chain_query_group();
				int number_of_symbol_specs=chain_query_group.get_number_of_symbol_specs();
				for (int j=0;j<number_of_symbol_specs;++j)
				{
					printf("Symbol %s\n",chain_query_group.get_symbol_spec(j).get_symbol_name());
				}
			}
			else
			{
				omd::RequestGroup const &request_group=it->get_request_group();
				int num_requests=request_group.get_num_requests();
				for (int i=0;i<num_requests;++i)
				{
					omd::Request const &request=request_group.get_request(i);
					int num_outputs=request.get_number_of_outputs();
					printf("Request %d, number of outputs %d \n",i+1,num_outputs);

					int number_of_symbol_specs=request.get_number_of_symbol_specs();
					for (int j=0;j<number_of_symbol_specs;++j)
					{
						printf("Symbol %s\n",request.get_symbol_spec(j).get_symbol_name());
					}
					
				}
			}
		}
	}	
	catch ( ... )
	{
		delete []otq_file_buffer;
		throw;
	}
	delete []otq_file_buffer;
}
void run_graph_test(graph_test_params_t const &graph_test_params,omd::Connection &connection)
{
	omd::timeval_t start_time(0,0);
	omd::timeval_t end_time(0,0);

	if (graph_test_params.start_time_str.size() > 0 )
	{
		try
		{
			start_time.tv_sec=omd::YYYYMMDDhhmmss_to_gmt_seconds(atoll(graph_test_params.start_time_str.c_str()),graph_test_params.timezone.c_str());
		}
		catch (omd::Exception const & error)
		{
			std::string msg=std::string("Invalid start time:  ")+error.what();
			throw std::runtime_error(msg.c_str());
		}
	}    
	if (graph_test_params.end_time_str.size() > 0 )
	{
		try
		{
			end_time.tv_sec=omd::YYYYMMDDhhmmss_to_gmt_seconds(atoll(graph_test_params.end_time_str.c_str()),graph_test_params.timezone.c_str());
		}
		catch (omd::Exception const & error)
		{
			std::string msg=std::string("Invalid start time:  ")+error.what();
			throw std::runtime_error(msg.c_str());
		}
	}    

	{
		//create a graph with callback attached to a non-leaf node, to make sure GUI shows this node as one that always produces output
		omd::Graph graph;
		omd::RequestGroup request_group;
		MyCallbackObject callback_object1("graph_test1a", false);
		omd::EventProcessor &passthrough1= graph.add_root("PASSTHROUGH", callback_object1);
		passthrough1.bind_tick_type("TRD");
		omd::EventProcessor &passthrough2= passthrough1.add_source("PASSTHROUGH");
		omd::EventProcessor &num_ticks1= passthrough2.add_source("NUM_TICKS");
		num_ticks1.set_parameter("BUCKET_INTERVAL","600");
		MyCallbackObject callback_object2("graph_test1b", false);
		num_ticks1.add_callback(callback_object2);
		omd::RequestGroup::TimeIntervalProperties tip;
		tip.set_timezone(graph_test_params.timezone.c_str());
		int symbol_date=0;
		omd_RequestGroup_add_requests(request_group,graph_test_params.symbols, graph, start_time, end_time, symbol_date);
	
		request_group.save_to_file( (graph_test_params.otq_save_dir + "/graph_test1.otq").c_str(), "graph_test1", tip);
		MyCallbackObject common_callback_object("graph_test1", false);
		omd::RequestGroup::process_otq_file((graph_test_params.otq_save_dir + "/graph_test1.otq").c_str(),common_callback_object,connection);
	}

	{
		//create a graph with no callback attached to root
		omd::Graph graph;
		omd::RequestGroup request_group;
		omd::EventProcessor &passthrough1=graph.add_root("PASSTHROUGH");
		passthrough1.bind_tick_type("TRD");
		omd::EventProcessor &passthrough2= passthrough1.add_source("PASSTHROUGH");
		omd::EventProcessor &num_ticks1= passthrough1.add_sink("NUM_TICKS");
		num_ticks1.set_parameter("BUCKET_INTERVAL","600");
		MyCallbackObject callback_object1("graph_test2a", false);
		num_ticks1.add_callback(callback_object1);
		omd::RequestGroup::TimeIntervalProperties tip;
		tip.set_timezone(graph_test_params.timezone.c_str());
		int symbol_date=0;
		omd_RequestGroup_add_requests(request_group,graph_test_params.symbols, graph, start_time, end_time, symbol_date);
	
		request_group.save_to_file( (graph_test_params.otq_save_dir + "/graph_test2.otq").c_str(), "graph_test2", tip);
		MyCallbackObject common_callback_object("graph_test2", false);
		omd::RequestGroup::process_otq_file((graph_test_params.otq_save_dir + "/graph_test2.otq").c_str(),common_callback_object,connection);
	}

	{
		//create a graph with a tick type bound to a sink node of a particular node
		omd::Graph graph;
		omd::RequestGroup request_group;
		omd::EventProcessor &passthrough1=graph.add_root("PASSTHROUGH");
		omd::EventProcessor &passthrough2= passthrough1.add_sink("PASSTHROUGH");
		passthrough2.bind_tick_type("TRD");
		MyCallbackObject callback_object("graph_test3a", false);
		passthrough2.add_callback(callback_object);
		omd::RequestGroup::TimeIntervalProperties tip;
		tip.set_timezone(graph_test_params.timezone.c_str());
		int symbol_date=0;
		request_group.add_requests(graph_test_params.symbols, graph, start_time, end_time, symbol_date);
		request_group.process_requests(connection, tip);
	}

	{

		omd::RequestGroup request_group;
		MyCallbackObject callback_object("graph_test3b", false);
		omd::RequestGroup::TimeIntervalProperties tip;
		tip.set_timezone(graph_test_params.timezone.c_str());
		int symbol_date=0;
		std::vector<std::string>::const_iterator symbol_it=graph_test_params.symbols.begin();
		std::vector<std::string>::const_iterator symbol_end_it=graph_test_params.symbols.end();
		for (;symbol_it!=symbol_end_it;++symbol_it)
		{
			//create a graph with a symbol and a tick type bound to a sink node of a particular node
			omd::Graph graph;
			omd::EventProcessor &passthrough1=graph.add_root("PASSTHROUGH");
			omd::EventProcessor &passthrough2= passthrough1.add_sink("PASSTHROUGH");
			omd::EventProcessor &passthrough3= passthrough2.add_sink("PASSTHROUGH");
			passthrough3.bind(symbol_it->c_str());
			passthrough3.bind_tick_type("TRD");
			passthrough3.add_callback(callback_object);
			request_group.add_request(graph, start_time, end_time, symbol_date);
		}
		request_group.process_requests(connection, tip);
	}
}

void run_server_monitor_test(server_monitor_test_params_t server_monitor_test_params, char const * context_name)
{
	char const *username=server_monitor_test_params.username.c_str();

	omd::ServerMonitor server_monitor;
	omd::Connection remote_connection;
	remote_connection.connect(context_name, username);

	omd::ServerLocations server_locations;
	omd_ServerMonitor_get_server_locations(server_monitor,&server_locations,context_name);

	omd::ServerLocations::const_iterator sl_it = server_locations.begin();
	omd::ServerLocations::const_iterator end_sl_it = server_locations.end();
		
	for(; sl_it!=end_sl_it; ++ sl_it)
	{
		omd::ActiveQueries active_queries;
		omd_ServerMonitor_get_active_queries(server_monitor,&active_queries,remote_connection,sl_it->c_str(), 0);
		if(active_queries.empty()==true)
		{
			continue;
		}
		printf("On server %s:\n", sl_it->c_str());
		omd::ActiveQueries::const_iterator aq_it = active_queries.begin();
		omd::ActiveQueries::const_iterator end_aq_it = active_queries.end();
		std::vector<std::string> query_names;
		omd::QueryIds query_ids;
		for(; aq_it != end_aq_it; ++aq_it)
		{
			query_names.push_back(std::string(aq_it->get_global_query_name()));
			query_ids.push_back(aq_it->get_query_id());
		}
		sort(query_names.begin(), query_names.end());
		std::vector<std::string>::const_iterator qn_it = query_names.begin();
		std::vector<std::string>::const_iterator end_qn_it = query_names.end();
		for(; qn_it != end_qn_it; ++qn_it)
		{
			printf("global query name: %s\n", qn_it->c_str());
		}
		omd::QueryProgressInfoList progress_info_list;
		omd_ServerMonitor_get_query_progress(server_monitor, &progress_info_list, remote_connection, sl_it->c_str(), query_ids);
		if(progress_info_list.size() == query_ids.size())
		{
			printf("All expected query progresses are found\n");
		}
	}
}


void graph_stage1(std::vector<std::string> symbols, 
	int symbol_date,
	omd::timeval_t start_time,
	omd::timeval_t end_time,
	std::string timezone, 
	bool apply_times_daily, 
	bool running_query,
	omd::RequestGroupWithTIP *request_group_with_tip)
{
	omd::Graph graph;
	omd::RequestGroup group;

	MyCallbackObject callback_object("multistage_stage1", false);

	omd::EventProcessor &find_db_symbols_ep = graph.add_root("FIND_DB_SYMBOLS", callback_object);
	find_db_symbols_ep.set_parameter("PATTERN", "%");
	find_db_symbols_ep.set_parameter("SHOW_ORIGINAL_SYMBOLS", "false");
	find_db_symbols_ep.set_parameter("DISCARD_ON_MATCH", "false");
	find_db_symbols_ep.bind_tick_type("TRD");

	omd::RequestGroup::TimeIntervalProperties tip;
	tip.set_timezone(timezone.c_str());
	tip.apply_times_daily(apply_times_daily);
	tip.set_running_query_flag(running_query);

	omd_RequestGroup_add_requests(group,symbols, graph, start_time, end_time, symbol_date);
	if (request_group_with_tip==NULL)
	{
		group.save_to_file("memory/graph_query_stage1.otq", "stage1", tip);
	}
	else
	{
		group.set_otq_query_name("stage1");
		request_group_with_tip->set_request_group(group);
		request_group_with_tip->set_time_interval_properties(tip);
	}
}

void graph_stage2(std::vector<std::string> symbols,
	int symbol_date,
	omd::timeval_t start_time,
	omd::timeval_t end_time,
	std::string timezone, 
	bool apply_times_daily, 
	bool running_query,
	omd::RequestGroupWithTIP *request_group_with_tip)
{
	omd::Graph graph;
	omd::RequestGroup group;

	MyCallbackObject callback_object("multistage_stage2", false);

	omd::EventProcessor &value_compare_ep = graph.add_root("VALUE_COMPARE", callback_object);
	value_compare_ep.set_parameter("VALUE", "1000");
	value_compare_ep.set_parameter("FIELD", "VALUE");
	value_compare_ep.bind_tick_type("TRD");
	omd::EventProcessor &merge_ep = value_compare_ep.add_source("MERGE");
	omd_EventProcessor_bind(merge_ep,symbols);
	omd::EventProcessor &num_ticks_ep = merge_ep.add_source("NUM_TICKS");
	num_ticks_ep.bind_tick_type("TRD");
	
	omd::RequestGroup::TimeIntervalProperties tip;
	tip.set_timezone(timezone.c_str());
	tip.apply_times_daily(apply_times_daily);
	tip.set_running_query_flag(running_query);

	omd_RequestGroup_add_requests(group,std::vector<std::string>(), graph, start_time, end_time, symbol_date);
	if (request_group_with_tip==NULL)
	{
		group.save_to_file("memory/graph_query_stage2.otq", "stage2", tip);
	}
	else
	{
		group.set_otq_query_name("stage2");
		request_group_with_tip->set_request_group(group);
		request_group_with_tip->set_time_interval_properties(tip);
	}
}

void graph_stage3(std::vector<std::string> symbols,
	int symbol_date,
	omd::timeval_t start_time,
	omd::timeval_t end_time,
	std::string timezone, 
	bool apply_times_daily, 
	bool running_query,
	omd::Connection& connection,
	omd::RequestGroupWithTIP *request_group_with_tip)
{
	omd::Graph graph;
	omd::RequestGroup group;

	MyCallbackObject callback_object("multistage_stage3", false);
	omd::EventProcessor &average_ep = graph.add_root("AVERAGE", callback_object);
	average_ep.bind_tick_type("TRD");

	omd::RequestGroup::TimeIntervalProperties tip;
	tip.set_timezone(timezone.c_str());
	tip.apply_times_daily(apply_times_daily);
	tip.set_running_query_flag(running_query);
	
	omd_RequestGroup_add_requests(group,symbols, graph, start_time, end_time, symbol_date);
	if (request_group_with_tip==NULL)
	{
		group.process_requests(connection,tip);
	}
	else
	{
		group.set_otq_query_name("stage3");
		request_group_with_tip->set_request_group(group);
		request_group_with_tip->set_time_interval_properties(tip);
	}
}

void run_create_multistage_query_otq_test( create_multistage_query_otq_test_params_t create_multistage_query_otq_test_params,const char * context, omd::Connection& connection)
{
	std::list<std::string> symbol_names_list;
	if(!create_multistage_query_otq_test_params.symbol_file_name.empty())
	{
		extract_symbols_names_from_file(create_multistage_query_otq_test_params.symbol_file_name.c_str(),&symbol_names_list);
	}
	std::list<std::string>::const_iterator lit = symbol_names_list.begin();
	std::list<std::string>::const_iterator lit_end = symbol_names_list.end();
	for(; lit != lit_end; ++ lit)
	{
		create_multistage_query_otq_test_params.symbols.push_back(*lit);
	}
	omd::timeval_t start_time(0,0);
	omd::timeval_t end_time(0,0);

	if (create_multistage_query_otq_test_params.start_time_str.size() > 0 )
	{
		try
		{
			start_time.tv_sec=omd::YYYYMMDDhhmmss_to_gmt_seconds(atoll(create_multistage_query_otq_test_params.start_time_str.c_str()),create_multistage_query_otq_test_params.timezone.c_str());
		}
		catch (omd::Exception const & error)
		{
			std::string msg=std::string("Invalid start time:  ")+error.what();
			throw std::runtime_error(msg.c_str());
		}
	}    
	if (create_multistage_query_otq_test_params.end_time_str.size() > 0)
	{
		try
		{
			end_time.tv_sec=omd::YYYYMMDDhhmmss_to_gmt_seconds(atoll(create_multistage_query_otq_test_params.end_time_str.c_str()),create_multistage_query_otq_test_params.timezone.c_str());
		}
		catch (omd::Exception const & error)
		{
			std::string msg=std::string("Invalid end time:  ")+error.what();
			throw std::runtime_error(msg.c_str());
		}
	}
	omd::RequestGroupWithTIP request_group_with_tip_stage1;
	graph_stage1(create_multistage_query_otq_test_params.symbols, 
		create_multistage_query_otq_test_params.symbol_date, 
		start_time,
		end_time, 
		create_multistage_query_otq_test_params.timezone, 
		create_multistage_query_otq_test_params.apply_times_daily_flag, 
		create_multistage_query_otq_test_params.running_query_flag,
		&request_group_with_tip_stage1); // this writes to an in-memory file
	
	std::vector <std::string> symbols_for_2nd_stage;
	symbols_for_2nd_stage.push_back("eval(\"THIS::stage1\")");
	omd::RequestGroupWithTIP request_group_with_tip_stage2;
	graph_stage2(symbols_for_2nd_stage, 
		create_multistage_query_otq_test_params.symbol_date, 
		start_time,
		end_time, 
		create_multistage_query_otq_test_params.timezone, 
		create_multistage_query_otq_test_params.apply_times_daily_flag, 
		create_multistage_query_otq_test_params.running_query_flag,
		&request_group_with_tip_stage2); // this writes to an  in-memory file

	std::vector <std::string> symbols_for_3rd_stage;
	symbols_for_3rd_stage.push_back("eval(\"THIS::stage2\")");
	omd::RequestGroupWithTIP request_group_with_tip_stage3;

	// set explicitly graph reuse flag to false
	omd::RequestGroup::QueryProperties &query_properties = request_group_with_tip_stage3.get_query_properties();
	query_properties.set_property_value("ALLOW_GRAPH_REUSE","FALSE");
	request_group_with_tip_stage3.set_query_properties(query_properties);

	graph_stage3(symbols_for_3rd_stage,
		create_multistage_query_otq_test_params.symbol_date, 
		start_time,
		end_time, 
		create_multistage_query_otq_test_params.timezone, 
		create_multistage_query_otq_test_params.apply_times_daily_flag, 
		create_multistage_query_otq_test_params.running_query_flag, 
		connection,
		&request_group_with_tip_stage3);

	omd::RequestGroupsWithTIP request_groups_with_tip;
	request_groups_with_tip.push_back(request_group_with_tip_stage1);
	request_groups_with_tip.push_back(request_group_with_tip_stage2);
	request_groups_with_tip.push_back(request_group_with_tip_stage3);
	omd_OtqQuery_save_to_otq_query_file(request_groups_with_tip,create_multistage_query_otq_test_params.otq_file_name.c_str());
	if (strncmp(create_multistage_query_otq_test_params.otq_file_name.c_str(),"memory/",7)==0)
	{
		omd::OtqQuery otq_query((create_multistage_query_otq_test_params.otq_file_name+"::stage3").c_str());
		MyCallbackObject cb("",false);
		omd::RequestGroup::process_otq_file(otq_query,cb,connection);
	}
	
}
void run_multistage_query_test( multistage_query_test_params_t multistage_query_test_params, const char * context, omd::Connection& connection )
{
	std::list<std::string> symbol_names_list;
	if(!multistage_query_test_params.symbol_file_name.empty())
	{
		extract_symbols_names_from_file(multistage_query_test_params.symbol_file_name.c_str(),&symbol_names_list);
	}
	std::list<std::string>::const_iterator lit = symbol_names_list.begin();
	std::list<std::string>::const_iterator lit_end = symbol_names_list.end();
	for(; lit != lit_end; ++ lit)
	{
		multistage_query_test_params.symbols.push_back(*lit);
	}
	omd::timeval_t start_time(0,0);
	omd::timeval_t end_time(0,0);

	if (multistage_query_test_params.start_time_str.size() > 0 )
	{
		try
		{
			start_time.tv_sec=omd::YYYYMMDDhhmmss_to_gmt_seconds(atoll(multistage_query_test_params.start_time_str.c_str()),multistage_query_test_params.timezone.c_str());
		}
		catch (omd::Exception const & error)
		{
			std::string msg=std::string("Invalid start time:  ")+error.what();
			throw std::runtime_error(msg.c_str());
		}
	}    
	if (multistage_query_test_params.end_time_str.size() > 0)
	{
		try
		{
			end_time.tv_sec=omd::YYYYMMDDhhmmss_to_gmt_seconds(atoll(multistage_query_test_params.end_time_str.c_str()),multistage_query_test_params.timezone.c_str());
		}
		catch (omd::Exception const & error)
		{
			std::string msg=std::string("Invalid end time:  ")+error.what();
			throw std::runtime_error(msg.c_str());
		}
	}

	graph_stage1(multistage_query_test_params.symbols, 
		multistage_query_test_params.symbol_date, 
		start_time,
		end_time, 
		multistage_query_test_params.timezone, 
		multistage_query_test_params.apply_times_daily_flag, 
		multistage_query_test_params.running_query_flag,
		NULL); // this writes to an in-memory file
	
	std::vector <std::string> symbols_for_2nd_stage;
	symbols_for_2nd_stage.push_back("eval(\"memory/graph_query_stage1.otq::stage1\")");
	graph_stage2(symbols_for_2nd_stage, 
		multistage_query_test_params.symbol_date, 
		start_time,
		end_time, 
		multistage_query_test_params.timezone, 
		multistage_query_test_params.apply_times_daily_flag, 
		multistage_query_test_params.running_query_flag,
		NULL); // this writes to an  in-memory file
	
	std::vector <std::string> symbols_for_3rd_stage;
	symbols_for_3rd_stage.push_back("eval(\"memory/graph_query_stage2.otq::stage2\")");
	graph_stage3(symbols_for_3rd_stage,
		multistage_query_test_params.symbol_date, 
		start_time,
		end_time, 
		multistage_query_test_params.timezone, 
		multistage_query_test_params.apply_times_daily_flag, 
		multistage_query_test_params.running_query_flag, 
		connection,
		NULL);
}
class QueryKillCallbackObject : public omd::EventProcessor::OutputCallback
{
	std::string *global_query_id;
	omd::Connection &connection;
	bool cancelled_flag;

	public:

	void process_symbol_name(char const *symbol_name)
	{
	}
	void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor_param)
	{
	}
	void process_event(omd::Tick const &tick,omd::timeval_t const &time)
	{
		if (this->global_query_id->empty()==false && this->cancelled_flag==false)
		{
			omd::ServerMonitor monitor;
			int num_stopped_queries;
			int num_hosts_contacted;
			int num_hosts_down;
			monitor.terminate_query_everywhere(connection, this->global_query_id->c_str(), &num_stopped_queries,&num_hosts_contacted,&num_hosts_down);
			//this->cancelled_flag=true;//there was an issue with JOIN_WITH_QUERY, it was not killed with one call
		}
	}
	void done(void)
	{

	}
	void process_error(int error_code,char const *error_msg)
	{
	}

	virtual OutputCallback *replicate(void) const
	{
		return new QueryKillCallbackObject(global_query_id,connection);
	}
	virtual void destroy(void)
	{
		delete this;
	}
	void set_query_name(char const *query_name)
	{
	}
	QueryKillCallbackObject(std::string *global_query_id_param,omd::Connection &connection_param):global_query_id(global_query_id_param),connection(connection_param),cancelled_flag(false)
	{
	}
	~QueryKillCallbackObject(void)
	{
	}
};
void run_synchronous_kill_test(query_level_callback_test_params_t query_level_callback_test_params, const char * context)
{
	omd::Connection connection;
	connection.connect(context);
	printf("Executing query: %s\n",query_level_callback_test_params.otq_query_name.c_str());
	omd::OtqQuery otq_query(query_level_callback_test_params.otq_query_name.c_str());
	std::string global_query_id;
	QueryKillCallbackObject killer_callback(&global_query_id,connection);
	MyQueryLevelCallback my_query_level_callback(&global_query_id);
	otq_query.set_query_level_callback(&my_query_level_callback);
	omd::RequestGroupsWithTIP request_groups_with_tip;
	otq_query.parse(connection,false);
	omd_OtqQuery_extract_queries(otq_query,&request_groups_with_tip,killer_callback);
	omd::RequestGroupsWithTIP::iterator request_group_with_tip_it=request_groups_with_tip.begin();
	omd::RequestGroupsWithTIP::iterator request_group_with_tip_it_end=request_groups_with_tip.end();
	omd::RequestGroup::ChainQueryGroup chain_query_group;
	std::vector<std::string> chain_queries;
	for (;request_group_with_tip_it!=request_group_with_tip_it_end;++request_group_with_tip_it)
	{
		if (request_group_with_tip_it->is_chain_query()==true)
		{
			if (chain_queries.empty()==true)
			{
				chain_query_group=request_group_with_tip_it->get_chain_query_group();
			}
			chain_queries.push_back(request_group_with_tip_it->get_chain_query_group().get_chain_query(0));
			printf("Adding chain query to group: %s\n",request_group_with_tip_it->get_chain_query_group().get_chain_query(0));
		}
	}
	try
	{
		if (chain_queries.empty()==false)
		{
			chain_query_group.set_query_level_callback(&my_query_level_callback);
			omd_RequestGroup_ChainQueryGroup_set_chain_queries(chain_query_group,chain_queries);
			omd_RequestGroup_ChainQueryGroup_set_chain_query_aliases(chain_query_group,std::vector<std::string>());
			omd::RequestGroup::process_chain_queries(chain_query_group,killer_callback,connection);
		}
		else
		{
			omd::RequestGroup::process_otq_file(otq_query,killer_callback,connection);
		}
	}
	catch (std::exception &ex)
	{
		printf("Error while executing query: %s",ex.what());
	}
}
void run_query_level_callback_test(query_level_callback_test_params_t query_level_callback_test_params, const char * context)
{
	omd::Connection connection;
	connection.connect(context);
	omd::OtqQuery otq_query(query_level_callback_test_params.otq_query_name.c_str());
	omd::EventProcessor::EmptyOutputCallback empty_callback;
	MyQueryLevelCallback my_query_level_callback(NULL);
	otq_query.set_query_level_callback(&my_query_level_callback);
	omd::RequestGroup::process_otq_file(otq_query,empty_callback,connection);
}

void run_dynamic_config_test(dynamic_config_test_params_t const &dynamic_config_test_params,char const *context_name)
{
	omd::OneTickConfig one_tick_config;
	one_tick_config.add_config_parameter((std::string("DB_LOCATOR.")+context_name).c_str(),"<API>");
	one_tick_config.add_config_parameter("OTQ_FILE_PATH",dynamic_config_test_params.otq_file_path.c_str());
	omd::OneTickLib one_tick_app(one_tick_config);

	omd::OneTickConfig::ConfigSection top_config_section("");
	omd::OneTickConfig::ConfigSection version_section("VERSION_INFO");
	version_section.add_parameter("VERSION","2");
	omd::OneTickConfig::ConfigSection databases_section("DATABASES");
	omd::OneTickConfig::ConfigSection tick_servers_section("TICK_SERVERS");
	omd::OneTickConfig::ConfigSection tick_servers_location_sectiom("location");
	tick_servers_location_sectiom.add_parameter("location",dynamic_config_test_params.tick_servers_location.c_str());
	tick_servers_section.add_section(tick_servers_location_sectiom);
	top_config_section.add_section(version_section);
	top_config_section.add_section(databases_section);
	top_config_section.add_section(tick_servers_section);

	omd::OneTickConfig::Context context(context_name,top_config_section);
	one_tick_app.add_dynamic_context(context);	
	
	omd::OtqQuery otq_query(dynamic_config_test_params.otq_query_name.c_str());
	
	bool show_request_summary_only_flag=false;
	MyCallbackObject my_callback_object("test_query",show_request_summary_only_flag);
	omd::Connection connection;
	connection.connect(context_name); 
	omd::RequestGroup::process_otq_file(otq_query,my_callback_object,connection);
}
void run_config_section_load_test(config_section_load_test_params_t const &config_section_load_test_params)
{
	omd::OneTickConfig::ConfigSection config_section;
	config_section.load(config_section_load_test_params.serialized_config_section.c_str());

	std::string config_str;
	convert_config_section_to_string(config_section,&config_str);

	printf("%s",config_str.c_str());
}
void convert_config_section_to_string(omd::OneTickConfig::ConfigSection const &config_section,std::string *result_config_str)
{
	*result_config_str+="<";
	char const *section_name=config_section.get_name();
	*result_config_str+=section_name;
	int num_parameters=config_section.get_num_parameters();
	for (int i=0;i<num_parameters;++i)
	{
		char const  *name;
		char const  *value;
		config_section.get_parameter(i,&name,&value);
		*result_config_str+=" ";
		*result_config_str+=name;
		*result_config_str+="=\"";
		*result_config_str+=value;
		*result_config_str+="\"";
	}
	*result_config_str+=">\n";

	int num_config_sections=config_section.get_num_config_sections();
	for (int i=0;i<num_config_sections;++i)
	{
		omd::OneTickConfig::ConfigSection const &child_config_section=config_section.get_config_section(i);
		convert_config_section_to_string(child_config_section,result_config_str);
	}

	*result_config_str+="</";
	*result_config_str+=section_name;
	*result_config_str+=">\n";
}
void run_user_provided_resource_limits_test(user_provided_resource_limits_test_params_t const &params,char const *context_name)
{
	omd::Connection connection;
	connection.connect(context_name);

	omd::OtqQuery query(params.otq_file.c_str());
	query.parse(connection);
	omd::RequestGroupsWithTIP request_groups_with_tip;
	omd::EventProcessor::EmptyOutputCallback empty_callback;
	omd_OtqQuery_extract_queries(query,&request_groups_with_tip, empty_callback);

	omd::RequestGroup::QueryProperties query_properties;
	query_properties.set_resource_limits(params.resource_limits.c_str());

	omd::RequestGroupsWithTIP::iterator it=request_groups_with_tip.begin();
	omd::RequestGroupsWithTIP::iterator end_it=request_groups_with_tip.end();
	for(;it!=end_it;++it)
	{
		omd::RequestGroup &request=it->get_request_group();
		request.process_requests(connection,it->get_time_interval_properties(),query_properties);
	}
}
void run_query_auto_termination_test(query_auto_termination_test_params_t const &params,char const *context_name)
{
	std::string error_summary="\n";
	bool exception_thrown=false;

	omd::Connection connection;
	connection.connect(context_name);
	omd::OtqQuery query(params.otq_file.c_str());
	query.parse(connection);
	omd::EventProcessor::EmptyOutputCallback empty_callback;

	if(params.set_time_limit_via_otq_query_properties==true)
	{
		omd::RequestGroup::QueryProperties query_properties;
		query_properties.set_query_auto_termination_time_limit(params.auto_termination_limit);
		query.add_query_properties(query_properties);
		try
		{
			omd::RequestGroup::process_otq_file(query, empty_callback, connection);
		}
		catch (omd::Exception const &exception)
		{
			exception_thrown=true;
			error_summary+=exception.what();
			error_summary+="\n";
		}
	}
	else
	{
		omd::RequestGroupsWithTIP request_groups_with_tip;
		omd_OtqQuery_extract_queries(query,&request_groups_with_tip, empty_callback);

		omd::RequestGroup::QueryProperties query_properties;

		omd::RequestGroupsWithTIP::iterator it=request_groups_with_tip.begin();
		omd::RequestGroupsWithTIP::iterator end_it=request_groups_with_tip.end();
		for(;it!=end_it;++it)
		{
			query_properties.set_query_auto_termination_time_limit(params.auto_termination_limit);
			omd::RequestGroup &request=it->get_request_group();

			try
			{
				request.process_requests(connection,it->get_time_interval_properties(),query_properties);
			}
			catch (omd::Exception const &exception)
			{
				exception_thrown=true;
				error_summary+=exception.what();
				error_summary+="\n";
			}
		}
	}

	if(exception_thrown)
	{
		throw omd::Exception(error_summary.c_str());
	}
}
void run_cep_request_pool_test(cep_request_pool_test_params_t const &params,char const *context_name)
{
	omd::Connection connection;
	connection.connect(context_name);

	std::list<std::string> symbol_op_list;
	std::map<std::string,symbol_handle_holder_t> symbol_name_symbol_handle_holder_map;
	extract_symbols_names_from_file(params.file_with_requests.c_str(),&symbol_op_list);
	// symbols in the file should be of the form subscription_id,symbol_name,operation, where operation is A or D

	omd::OneTickUtil::Mutex operation_completion_mutex;
	omd::OneTickUtil::Condition operation_completion_condition(operation_completion_mutex);


	omd::CEPRequestPoolProcessor cep_request_pool_processor(params.max_symbols_per_query,params.max_expected_symbols,connection);
	if (params.num_threads_per_db > 0)
	{
		cep_request_pool_processor.use_round_robin_to_choose_thread_for_symbol(params.num_threads_per_db);
	}
	if (params.start_time_str.size())
	{
		cep_request_pool_processor.set_start_time_for_subscriptions(omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(atoll(params.start_time_str.c_str()), "GMT"), 0));
	}
	int symbol_start_time_offset_msec = atoi(params.symbol_start_time_offset_msec_str.c_str());
	int symbol_end_time_offset_msec = atoi(params.symbol_end_time_offset_msec_str.c_str());

	if (params.otq_file.empty()==true)
	{
		omd::RequestGroupWithTIP request_group_with_tip;
		omd::RequestGroup::ChainQueryGroup chain_query_group;
		std::vector<std::string> chain_queries;
		chain_queries.push_back(params.chain_query);
		chain_query_group.set_chain_queries(chain_queries);
		omd::RequestGroup::TimeIntervalProperties time_interval_properties;
		time_interval_properties.set_running_query_flag(true);
		request_group_with_tip.set_chain_query_group(chain_query_group);
		request_group_with_tip.set_time_interval_properties(time_interval_properties);
		cep_request_pool_processor.register_query(request_group_with_tip);
	}
	else
	{
		omd::OtqQuery otq_query(params.otq_file.c_str());
		cep_request_pool_processor.register_otq_query(otq_query);
	}

	std::list<std::string>::const_iterator it=symbol_op_list.begin();
	std::list<std::string>::const_iterator end_it=symbol_op_list.end();
	for(;it!=end_it;++it)
	{
		char const *line=it->c_str();
		char const *comma1_ptr=strchr(line,',');
		if (comma1_ptr==NULL)
		{
			std::string msg=std::string("Unexpected format subscription/unsubscription line in run_cep_request_pool_test: ") +line;
			throw std::runtime_error(msg.c_str());
		}
		char const *comma2_ptr=strchr(comma1_ptr+1,',');
		if (comma2_ptr==NULL)
		{
			std::string msg=std::string("Unexpected format subscription/unsubscription line in run_cep_request_pool_test: ") +line;
			throw std::runtime_error(msg.c_str());
		}
		std::string subscription_id(line,comma1_ptr-line);
		std::string symbol(comma1_ptr+1,comma2_ptr-comma1_ptr-1);
		std::string op(comma2_ptr+1);

		bool done_in_request_thread_flag=false;

		omd::OneTickUtil::MutexLocker locker(operation_completion_condition.get_mutex());

		if(op=="A")
		{
			omd::SymbolSpec symbol_spec(symbol.c_str());
			if (params.symbol_start_time_offset_msec_str.size())
			{
				std::stringstream ss;
				omd::timeval_t now;
				get_current_time(&now);
				ss << ((omd::OT_int64)now.tv_sec*1000)+symbol_start_time_offset_msec;
				symbol_spec.add_parameter("_PARAM_START_TIME", ss.str().c_str());
			}
			if (params.symbol_end_time_offset_msec_str.size())
			{
				std::stringstream ss;
				omd::timeval_t now;
				get_current_time(&now);
				ss << ((omd::OT_int64)now.tv_sec*1000)+symbol_end_time_offset_msec;
				symbol_spec.add_parameter("_PARAM_END_TIME", ss.str().c_str());
			}
			symbol_handle_holder_t symbol_handle_holder(0);
			CEPRequestPoolCallback callback(symbol.c_str(),omd::OneTickUtil::get_current_thread_id(),&operation_completion_condition,&done_in_request_thread_flag);

			int symbol_handle=cep_request_pool_processor.add_subscription(symbol_spec,callback);
			symbol_handle_holder.symbol_handle=symbol_handle;
			symbol_name_symbol_handle_holder_map[subscription_id]=symbol_handle_holder;
		}
		else if(op=="D")
		{
			bool subscription_found_flag;
			if (params.unsubscribe_by_symbol_name_flag==true)
			{
				omd::SymbolSpec symbol_spec(symbol.c_str());
				subscription_found_flag=cep_request_pool_processor.remove_subscription(symbol_spec);
			}
			else
			{
				subscription_found_flag=cep_request_pool_processor.remove_subscription(symbol_name_symbol_handle_holder_map[subscription_id].symbol_handle);
			}
			if (subscription_found_flag==false)
			{
				printf("CEPRequestPoolCallback: subscription with id %s was not found", subscription_id.c_str());
			}
			symbol_name_symbol_handle_holder_map.erase(subscription_id);
		}
		if (done_in_request_thread_flag==false)
		{
			bool timeout_flag=!operation_completion_condition.timed_wait(params.timeout_msec*1000);
			if (timeout_flag==true)
			{
				printf("CEPRequestPoolCallback: timed out waiting for %s operation to complete\n",op.c_str());
			}
		}	
	}

}
void run_load_context_test(char const *context_name)
{
	omd::OneTickLib *one_tick_lib_ptr=omd::OneTickLib::get_this_ptr();
	omd::OneTickConfig const &one_tick_config=one_tick_lib_ptr->get_config();
	omd::OneTickConfig::ConfigSection config_section;
	omd::OneTickConfig::Context context;
	one_tick_config.load_context(context_name,context);
	config_section=context.get_context_config();
	
	std::string config_str;
	convert_config_section_to_string(config_section,&config_str);
	printf("%s",config_str.c_str());
}
void run_load_main_config_test(void)
{
	omd::OneTickLib *one_tick_lib_ptr=omd::OneTickLib::get_this_ptr();
	omd::OneTickConfig const &one_tick_config=one_tick_lib_ptr->get_config();
	int num_config_params=one_tick_config.get_num_config_params();
	for (int i=0;i<num_config_params;++i)
	{
		printf("%s=%s\n",one_tick_config.get_config_parameter_name(i),one_tick_config.get_config_parameter_value(i));
	}
}
struct avg_price_state_per_query_t
{
	omd::OT_int64 num_ticks;
	double sum_of_prices;	
	char const *query_name;

	avg_price_state_per_query_t(void):num_ticks(0),sum_of_prices(0),query_name(NULL)
	{
	}
	avg_price_state_per_query_t(char const *query_name):num_ticks(0),sum_of_prices(0),query_name(query_name)
	{
	}
};
typedef std::vector<avg_price_state_per_query_t> avg_price_states_per_query_t;

struct avg_price_state_t
{
	avg_price_states_per_query_t avg_price_states_per_query;

	inline avg_price_state_per_query_t &get_state_for_query(char const *query_name)
	{
		avg_price_states_per_query_t::iterator it=this->avg_price_states_per_query.begin();
		avg_price_states_per_query_t::iterator end_it=this->avg_price_states_per_query.end();
		for (;it!=end_it;++it)
		{
			if (it->query_name==query_name)
			{
				return (*it);
			}
		}
		
		this->avg_price_states_per_query.push_back(avg_price_state_per_query_t(query_name));
		return (*this->avg_price_states_per_query.rbegin());
	}
};

void process_query_with_cursor(omd::Connection &connection,query_with_cursor_test_params_t const &query_with_cursor_test_params,omd::EventProcessor::OutputCallback &callback_object,omd::OT_int64 *tick_counter)
{
	typedef std::vector<avg_price_state_t> avg_price_states_t;

	omd::OtqQuery otq_query(query_with_cursor_test_params.otq_query_name.c_str());
	if (query_with_cursor_test_params.start_sec >= 0)
	{
		omd::timeval_t start_time(query_with_cursor_test_params.start_sec,0);
		otq_query.set_start_time(start_time);
	}
	if (query_with_cursor_test_params.end_sec >= 0)
	{
		omd::timeval_t end_time(query_with_cursor_test_params.end_sec,0);
		otq_query.set_end_time(end_time);
	}

	avg_price_states_t avg_price_states;
	std::list<std::string> symbol_names_list;
	extract_symbols_names_from_file(query_with_cursor_test_params.symbol_file_name.c_str(),&symbol_names_list);
	std::vector<omd::SymbolSpec> symbol_specs;
	

	{
		symbol_specs.reserve(symbol_names_list.size());
		if (query_with_cursor_test_params.bypass_cursor_flag==false)
		{
			avg_price_states.reserve(symbol_names_list.size());
		}
		std::list<std::string>::const_iterator it=symbol_names_list.begin();
		std::list<std::string>::const_iterator end_it=symbol_names_list.end();
		for (;it!=end_it;++it)
		{
			omd::SymbolSpec symbol_spec(it->c_str());
			if (query_with_cursor_test_params.bypass_cursor_flag==false)
			{
				avg_price_states.push_back(avg_price_state_t());
				symbol_spec.record_closure_ptr(&(*(avg_price_states.rbegin())) ); //point to the latest added state
			}
			symbol_specs.push_back(symbol_spec);
		}
	}

	omd_OtqQuery_set_symbol_specs(otq_query,symbol_specs);
	if (query_with_cursor_test_params.bypass_cursor_flag==true)
	{
		omd::RequestGroup::process_otq_file(otq_query,callback_object,connection);
	}
	else
	{
		omd::QueryWithCursor query_with_cursor(query_with_cursor_test_params.queue_size);
		query_with_cursor.process_otq_file(otq_query,connection);

		omd::QueryWithCursor::CollectionCursor& collection_cursor=query_with_cursor.get_cursor();
	
		int price_field_index=0;
		omd::QueryWithCursor::CollectionCursor::event_type_t event_type;
		char const *current_symbol_name;
		void *current_closure_ptr;
		omd::timeval_t timeout_interval;
		bool timed_out_flag=false;
		omd::timeval_t *timeout_interval_ptr=NULL;
		bool *timed_out_flag_ptr=NULL;
		if (query_with_cursor_test_params.event_timeout_msec > 0)
		{
			timeout_interval=omd::timeval_t(query_with_cursor_test_params.event_timeout_msec/1000,query_with_cursor_test_params.event_timeout_msec%1000*1000);
			timeout_interval_ptr=&timeout_interval;
			timed_out_flag_ptr=&timed_out_flag;
		}
		while (collection_cursor.fetch_event(&event_type,timeout_interval_ptr,timed_out_flag_ptr) ==true)
		{
			if (timed_out_flag_ptr!=NULL)
			{
				if (*timed_out_flag_ptr==true)
				{
					break;
				}
			}
			if (event_type==omd::QueryWithCursor::CollectionCursor::EVENT_TYPE_TICK)
			{
				omd::timeval_t time;
				omd::Tick tick=collection_cursor.get_current_tick(&time,&current_symbol_name,&current_closure_ptr);
				double price=tick.get_double(price_field_index);
				const char* output_stream_label=collection_cursor.get_current_output_stream_label();
				avg_price_state_per_query_t &avg_price_state_per_query_ptr=((avg_price_state_t *)current_closure_ptr)->get_state_for_query(output_stream_label);
				++avg_price_state_per_query_ptr.num_ticks;
				avg_price_state_per_query_ptr.sum_of_prices+=price;
			}
			else if (event_type==omd::QueryWithCursor::CollectionCursor::EVENT_TYPE_SCHEMA_CHANGE)
			{
				int num_fields=collection_cursor.get_num_of_fields();
				if (num_fields==1)
				{
					price_field_index=0;
				}
				else
				{
					for (int i=0;i<num_fields;++i)
					{
						omd::TickField field=collection_cursor.get_field(i);
						if (strcmp(field.get_name(),"PRICE")==0)
						{
							price_field_index=i;
						}
					}
				}	
			}
			else if (event_type==omd::QueryWithCursor::CollectionCursor::EVENT_TYPE_DONE)
			{
				collection_cursor.get_current_done_symbol(&current_symbol_name,&current_closure_ptr);	
				const char* output_stream_label=collection_cursor.get_current_output_stream_label();
				avg_price_state_per_query_t &avg_price_state_per_query_ptr=((avg_price_state_t *)current_closure_ptr)->get_state_for_query(output_stream_label);
				
				printf("avg price for symbol=%s, query=%s is %f num_ticks %d\n",current_symbol_name,output_stream_label,avg_price_state_per_query_ptr.sum_of_prices / avg_price_state_per_query_ptr.num_ticks,(int)avg_price_state_per_query_ptr.num_ticks);
			}
			else if (event_type==omd::QueryWithCursor::CollectionCursor::EVENT_TYPE_DATA_QAULITY_CHANGE)
			{
				omd::QueryWithCursor::DataQualityChange data_quality_change;
				collection_cursor.get_current_data_quality_change(&data_quality_change);
				printf("Data quality change %s for symbol %s\n",omd::get_data_quality_name(data_quality_change.get_data_quality()),data_quality_change.get_symbol_name());
			}
			else if (event_type==omd::QueryWithCursor::CollectionCursor::EVENT_TYPE_ERROR)
			{
				omd::QueryWithCursor::Error error;
				collection_cursor.get_current_error(&error);
				printf("Error %s for symbol %s\n",error.get_error_message(),error.get_symbol_name());
			}
		}
		omd::QueryWithCursor::QueryCompletionStatus query_completion_status;
		collection_cursor.get_query_completion_status(&query_completion_status);
		if (query_completion_status.get_error_code()!=0)
		{
			printf("Query returned error. Error code %d, error message: %s\n",query_completion_status.get_error_code(),query_completion_status.get_error_message());
		}
	}
	
}

void process_sql_query_with_cursor(omd::Connection& connection, query_with_cursor_test_params_t const& query_with_cursor_test_params, omd::EventProcessor::OutputCallback& callback_object, omd::OT_int64* tick_counter)
{
	typedef std::vector<avg_price_state_t> avg_price_states_t;

	omd::SqlQuery sql_query;
	sql_query.set_sql_statement(query_with_cursor_test_params.sql_query.c_str());
	
	omd::QueryWithCursor query_with_cursor(query_with_cursor_test_params.queue_size);
	query_with_cursor.process_sql_query(sql_query, connection);

	omd::QueryWithCursor::CollectionCursor& collection_cursor = query_with_cursor.get_cursor();

	int price_field_index = 0;
	omd::QueryWithCursor::CollectionCursor::event_type_t event_type;
	char const* current_symbol_name;
	void* current_closure_ptr;
	omd::timeval_t timeout_interval;
	bool timed_out_flag = false;
	omd::timeval_t* timeout_interval_ptr = NULL;
	bool* timed_out_flag_ptr = NULL;
	if (query_with_cursor_test_params.event_timeout_msec > 0)
	{
		timeout_interval = omd::timeval_t(query_with_cursor_test_params.event_timeout_msec / 1000, query_with_cursor_test_params.event_timeout_msec % 1000 * 1000);
		timeout_interval_ptr = &timeout_interval;
		timed_out_flag_ptr = &timed_out_flag;
	}
	int num_fields = 0;
	while (collection_cursor.fetch_event(&event_type, timeout_interval_ptr, timed_out_flag_ptr) == true)
	{
		if (timed_out_flag_ptr != NULL)
		{
			if (*timed_out_flag_ptr == true)
			{
				break;
			}
		}
		if (event_type == omd::QueryWithCursor::CollectionCursor::EVENT_TYPE_TICK)
		{
			omd::timeval_t time;
			omd::Tick tick = collection_cursor.get_current_tick(&time, &current_symbol_name, &current_closure_ptr);
			for (int i = 0; i < num_fields; ++i)
			{
				if (i != 0)
				{
					std::cout << ", ";
				}
				omd::DataType::data_type_t field_type = tick.get_type(i);
				switch (field_type)
				{
					case omd::DataType::TYPE_INT8:
					case omd::DataType::TYPE_INT16:
					case omd::DataType::TYPE_INT32:
					case omd::DataType::TYPE_INT64:
					case omd::DataType::TYPE_UINT64:
					case omd::DataType::TYPE_UINT32:
					{
						omd::OT_int64 val = tick.get_int64(i);
						std::cout << val;
						break;
					}
					case omd::DataType::TYPE_FLOAT:
					case omd::DataType::TYPE_DOUBLE:
					{
						double val = tick.get_double(i);
						std::cout << val;
						break;
					}					
					case omd::DataType::TYPE_TIME32:
					case omd::DataType::TYPE_TIME_MSEC64:
					case omd::DataType::TYPE_MSEC_DAY_OFFSET:
					case omd::DataType::TYPE_TIME_NSEC64:
					{
						omd::OT_int64 t = tick.get_int64(i);
						std::cout << t;
						break;
					}
					case omd::DataType::TYPE_STRING:
					case omd::DataType::TYPE_VARSTRING:
					{
						std::string str;
						omd_Tick_get_string_by_index(tick, i, str);
						std::cout << str.c_str() << " ";
						break;
					}					
				}
			}
			std::cout << std::endl;
		}
		else if (event_type == omd::QueryWithCursor::CollectionCursor::EVENT_TYPE_SCHEMA_CHANGE)
		{
			num_fields = collection_cursor.get_num_of_fields();
			for (int i = 0; i < num_fields; ++i)
			{
				omd::TickField field = collection_cursor.get_field(i);
				if (i != 0)
				{
					std::cout << ",";
				}
				std::cout << field.get_name();
			}
			std::cout << std::endl;
		}
		else if (event_type == omd::QueryWithCursor::CollectionCursor::EVENT_TYPE_DONE)
		{
		}
		else if (event_type == omd::QueryWithCursor::CollectionCursor::EVENT_TYPE_DATA_QAULITY_CHANGE)
		{
	
		}
		else if (event_type == omd::QueryWithCursor::CollectionCursor::EVENT_TYPE_ERROR)
		{
			omd::QueryWithCursor::Error error;
			collection_cursor.get_current_error(&error);
			printf("Error %s for symbol %s\n", error.get_error_message(), error.get_symbol_name());
		}
	}
	omd::QueryWithCursor::QueryCompletionStatus query_completion_status;
	collection_cursor.get_query_completion_status(&query_completion_status);
	if (query_completion_status.get_error_code() != 0)
	{
		printf("Query returned error. Error code %d, error message: %s\n", query_completion_status.get_error_code(), query_completion_status.get_error_message());
	}
}

int nested_otq_ep_test1(omd::Connection &connection,std::string const &nested_query,bool save_main_query_flag)
{
	//simple test
	omd::Graph gQuery;
	MyCallbackObject cb("",false);

	omd::EventProcessor &pt_ep = gQuery.add_root("PASSTHROUGH", cb);
	omd::EventProcessor &nested_otq_ep=pt_ep.add_ep_output_as_source("NESTED_OTQ","OUT");
	nested_otq_ep.set_parameter("OTQ_NAME",nested_query.c_str());
	omd::EventProcessor &add_fields_ep=nested_otq_ep.add_ep_output_as_source("ADD_FIELDS","IN","");
	add_fields_ep.set_parameter("FIELDS","NEW_TEST_FIELD1=\"--test field value--\"");

	pt_ep.bind_tick_type("TRD"); 

	std::vector<std::string> symbols;		
	symbols.push_back("DEMO_L1::AAA");
	omd::RequestGroup request_group;
	omd_RequestGroup_add_requests(request_group,symbols,gQuery, 
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201093000LL), "GMT"), 0),
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201230000LL), "GMT"), 0), 0);
	request_group.process_requests(connection);

	if (save_main_query_flag==true)
	{
		omd::TimeIntervalProperties tip;
		omd::RequestGroup::QueryProperties const query_properties;
		std::string const otq_file_path = global_nested_otq_save_dir + "/nest_otq_save_test_1.otq";	
		request_group.save_to_file(otq_file_path.c_str(),"Graph_1",tip,query_properties,connection);
	}

	return 0;
}
int nested_otq_ep_test1_otq_placeholder(omd::Connection& connection, std::string const& nested_query, bool save_main_query_flag)
{
	//simple test
	omd::Graph gQuery;
	MyCallbackObject cb("", false);

	omd::EventProcessor& pt_ep = gQuery.add_root("PASSTHROUGH", cb);
	omd::EventProcessor& nested_otq_ep = pt_ep.add_ep_output_as_source("OTQ_PLACEHOLDER", "OUT");
	nested_otq_ep.set_parameter("OTQ_PATH", nested_query.c_str());
	omd::EventProcessor& add_fields_ep = nested_otq_ep.add_ep_output_as_source("ADD_FIELDS", "IN", "");
	add_fields_ep.set_parameter("FIELDS", "NEW_TEST_FIELD1=\"--test field value--\"");

	pt_ep.bind_tick_type("TRD");

	std::vector<std::string> symbols;
	symbols.push_back("DEMO_L1::AAA");
	omd::RequestGroup request_group;
	omd_RequestGroup_add_requests(request_group, symbols, gQuery,
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201093000LL), "GMT"), 0),
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201230000LL), "GMT"), 0), 0);
	std::cout << "nested_otq_ep_test1_otq_placeholder" << std::endl;
	request_group.process_requests(connection);
	std::cout << "===================================" << std::endl;

	if (save_main_query_flag == true)
	{
		omd::TimeIntervalProperties tip;
		omd::RequestGroup::QueryProperties const query_properties;
		std::string const otq_file_path = global_nested_otq_save_dir + "/otq_ph_save_test_1.otq";
		request_group.save_to_file(otq_file_path.c_str(), "Graph_1", tip, query_properties, connection);
	}

	return 0;
}
int nested_otq_ep_test2(omd::Connection &connection,std::string const &nested_query)
{
	//test that correct output pins are connected
	omd::Graph gQuery;
	MyCallbackObject cb1("",false),cb2("",false);
	cb1.set_callback_label("CALLBACK1");
	cb2.set_callback_label("CALLBACK2");

	omd::EventProcessor &pt_ep1 = gQuery.add_root("PASSTHROUGH", cb1);

	omd::EventProcessor &nested_otq_ep=pt_ep1.add_ep_output_as_source("NESTED_OTQ","OUT1");
	nested_otq_ep.set_parameter("OTQ_NAME",nested_query.c_str());

	omd::EventProcessor &merge_ep=nested_otq_ep.add_sink_for_ep_output("MERGE","OUT2");
	merge_ep.add_callback(cb2);

	omd::EventProcessor &add_fields_ep=nested_otq_ep.add_ep_output_as_source("ADD_FIELDS","IN1","");
	add_fields_ep.set_parameter("FIELDS","NEW_FIELD_IN_HOST_QUERY=\"host query new field\"");

	pt_ep1.bind_tick_type("TRD"); 
	merge_ep.bind_tick_type("TRD"); 

	std::vector<std::string> symbols;		
	symbols.push_back("DEMO_L1::AAA");
	omd::RequestGroup request_group;
	omd_RequestGroup_add_requests(request_group,symbols,gQuery, 
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201093000LL), "GMT"), 0),
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201230000LL), "GMT"), 0) , 0);
	request_group.process_requests(connection);

	return 0;
}
int nested_otq_ep_test2_2(omd::Connection &connection, std::string const &nested_query, const char * in_pin)
{
	//test that correct output pins are connected
	omd::Graph gQuery;
	MyCallbackObject cb1("", false), cb2("", false);
	cb1.set_callback_label("CALLBACK1");
	cb2.set_callback_label("CALLBACK2");

	omd::EventProcessor &pt_ep1 = gQuery.add_root("PASSTHROUGH", cb1);

	omd::EventProcessor &nested_otq_ep = pt_ep1.add_ep_output_as_source("NESTED_OTQ", "OUT1");
	nested_otq_ep.set_parameter("OTQ_NAME", nested_query.c_str());

	omd::EventProcessor &merge_ep = nested_otq_ep.add_sink_for_ep_output("MERGE", "OUT2");
	merge_ep.add_callback(cb2);

	omd::EventProcessor &add_fields_ep = nested_otq_ep.add_source_for_ep_input("ADD_FIELDS", "", in_pin);
	add_fields_ep.set_parameter("FIELDS", "NEW_FIELD_IN_HOST_QUERY=\"host query new field\"");

	pt_ep1.bind_tick_type("TRD");
	merge_ep.bind_tick_type("TRD");

	std::vector<std::string> symbols;
	symbols.push_back("DEMO_L1::AAA");
	omd::RequestGroup request_group;
	omd_RequestGroup_add_requests(request_group, symbols, gQuery,
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201093000LL), "GMT"), 0),
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201230000LL), "GMT"), 0), 0);
	request_group.process_requests(connection);

	return 0;
}
int nested_otq_ep_test2_otq_placeholder(omd::Connection& connection, std::string const& nested_query)
{
	//test that correct output pins are connected
	omd::Graph gQuery;
	MyCallbackObject cb1("", false), cb2("", false);
	cb1.set_callback_label("CALLBACK1");
	cb2.set_callback_label("CALLBACK2");

	omd::EventProcessor& pt_ep1 = gQuery.add_root("PASSTHROUGH", cb1);

	omd::EventProcessor& nested_otq_ep = pt_ep1.add_ep_output_as_source("OTQ_PLACEHOLDER", "OUT1");
	nested_otq_ep.set_parameter("OTQ_PATH", nested_query.c_str());
	nested_otq_ep.set_parameter("INPUT_PIN_NAMES", "IN1 IN2");

	omd::EventProcessor& merge_ep = nested_otq_ep.add_sink_for_ep_output("MERGE", "OUT2");
	merge_ep.add_callback(cb2);

	omd::EventProcessor& add_fields_ep = nested_otq_ep.add_source_for_ep_input("ADD_FIELDS", "", "IN2");
	add_fields_ep.set_parameter("FIELDS", "NEW_FIELD_IN_HOST_QUERY=\"host query new field\"");

	pt_ep1.bind_tick_type("TRD");
	merge_ep.bind_tick_type("TRD");

	std::vector<std::string> symbols;
	symbols.push_back("DEMO_L1::AAA");
	omd::RequestGroup request_group;
	omd_RequestGroup_add_requests(request_group, symbols, gQuery,
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201093000LL), "GMT"), 0),
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201230000LL), "GMT"), 0), 0);
	std::cout << "nested_otq_ep_test2_otq_placeholder" << std::endl;
	request_group.process_requests(connection);
	std::cout << "===================================" << std::endl;

	return 0;
}
int nested_otq_ep_test3(omd::Connection &connection,bool save_main_query_flag)
{
	//test that correct input pin is connected
	omd::Graph gQuery;
	MyCallbackObject cb("",false);
	
	omd::EventProcessor &pt_ep = gQuery.add_root("PASSTHROUGH", cb);

	omd::EventProcessor &nested_otq_ep=pt_ep.add_ep_output_as_source("NESTED_OTQ","OUT");
	nested_otq_ep.set_parameter("OTQ_NAME","nested_otqs.otq::Graph_3");

	omd::EventProcessor &add_fields_ep=nested_otq_ep.add_ep_output_as_source("ADD_FIELDS","IN1","");
	add_fields_ep.set_parameter("FIELDS","TEST_FIELD=\"--test field value--\"");

	pt_ep.bind_tick_type("TRD"); 

	std::vector<std::string> symbols;		
	symbols.push_back("DEMO_L1::AAA");

	omd::RequestGroup request_group;
	omd_RequestGroup_add_requests(request_group,symbols,gQuery, 
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201093000LL), "GMT"), 0),
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201230000LL), "GMT"), 0), 0);
	request_group.process_requests(connection);


	if (save_main_query_flag==true)
	{
		omd::TimeIntervalProperties tip;
		omd::RequestGroup::QueryProperties const query_properties;
		std::string const otq_file_path = global_nested_otq_save_dir + "/nest_otq_save_test_3.otq";	
		request_group.save_to_file(otq_file_path.c_str(),"Graph_1",tip,query_properties,connection);
	}

	return 0;
}
int nested_otq_ep_test4(omd::Connection &connection,bool save_main_query_flag)
{
	// OTQ specified in NESTED_OTQ EP has nested OTQs
	omd::Graph gQuery;
	MyCallbackObject cb1("",false),cb2("",false);
	cb1.set_callback_label("CALLBACK1");
	cb2.set_callback_label("CALLBACK2");

	omd::EventProcessor &pt_ep1 = gQuery.add_root("PASSTHROUGH", cb1);

	omd::EventProcessor &nested_otq_ep=pt_ep1.add_ep_output_as_source("NESTED_OTQ","OUT1");
	nested_otq_ep.set_parameter("OTQ_NAME","nested_otqs.otq::Graph_4");

	omd::EventProcessor &merge_ep=nested_otq_ep.add_sink_for_ep_output("MERGE","OUT2");
	merge_ep.add_callback(cb2);

	omd::EventProcessor &add_fields_ep=nested_otq_ep.add_ep_output_as_source("ADD_FIELDS","IN","");
	add_fields_ep.set_parameter("FIELDS","NEW_FIELD_IN_HOST_QUERY=\"host query new field\"");

	pt_ep1.bind_tick_type("TRD"); 
	merge_ep.bind_tick_type("TRD"); 

	std::vector<std::string> symbols;		
	symbols.push_back("DEMO_L1::AAA");

	omd::RequestGroup request_group;
	omd_RequestGroup_add_requests(request_group,symbols,gQuery, 
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201093000LL), "GMT"), 0),
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201230000LL), "GMT"), 0), 0);
	request_group.process_requests(connection);

	if (save_main_query_flag==true)
	{
		omd::TimeIntervalProperties tip;
		std::string const otq_name="nest_otq_save_test_4.otq";
		std::string const otq_file_path = global_nested_otq_save_dir + "/" + otq_name;
		omd::RequestGroup::QueryProperties const query_properties;
		try
		{
			request_group.save_to_file(otq_file_path.c_str(),"Graph_1",tip);//this should throw
		}
		catch (std::exception const & error)
		{
			std::cout << "While executing " << otq_name << " query " << "Exception was thrown: " << error.what() << std::endl;
		}
		request_group.save_to_file(otq_file_path.c_str(),"Graph_1",tip,query_properties,connection);
	}

	return 0;
}

int nested_otq_ep_test5(omd::Connection &connection)
{
	// test OTQ_PARAMETERS parameter for NESTED_OTQ EP.
	MyCallbackObject cb("",false);
	{
		omd::Graph gQuery;

		omd::EventProcessor &pt_ep = gQuery.add_root("PASSTHROUGH", cb);
		omd::EventProcessor &nested_otq_ep=pt_ep.add_ep_output_as_source("NESTED_OTQ","OUT");
		nested_otq_ep.set_parameter("OTQ_NAME","nested_otqs.otq::Graph_6");
		nested_otq_ep.set_parameter("OTQ_PARAMETERS","PARAM1=PARAM1_VALUE,PARAM2=\"VALUE_WITH_CO,,,,MMAS\",PARAM3=VALUE_WI\\,TH_ESCAPED_CO\\,MMAS,PARAM4=\'VALUE_WITH_CO,,,,MMAS\',PARAM5=value_wi\\=th_escaped_eq\\=_sign");
		omd::EventProcessor &add_fields_ep=nested_otq_ep.add_ep_output_as_source("ADD_FIELDS","IN","");
		add_fields_ep.set_parameter("FIELDS","NEW_TEST_FIELD1=\"--test field value--\"");

		pt_ep.bind_tick_type("TRD"); 

		std::vector<std::string> symbols;		
		symbols.push_back("DEMO_L1::AAA");
		omd::RequestGroup request_group;
		omd_RequestGroup_add_requests(request_group,symbols,gQuery, 
			omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201093000LL), "GMT"), 0),
			omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201230000LL), "GMT"), 0),0);
		request_group.process_requests(connection);
	}

	{
		omd::Graph gQueryForEmptyParams;

		omd::EventProcessor &pt_ep = gQueryForEmptyParams.add_root("PASSTHROUGH", cb);
		omd::EventProcessor &nested_otq_ep=pt_ep.add_ep_output_as_source("NESTED_OTQ","OUT");
		nested_otq_ep.set_parameter("OTQ_NAME","nested_otqs.otq::Graph_6");
		nested_otq_ep.set_parameter("OTQ_PARAMETERS","PARAM1=,PARAM2=\"VALUE_WITH_CO,,,,MMAS\",PARAM3=,PARAM4=,PARAM5=value_wi\\=th_escaped_eq\\=_sign");
		omd::EventProcessor &add_fields_ep=nested_otq_ep.add_ep_output_as_source("ADD_FIELDS","IN","");
		add_fields_ep.set_parameter("FIELDS","NEW_TEST_FIELD1=\"--test field value--\"");

		pt_ep.bind_tick_type("TRD"); 

		std::vector<std::string> symbols;		
		symbols.push_back("DEMO_L1::AAA");
		omd::RequestGroup request_group;
		omd_RequestGroup_add_requests(request_group,symbols,gQueryForEmptyParams, 
			omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201093000LL), "GMT"), 0),
			omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201230000LL), "GMT"), 0),0);
		request_group.process_requests(connection);
	}

	
	return 0;
}

int nested_otq_ep_test6(omd::Connection &connection)
{
	//test with 1 node (in inner query)
	omd::Graph gQuery;
	MyCallbackObject cb("",false);

	std::vector<std::string> symbols;		
	symbols.push_back("DEMO_L1::AAA");

	omd::EventProcessor &pt_ep = gQuery.add_root("ADD_FIELDS", cb);
	pt_ep.set_parameter("FIELDS","NEW_NESTED_FIELD=\"nested field value\"");
	pt_ep.set_input_pin_name("IN");
	pt_ep.set_output_pin_name("OUT");
	pt_ep.bind_tick_type("TRD");
	omd::RequestGroup request_group;
	omd_RequestGroup_add_requests(request_group,symbols,gQuery,
			omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201093000LL), "GMT"), 0),
			omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201230000LL), "GMT"), 0),0);

	omd::TimeIntervalProperties tip;
	std::string otq_file_path=global_nested_otq_save_dir+"/saved_query_0.otq";
	omd::RequestGroup::QueryProperties query_properties;
	request_group.save_to_file(otq_file_path.c_str(), "query_0", tip);

	nested_otq_ep_test1(connection,otq_file_path,false);

	return 0;
}

int nested_otq_ep_test7(omd::Connection &connection)
{
	////test with 2 inputs and 2 outputs
	omd::Graph gQuery;
	MyCallbackObject cb("",false);

	std::vector<std::string> symbols;		
	symbols.push_back("DEMO_L1::AAA");

	omd::EventProcessor &add_fields_ep1=gQuery.add_root("ADD_FIELDS", cb);
	add_fields_ep1.set_parameter("FIELDS","NEW_NESTED_FIELD1=\"out1 branch\"");
	add_fields_ep1.set_output_pin_name("OUT1");
	omd::EventProcessor &merge_ep=add_fields_ep1.add_source("MERGE");
	omd::EventProcessor &add_fields_ep2=merge_ep.add_sink("ADD_FIELDS");
	add_fields_ep2.add_callback(cb);
	add_fields_ep2.set_parameter("FIELDS","NEW_NESTED_FIELD1=\"out2 branch\"");
	add_fields_ep2.set_output_pin_name("OUT2");

	omd::EventProcessor &pt_ep1=merge_ep.add_source("PASSTHROUGH");
	pt_ep1.set_input_pin_name("IN1");
	omd::EventProcessor &pt_ep2=merge_ep.add_source("PASSTHROUGH");
	pt_ep2.set_parameter("FIELDS", "NEW_FIELD_IN_HOST_QUERY");
	pt_ep2.set_parameter("DROP_FIELDS", "true");
	pt_ep2.set_input_pin_name("IN2");

	omd::RequestGroup request_group;
	omd_RequestGroup_add_requests(request_group,symbols,gQuery,
			omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201093000LL), "GMT"), 0),
			omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201230000LL), "GMT"), 0),0);

	omd::TimeIntervalProperties tip;
	std::string otq_file_path=global_nested_otq_save_dir+"/saved_query_1.otq";
	omd::RequestGroup::QueryProperties query_properties;
	request_group.save_to_file(otq_file_path.c_str(), "query_0", tip);

	nested_otq_ep_test2(connection, otq_file_path);
	nested_otq_ep_test2_2(connection, otq_file_path, "IN1");
	nested_otq_ep_test2_2(connection, otq_file_path, "IN2");

	return 0;
}
int nested_otq_ep_test8(omd::Connection &connection,std::string const &nested_query,bool save_main_query_flag)
{
	omd::Graph gQuery;
	MyCallbackObject cb("",false);

	omd::EventProcessor &nested_otq_ep = gQuery.add_root("NESTED_OTQ", cb);	
	nested_otq_ep.set_parameter("OTQ_NAME", nested_query.c_str());
	nested_otq_ep.bind_tick_type("TRD");

	std::vector<std::string> symbols;		
	symbols.push_back("DEMO_L1::AAA");
	omd::RequestGroup request_group1;
	omd_RequestGroup_add_requests(request_group1,symbols,gQuery, 
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201093000LL), "GMT"), 0),
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201230000LL), "GMT"), 0), 0);
	request_group1.process_requests(connection);


	omd::EventProcessor &add_fields_ep=nested_otq_ep.add_ep_output_as_source("ADD_FIELDS","IN","");
	add_fields_ep.set_parameter("FIELDS","NEW_TEST_FIELD1=\"--test field value--\"");
	omd::RequestGroup request_group2;
	omd_RequestGroup_add_requests(request_group2,symbols,gQuery,
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201093000LL), "GMT"), 0),
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201230000LL), "GMT"), 0), 0);
	request_group2.process_requests(connection);

	if (save_main_query_flag==true)
	{
		omd::TimeIntervalProperties tip;
		omd::RequestGroup::QueryProperties const query_properties;
		std::string const otq_file_path = global_nested_otq_save_dir + "/nest_otq_save_test_8.otq";	
		request_group2.save_to_file(otq_file_path.c_str(),"Graph_1",tip,query_properties,connection);
	}

	return 0;
}

int nested_otq_ep_test9(omd::Connection &connection,std::string const &nested_query,std::string const &output_pin,bool save_main_query_flag)
{
	omd::Graph gQuery;
	MyCallbackObject cb("",false);
	std::cout << "nested_otq_ep_test9" << std::endl;

	omd::EventProcessor &pt_ep = gQuery.add_root("PASSTHROUGH", cb);
	omd::EventProcessor &nested_otq_ep=pt_ep.add_ep_output_as_source("NESTED_OTQ",output_pin.c_str());
	nested_otq_ep.add_callback(cb);
	nested_otq_ep.set_parameter("OTQ_NAME",nested_query.c_str());
	omd::EventProcessor &add_fields_ep=nested_otq_ep.add_ep_output_as_source("ADD_FIELDS","IN","");
	add_fields_ep.set_parameter("FIELDS","NEW_TEST_FIELD1=\"--test field value--\"");

	std::vector<std::string> symbols;		
	symbols.push_back("DEMO_L1::AAA");
	omd::RequestGroup request_group1;
	omd_RequestGroup_add_requests(request_group1,symbols,gQuery, 
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201093000LL), "GMT"), 0),
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201230000LL), "GMT"), 0), 0);

	omd::RequestGroup::QueryProperties qp;
	qp.set_property_value(omd::RequestGroup::QueryProperties::QUERY_PROPERTY_ENABLE_TICK_BLOCK_SUPPORT, "false");
	request_group1.process_requests(connection, omd::TimeIntervalProperties(), qp);


	if (save_main_query_flag==true)
	{
		omd::TimeIntervalProperties tip;
		omd::RequestGroup::QueryProperties const query_properties;
		size_t const nest_query_name_start=nested_query.rfind(':');
		std::string const otq_file_path = global_nested_otq_save_dir + "/nest_otq_save_test_9_"+nested_query.substr(nest_query_name_start+1)+output_pin+".otq";	
		request_group1.save_to_file(otq_file_path.c_str(),"Graph_1",tip,query_properties,connection);
	}

	return 0;
}
int nested_otq_ep_test10(omd::Connection &connection)
{
	////test with multiple output ep
	omd::Graph gQuery;
	MyCallbackObject cb("", false);

	std::vector<std::string> symbols;
	symbols.push_back("DEMO_L1::AAA");

	omd::EventProcessor &add_fields_ep1 = gQuery.add_root("WHERE_CLAUSE", cb);
	add_fields_ep1.set_parameter("WHERE", "PRICE > 60");
	add_fields_ep1.set_output_pin_name("IF", "OUT1");
	add_fields_ep1.set_output_pin_name("ELSE", "OUT2");
	omd::EventProcessor &merge_ep = add_fields_ep1.add_source("MERGE");
	omd::EventProcessor &add_fields_ep2 = merge_ep.add_sink("ADD_FIELDS");
	add_fields_ep2.add_callback(cb);
	add_fields_ep2.set_parameter("FIELDS", "NEW_NESTED_FIELD1=\"out2 branch\"");
	add_fields_ep2.set_output_pin_name("OUT3");

	
	omd::RequestGroup request_group;
	omd_RequestGroup_add_requests(request_group, symbols, gQuery,
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201093000LL), "GMT"), 0),
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201230000LL), "GMT"), 0), 0);

	omd::TimeIntervalProperties tip;
	std::string otq_file_path = global_nested_otq_save_dir + "/saved_query_2.otq";
	omd::RequestGroup::QueryProperties query_properties;
	request_group.save_to_file(otq_file_path.c_str(), "query_0", tip);

	omd::Graph gQuery2;
	MyCallbackObject cb1("", false), cb2("", false);
	cb1.set_callback_label("CALLBACK1");
	cb2.set_callback_label("CALLBACK2");

	omd::EventProcessor &pt_ep1 = gQuery2.add_root("PASSTHROUGH", cb1);

	omd::EventProcessor &nested_otq_ep = pt_ep1.add_ep_output_as_source("NESTED_OTQ", "OUT1");
	nested_otq_ep.set_parameter("OTQ_NAME", otq_file_path.c_str());

	omd::EventProcessor &add_fld = nested_otq_ep.add_sink_for_ep_output("ADD_FIELDS", "OUT2");
	add_fld.add_callback(cb2);
	add_fld.set_parameter("FIELDS", "NEW_FIELD_IN_HOST_QUERY=\"host query new field\"");

	pt_ep1.bind_tick_type("TRD");
	add_fld.bind_tick_type("TRD");

	omd::RequestGroup request_group2;
	omd_RequestGroup_add_requests(request_group2, symbols, gQuery2,
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201093000LL), "GMT"), 0),
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201230000LL), "GMT"), 0), 0);
	request_group2.process_requests(connection);


	return 0;
}

int nested_otq_ep_test11(omd::Connection &connection, std::string const &nested_query)
{
	omd::Graph gQuery;
	MyCallbackObject cb("", false);
	omd::EventProcessor::EmptyOutputCallback empty_cb;
	std::cout << "nested_otq_ep_test11" << std::endl;

	omd::EventProcessor &add_f = gQuery.add_root("ADD_FIELD", empty_cb);
	add_f.set_parameter("FIELD", "NEW");
	add_f.set_parameter("VALUE", "1");
	omd::EventProcessor &nested_otq_ep = add_f.add_ep_input_as_sink("NESTED_OTQ", "IN1");
	nested_otq_ep.add_callback(cb);
	nested_otq_ep.set_parameter("OTQ_NAME", nested_query.c_str());
	add_f.add_ep_input_as_sink(nested_otq_ep, "IN2");

	std::vector<std::string> symbols;
	symbols.push_back("DEMO_L1::AAA");
	omd::RequestGroup request_group1;
	omd_RequestGroup_add_requests(request_group1, symbols, gQuery,
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201093000LL), "GMT"), 0),
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201230000LL), "GMT"), 0), 0);
	request_group1.process_requests(connection);

	return 0;
}

int nested_otq_ep_test12(omd::Connection& connection, std::string const& nested_query)
{
	omd::Graph gQuery;
	MyCallbackObject cb("", false);
	std::cout << "nested_otq_ep_test12" << std::endl;

	omd::EventProcessor& add_f = gQuery.add_root("ADD_FIELD");
	add_f.set_parameter("FIELD", "NEW");
	add_f.set_parameter("VALUE", "1234");
	omd::EventProcessor& nested_otq_ep = add_f.add_ep_input_as_sink_for_ep_output("NESTED_OTQ", "", "IN2", "");
	nested_otq_ep.add_callback(cb);
	nested_otq_ep.set_parameter("OTQ_NAME", nested_query.c_str());


	std::vector<std::string> symbols;
	symbols.push_back("DEMO_L1::AAA");
	omd::RequestGroup request_group1;
	omd_RequestGroup_add_requests(request_group1, symbols, gQuery,
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201093000LL), "GMT"), 0),
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201230000LL), "GMT"), 0), 0);
	request_group1.process_requests(connection);

	{
		omd::TimeIntervalProperties tip;
		std::string otq_file_path = global_nested_otq_save_dir + "/saved_query_nested_otq_ep_test12.otq";
		omd::RequestGroup::QueryProperties query_properties;
		request_group1.save_to_file(otq_file_path.c_str(), "query_0", tip, query_properties, connection);

	}

	return 0;
}

void test_chain_to_graph_conversion(omd::Connection &connection)
{
	omd::OtqQuery otq_query("chain_queries.otq");
	bool convert_chain_queries_to_graph_flag=true;
	otq_query.parse(connection,convert_chain_queries_to_graph_flag);
	omd::RequestGroupsWithTIP request_groups_with_tip;
	MyCallbackObject callback("",false);
	omd_OtqQuery_extract_queries(otq_query,&request_groups_with_tip,callback);

	omd::RequestGroupsWithTIP::iterator it=request_groups_with_tip.begin();
	omd::RequestGroupsWithTIP::iterator end_it=request_groups_with_tip.end();
	for (;it!=end_it;++it)
	{
		omd::RequestGroup::Description const &description=it->get_description();
		if (it->is_chain_query()==true)
		{
			printf("ERROR: Chain query remains after conversion to graph.");
		}
		else
		{
			printf("Graph query %s\n",description.get_query_name());
			omd::RequestGroup &request_group=it->get_request_group();
			int num_requests=request_group.get_num_requests();
			printf ("num requests = %d\n",num_requests);
			request_group.process_requests(connection);			
		}
	}
}

void run_encrypted_otq_test(omd::Connection &connection)
{
	omd::OtqQuery otq_query("pass_encrypt.otq::NOPARAM");
	bool convert_chain_queries_to_graph_flag=true;
	otq_query.parse(connection,convert_chain_queries_to_graph_flag);
	omd::RequestGroupsWithTIP request_groups_with_tip;
	MyCallbackObject callback("",false);
	try
	{
		omd_OtqQuery_extract_queries(otq_query,&request_groups_with_tip,callback);
	}
	catch (std::exception &ex)
	{
		printf("Failed to extract queries from encrypted otqs: %s\n",ex.what());
	}
	MyCallbackObject cb("",false,false);
	omd::RequestGroup::process_otq_file(otq_query,cb,connection);
}

void test_nested_otq_ep(omd::Connection &connection)
{
	nested_otq_ep_test1(connection,"nested_otqs.otq::Graph_1",true);	
	nested_otq_ep_test2(connection,"nested_otqs.otq::Graph_2");
	nested_otq_ep_test3(connection,true);
	nested_otq_ep_test4(connection,true);
	
	
	nested_otq_ep_test5(connection);

	// programatically created graphs
	nested_otq_ep_test6(connection);
	nested_otq_ep_test7(connection);
	nested_otq_ep_test10(connection);
	
	// NESTED_OTQ as output node
	nested_otq_ep_test8(connection,"nested_otqs.otq::with_tick_type_1",true);
	nested_otq_ep_test9(connection,"nested_otqs.otq::with_tick_type_2","OUT1",true);
	nested_otq_ep_test9(connection,"nested_otqs.otq::with_tick_type_3","OUT1",true);
	nested_otq_ep_test9(connection,"nested_otqs.otq::with_tick_type_3","OUT2",true);
	nested_otq_ep_test9(connection,"nested_otqs.otq::with_tick_type_4","OUT1",true);
	nested_otq_ep_test9(connection,"nested_otqs.otq::with_tick_type_4","OUT2",true);

	// Same output_name different input_names conenction
	nested_otq_ep_test11(connection, "nested_otqs.otq::Graph_7");

	nested_otq_ep_test12(connection, "nested_otqs.otq::Graph_8");

	// OTQ_PLACEHOLDER
	nested_otq_ep_test1_otq_placeholder(connection, "nested_otqs.otq::Graph_1", true);
	nested_otq_ep_test2_otq_placeholder(connection, "nested_otqs.otq::Graph_2_1");
}

void test_special_query_properties(omd::Connection &connection)
{
	//omd::OtqQuery otq_query("special_properties_as_general_query_properties_helper.otq::max_cores_wrapped_1");
	std::unique_ptr<omd::OtqQuery> otq_query;
	otq_query.reset(new omd::OtqQuery("num_ticks.otq"));

	std::vector<std::string> symbols_for_max_concurrency;
	symbols_for_max_concurrency.push_back("FULL_DEMO_L1::AA");
	symbols_for_max_concurrency.push_back("FULL_DEMO_L1::A");
	symbols_for_max_concurrency.push_back("FULL_DEMO_L1::AAA");
	symbols_for_max_concurrency.push_back("FULL_DEMO_L1::C");
	symbols_for_max_concurrency.push_back("FULL_DEMO_L1::CSCO");
	symbols_for_max_concurrency.push_back("FULL_DEMO_L1::CVX");
	symbols_for_max_concurrency.push_back("FULL_DEMO_L1::GS");
	symbols_for_max_concurrency.push_back("FULL_DEMO_L1::IBM");
	symbols_for_max_concurrency.push_back("FULL_DEMO_L1::LEH");
	symbols_for_max_concurrency.push_back("FULL_DEMO_L1::MS");
	symbols_for_max_concurrency.push_back("FULL_DEMO_L1::MSFT");

	otq_query->set_symbols(symbols_for_max_concurrency);

	TickCountCallbackObject::ticks_per_thread_t ticks_per_thread;
	omd::OneTickUtil::Mutex per_thread_counter_mutex;
	omd::OT_int64 ticks_count_aggregated=0;

	TickCountCallbackObject cb(&ticks_count_aggregated, &ticks_per_thread, &per_thread_counter_mutex);

	omd::RequestGroup::QueryProperties query_properties_with_max_concurrency;
	query_properties_with_max_concurrency.set_property_value(omd::RequestGroup::QueryProperties::QUERY_PROPERTY_MAX_CONCURRENCY, "2");
	otq_query->add_query_properties(query_properties_with_max_concurrency);


	std::cout << "===================================" << std::endl;
	omd::RequestGroup::process_otq_file(*otq_query, cb, connection);


	{
		omd::OT_int64 sum = 0;
		TickCountCallbackObject::ticks_per_thread_t::const_iterator it = ticks_per_thread.begin();
		TickCountCallbackObject::ticks_per_thread_t::const_iterator it_end = ticks_per_thread.end();
		for (; it != it_end; ++it)
		{
			sum += it->second;
		}
		if (ticks_per_thread.size() <= 1)
		{
			throw omd::Exception("Per thread tick count do not match for MAX_CONCURRENCY query property test.");
		}
		if (sum != ticks_count_aggregated)
		{
			throw omd::Exception("Per thread tick count do not match for MAX_CONCURRENCY query property test.");
		}
		printf("special_query_properties_test: num_processing_threads = %d\n",(int)ticks_per_thread.size());
	}
	std::cout << "===================================" << std::endl;


	otq_query.reset(new omd::OtqQuery("num_ticks.otq"));
	std::vector<std::string> symbols_for_concurrent_db_processing;
	symbols_for_concurrent_db_processing.push_back("FULL_DEMO_L1::AA");
	symbols_for_concurrent_db_processing.push_back("TAQ::AA");
	otq_query->set_symbols(symbols_for_concurrent_db_processing);

	omd::RequestGroup::QueryProperties query_properties_concurrent_db_processing;
	query_properties_with_max_concurrency.set_property_value(omd::RequestGroup::QueryProperties::QUERY_PROPERTY_PROCESS_DBS_CONCURRENTLY, "TRUE");
	otq_query->add_query_properties(query_properties_with_max_concurrency);

	ticks_count_aggregated = 0;
	ticks_per_thread.clear();

	omd::RequestGroup::process_otq_file(*otq_query, cb, connection);
	{
		omd::OT_int64 sum = 0;
		TickCountCallbackObject::ticks_per_thread_t::const_iterator it = ticks_per_thread.begin();
		TickCountCallbackObject::ticks_per_thread_t::const_iterator it_end = ticks_per_thread.end();
		for (; it != it_end; ++it)
		{
			sum += it->second;
		}
		if (ticks_per_thread.size() <= 1)
		{
			throw omd::Exception("Per thread tick count do not match for PROCESS_DBS_CONCURRENTLY query property test.");
		}
		if (sum != ticks_count_aggregated)
		{
			throw omd::Exception("Per thread tick count do not match for PROCESS_DBS_CONCURRENTLY query property test.");
		}
		printf("special_query_properties_test: num_processing_threads = %d\n",(int)ticks_per_thread.size());
	}
	std::cout << "===================================" << std::endl;


	omd::RequestGroup request_group;

	omd::Graph graph;
	omd::EventProcessor &passthrough = graph.add_root("PASSTHROUGH");
	passthrough.bind_tick_type("TRD");
	omd::EventProcessor &last_tick = passthrough.add_sink("LAST_TICK");
	last_tick.set_parameter("BUCKET_INTERVAL_UNITS", "TICKS");
	last_tick.set_parameter("BUCKET_INTERVAL", "1000");
	last_tick.add_callback(MyCallbackObject("SECOND", false));


	omd_RequestGroup_add_requests(request_group, symbols_for_max_concurrency, graph,
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201093000LL), "GMT"), 0),
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201230000LL), "GMT"), 0), 0);


	const std::string otq_name = "special_query_properties";
	const std::string full_otq_path = std::string("memory/") + otq_name;
	request_group.save_to_memory(otq_name.c_str(), "Graph_1", omd::RequestGroup::TimeIntervalProperties(), query_properties_with_max_concurrency);

	ticks_count_aggregated = 0;
	ticks_per_thread.clear();
	{
		otq_query.reset(new omd::OtqQuery(full_otq_path.c_str()));
		otq_query->parse(connection);
		omd::RequestGroup::process_otq_file(*otq_query, cb, connection);

		omd::RequestGroupsWithTIP request_groups_with_tip;
		omd::EventProcessor::EmptyOutputCallback empty_callback;
		omd_OtqQuery_extract_queries(*otq_query,&request_groups_with_tip, empty_callback);
		omd::QueryConcurrency const &query_concurrency = request_groups_with_tip.front().get_request_group().get_query_concurrency();
		int max_concurrency = query_concurrency.get_max_concurrency();
		if (max_concurrency != 2)
		{
			throw omd::Exception("Unexpected MAX_CONCURRENCY value after save/load.");
		}
	}
	{
		omd::OT_int64 sum = 0;
		TickCountCallbackObject::ticks_per_thread_t::const_iterator it = ticks_per_thread.begin();
		TickCountCallbackObject::ticks_per_thread_t::const_iterator it_end = ticks_per_thread.end();
		for (; it != it_end; ++it)
		{
			sum += it->second;
		}
		if (ticks_per_thread.size() <= 1)
		{
			throw omd::Exception("Per thread tick count do not match for MAX_CONCURRENCY query property test.");
		}
		if (sum != ticks_count_aggregated)
		{
			throw omd::Exception("Per thread tick count do not match for MAX_CONCURRENCY query property test.");
		}
		printf("special_query_properties_test: num_processing_threads = %d\n",(int)ticks_per_thread.size());
	}
	std::cout << "===================================" << std::endl;
}


int otq_as_ep_test1(omd::Connection &connection)
{
	//simple test
	omd::Graph gQuery;
	MyCallbackObject cb1("", false);
	MyCallbackObject cb2("", false);

	omd::EventProcessor &pt_ep = gQuery.add_root("PASSTHROUGH", cb1);
	omd::EventProcessor &otq_as_ep = pt_ep.add_ep_output_as_source("OTQ::multiple_outputs", "ADD");
	omd::EventProcessor &add_fields_ep = otq_as_ep.add_sink_for_ep_output("ADD_FIELDS", "WHERE_C@IF");
	add_fields_ep.add_callback(cb2);
	add_fields_ep.set_parameter("FIELDS", "NEW_TEST_FIELD1=\"--test field value--\"");

	pt_ep.bind_tick_type("TRD");
	add_fields_ep.bind_tick_type("TRD");

	std::vector<std::string> symbols;
	symbols.push_back("DEMO_L1::AAA");
	omd::RequestGroup request_group;
	omd_RequestGroup_add_requests(request_group, symbols, gQuery,
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201093000LL), "GMT"), 0),
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201230000LL), "GMT"), 0), 0);
	request_group.process_requests(connection);

	omd::TimeIntervalProperties tip;
	omd::RequestGroup::QueryProperties const query_properties;
	std::string const otq_file_path = global_otq_as_ep_save_dir + "/otq_as_ep_save_test_1.otq";
	request_group.save_to_file(otq_file_path.c_str(), "Graph_1", tip, query_properties, connection);
	

	return 0;
}

int otq_as_ep_test2(omd::Connection &connection)
{
	//empty result
	omd::Graph gQuery;
	MyCallbackObject cb("", false);

	omd::EventProcessor &pt_ep = gQuery.add_root("PASSTHROUGH", cb);
	omd::EventProcessor &otq_as_ep = pt_ep.add_ep_output_as_source("OTQ::multiple_outputs.otq", "WHERE_C@ELSE");
	pt_ep.bind_tick_type("TRD");

	std::vector<std::string> symbols;
	symbols.push_back("DEMO_L1::AAA");
	omd::RequestGroup request_group;
	omd_RequestGroup_add_requests(request_group, symbols, gQuery,
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201093000LL), "GMT"), 0),
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201230000LL), "GMT"), 0), 0);
	request_group.process_requests(connection);
	return 0;
}

int otq_as_ep_test3(omd::Connection &connection)
{
	//empty result
	omd::Graph gQuery;
	MyCallbackObject cb("", false);

	omd::EventProcessor &otq_as_ep = gQuery.add_root("OTQ::multiple_inputs::Graph_1", cb);
	
	omd::EventProcessor &add_field = otq_as_ep.add_source_for_ep_input("ADD_FIELD", "D");
	add_field.set_parameter("FIELD", "A");
	add_field.set_parameter("VALUE", "1");
	omd::EventProcessor &pt_ep = otq_as_ep.add_source_for_ep_input("PASSTHROUGH", "B");
	pt_ep.set_parameter("FIELDS", "PRICE");
	pt_ep.set_parameter("DROP_FIELDS", "true");
	otq_as_ep.bind_tick_type("TRD");
	
	std::vector<std::string> symbols;
	symbols.push_back("DEMO_L1::AAA");
	omd::RequestGroup request_group;
	omd_RequestGroup_add_requests(request_group, symbols, gQuery,
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201093000LL), "GMT"), 0),
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201230000LL), "GMT"), 0), 0);
	request_group.process_requests(connection);
	return 0;
}

int otq_as_ep_test4(omd::Connection &connection)
{
	//empty result
	omd::Graph gQuery;
	MyCallbackObject cb("", false);
	omd::EventProcessor::EmptyOutputCallback empty_cb;
	omd::EventProcessor &add_field = gQuery.add_root("ADD_FIELD", empty_cb);
	add_field.set_parameter("FIELD", "A");
	add_field.set_parameter("VALUE", "1");
	omd::EventProcessor &otq_as_ep = add_field.add_ep_input_as_sink("HANDLE_OTQ_AS_EP", "D");

	otq_as_ep.set_parameter("OTQ_FILE_PATH", "multiple_inputs.otq");
	otq_as_ep.add_callback(cb);
	omd::EventProcessor &pt_ep = otq_as_ep.add_ep_output_as_source_for_ep_input("PASSTHROUGH", "B", "");
	pt_ep.set_parameter("FIELDS", "PRICE");
	pt_ep.set_parameter("DROP_FIELDS", "true");
	otq_as_ep.bind_tick_type("TRD");

	std::vector<std::string> symbols;
	symbols.push_back("DEMO_L1::AAA");
	omd::RequestGroup request_group;
	omd_RequestGroup_add_requests(request_group, symbols, gQuery,
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201093000LL), "GMT"), 0),
		omd::timeval_t(omd::YYYYMMDDhhmmss_to_gmt_seconds(omd::OT_int64(20031201230000LL), "GMT"), 0), 0);
	request_group.process_requests(connection);
	return 0;
}

static void test_otq_as_ep(const char * context_name)
{
	omd::Connection connection;
	connection.connect(context_name, global_otq_as_ep_username.c_str());
	otq_as_ep_test1(connection);
	otq_as_ep_test2(connection);
	otq_as_ep_test3(connection);
	otq_as_ep_test4(connection);
}

struct nameq_queue_tick_struct_t
{
	char symbol_name[256];
	char action[2];
	omd::OT_int64 seq_num;
	double double_field;
	nameq_queue_tick_struct_t(void):seq_num(0)
	{
		this->symbol_name[0]='\0';
		this->action[0]='\0';
	}
	void set_symbol_name(char const *symbol_name_param)
	{
		strncpy(this->symbol_name,symbol_name_param,sizeof(this->symbol_name));
	}
};
void test_named_queues_real(omd::Connection &connection,bool default_queue_size_flag)
{
	class NamedQueueThreadRunnable : public omd::OneTickUtil::Runnable
	{
		public:
		NamedQueueThreadRunnable(omd::Connection &connection_param,std::string const &named_queue_name_param):named_queue_name(named_queue_name_param),connection(connection_param)
		{
		}
		virtual ~NamedQueueThreadRunnable(void)
		{
		}
		private:
		virtual Runnable *replicate(void)
		{
			return new NamedQueueThreadRunnable(this->connection,this->named_queue_name);
		}

		virtual void destroy(void)
		{
			delete this;
		}

		virtual void *run(void)
		{
			std::string const tick_type("XYZ");

			bool skip_timestamps_in_output_flag=true;
			MyCallbackObject callback("",false,skip_timestamps_in_output_flag);
			std::string reader_query_symbol_name(std::string("LOCAL::"));
			omd::Graph reader_query_graph;
			omd::EventProcessor &continous_tick_insertor_processor=reader_query_graph.add_root("NAMED_QUEUE_READER",callback);
			continous_tick_insertor_processor.set_parameter("QUEUE_NAME",named_queue_name.c_str());
			continous_tick_insertor_processor.bind_tick_type(tick_type.c_str());


			omd::timeval_t reader_query_end_time;
			get_current_time(&reader_query_end_time);
			struct tm time_info;
			omd::gmt_seconds_to_tm(reader_query_end_time.tv_sec,"GMT",time_info);
			omd::timeval_t reader_query_start_time=omd::timeval_t::create_special_time((time_info.tm_year+1900)*10000+(time_info.tm_mon+1)*100+time_info.tm_mday,omd::timeval_t::TIME_NOW);
			reader_query_end_time.tv_sec+=6;//query will run till 6 seconds from now
			omd::RequestGroup reader_query_request_group;
			reader_query_request_group.add_request(reader_query_graph,reader_query_start_time,reader_query_end_time);
			omd_Request_set_symbol_specs(reader_query_request_group.get_request(0),std::vector<omd::SymbolSpec>(1,omd::SymbolSpec(reader_query_symbol_name.c_str())));
			omd::TimeIntervalProperties reader_query_tip;
			reader_query_tip.set_running_query_flag(true);

			reader_query_request_group.process_requests(this->connection,reader_query_tip);
			return NULL;
		}
		private:
		std::string named_queue_name;
		omd::Connection &connection;
	};
	bool skip_timestamps_in_output_flag=true;
	MyCallbackObject callback("",false,skip_timestamps_in_output_flag);
	std::string const named_queue_name("TEST_QUEUE_1_");
	std::string const tick_type("XYZ");

	NamedQueueThreadRunnable named_queue_thread_runnable(connection,named_queue_name);
	omd::OneTickUtil::Thread thread(named_queue_thread_runnable);
	thread.run();

	std::unique_ptr<omd::NamedQueue> named_queue;
	if (default_queue_size_flag==true)
	{
		named_queue=std::unique_ptr<omd::NamedQueue>(new omd::NamedQueue(named_queue_name.c_str(),60));
	}
	else
	{
		int time_out_secs=5;
		int queue_size=8;//set small queue size, to test full queues
		named_queue=std::unique_ptr<omd::NamedQueue>(new omd::NamedQueue(named_queue_name.c_str(),time_out_secs,queue_size));
	}
	omd::CEPInput &cep_input=named_queue->get_input();

	omd::TickDescriptorForStruct<nameq_queue_tick_struct_t> symbol_tick_struct_tick_descriptor("symbol_tick", false);
	TICK_DESCRIPTOR_ADD_FIELD(symbol_tick_struct_tick_descriptor,symbol_name);
	TICK_DESCRIPTOR_ADD_FIELD(symbol_tick_struct_tick_descriptor,action);
	TICK_DESCRIPTOR_ADD_FIELD(symbol_tick_struct_tick_descriptor,seq_num);
	TICK_DESCRIPTOR_ADD_FIELD(symbol_tick_struct_tick_descriptor,double_field);

	omd::CEPInput::TickDescriptorHandle tick_descriptor_handle=named_queue->get_input().submit_tick_descriptor(symbol_tick_struct_tick_descriptor,sizeof(nameq_queue_tick_struct_t));
	omd::Closure* closure=NULL;
	named_queue->get_input().propagate_tick_descriptor("named_queue_tick",tick_descriptor_handle,closure);
	nameq_queue_tick_struct_t named_queue_tick;
	named_queue_tick.action[0]='A';
	named_queue_tick.action[1]='\0';
	named_queue_tick.set_symbol_name("DUMMY_VALUE_FOR_SYMBOL_NAME");
	named_queue_tick.seq_num=1000;
	named_queue_tick.double_field=0.0;
	for (int i=0;i<3;++i)
	{
		for (int j=0;j<14;++j)
		{
			omd::timeval_t tick_timestamp;
			get_current_time(&tick_timestamp);
			++named_queue_tick.seq_num;
			named_queue_tick.double_field+=0.1;
			cep_input.submit_tick("named_queue_tick",tick_descriptor_handle,tick_timestamp,reinterpret_cast<char const *>(&named_queue_tick),sizeof(named_queue_tick));
		}
		sleep_milli(100);
	}

	void *tmp_val;
	thread.timed_join(30000000,&tmp_val);
}

void test_symbol_tick_collections_for_remote_named_queues_1(omd::Connection &connection)
{
	printf("test_symbol_tick_collections_for_remote_named_queues_1\n");
	std::string const remote_named_queue("Q1");
	omd::OtqQuery otq_query_1st_stage("remote_named_queue_test.otq::populate_collections_1");
	omd::SymbolTickCollectionsForRemoteNamedQueues symbol_tick_collections;

	omd::EventProcessor::EmptyOutputCallback empty_callback;

	otq_query_1st_stage.set_output_symbol_tick_collections_for_remote_named_queues(&symbol_tick_collections,remote_named_queue.c_str(),"");
	omd::RequestGroup::process_otq_file(otq_query_1st_stage,empty_callback,connection);

	//Transform ticks
	omd::TickCollection *tick_collection_for_symbol=symbol_tick_collections.get_symbol_tick_collection(remote_named_queue.c_str())->get_tick_collection_for_symbol("FULL_DEMO_L1::AAA");
	omd::TickCollection::iterator tick_it=tick_collection_for_symbol->begin();
	for (int i=0;tick_it!=tick_collection_for_symbol->end();++tick_it,++i)
	{
		omd::TickCollection::CollectionTick collection_tick(*tick_it);
		collection_tick.set_value("DUMMY_FIELD",i+1000);
	}

	bool skip_timestamps_in_output_flag=false;
	MyCallbackObject callback("",false,skip_timestamps_in_output_flag);
	omd::OtqQuery otq_query_2nd_stage("remote_named_queue_test.otq::remote_named_queues_1");
	otq_query_2nd_stage.set_input_symbol_tick_collections_for_remote_named_queues(&symbol_tick_collections);
	omd::RequestGroup::process_otq_file(otq_query_2nd_stage,callback,connection);
}
void test_symbol_tick_collections_for_remote_named_queues_2(omd::Connection &connection)
{
	printf("test_symbol_tick_collections_for_remote_named_queues_2\n");
	std::string const remote_named_queue_1("Q1");
	std::string const remote_named_queue_2("Q2");
	omd::OtqQuery otq_query_1st_stage("remote_named_queue_test.otq::populate_collections_2");
	omd::SymbolTickCollectionsForRemoteNamedQueues symbol_tick_collections;


	omd::EventProcessor::EmptyOutputCallback empty_callback;

	omd::RequestGroup::otq_parameters_t otq_parameters;
	otq_parameters.set_parameter_value("Q_ID","1");
	omd_OtqQuery_set_otq_parameters(otq_query_1st_stage,otq_parameters);
	otq_query_1st_stage.set_output_symbol_tick_collections_for_remote_named_queues(&symbol_tick_collections,remote_named_queue_1.c_str(),"");
	omd::RequestGroup::process_otq_file(otq_query_1st_stage,empty_callback,connection);

	otq_parameters.set_parameter_value("Q_ID","2");
	omd_OtqQuery_set_otq_parameters(otq_query_1st_stage,otq_parameters);
	otq_query_1st_stage.set_output_symbol_tick_collections_for_remote_named_queues(&symbol_tick_collections,remote_named_queue_2.c_str(),"");
	omd::RequestGroup::process_otq_file(otq_query_1st_stage,empty_callback,connection);

	bool skip_timestamps_in_output_flag=false;
	MyCallbackObject callback("",false,skip_timestamps_in_output_flag);
	omd::OtqQuery otq_query_2nd_stage("remote_named_queue_test.otq::remote_named_queues_2");
	otq_query_2nd_stage.set_input_symbol_tick_collections_for_remote_named_queues(&symbol_tick_collections);
	omd::RequestGroup::process_otq_file(otq_query_2nd_stage,callback,connection);
}
void test_symbol_tick_collections_for_remote_named_queues_3(omd::Connection &connection)
{
	printf("test_symbol_tick_collections_for_remote_named_queues_3\n");
	std::string const remote_named_queue("Q1");
	omd::OtqQuery otq_query_1st_stage("remote_named_queue_test.otq::populate_collections_3");
	omd::SymbolTickCollectionsForRemoteNamedQueues symbol_tick_collections;

	omd::EventProcessor::EmptyOutputCallback empty_callback;

	otq_query_1st_stage.set_output_symbol_tick_collections_for_remote_named_queues(&symbol_tick_collections,remote_named_queue.c_str(),"SYMBOL_NAME");
	omd::RequestGroup::process_otq_file(otq_query_1st_stage,empty_callback,connection);

	bool skip_timestamps_in_output_flag=false;
	MyCallbackObject callback("",false,skip_timestamps_in_output_flag);
	omd::OtqQuery otq_query_2nd_stage("remote_named_queue_test.otq::remote_named_queues_3");
	otq_query_2nd_stage.set_input_symbol_tick_collections_for_remote_named_queues(&symbol_tick_collections);
	omd::RequestGroup::process_otq_file(otq_query_2nd_stage,callback,connection);
}

#ifndef _UNIX_FLAVOR_SunOS
void test_per_tick_script_query(omd::Connection &connection)
{
	std::string const &otq_query_name=global_otq_query_names;

	if (otq_query_name.empty()==true || strchr(global_otq_query_names.c_str(),',')!=NULL)
	{
		throw omd::Exception("-otq_query_names paramter should specify exactly one query for per tick script query test case.");
	}
	omd::OtqQuery otq_query(otq_query_name.c_str());
	bool convert_chain_queries_to_graph_flag=false;
	otq_query.parse(connection,convert_chain_queries_to_graph_flag);
	MyCallbackObject my_callback_object("per_tick_script_otq_query",false);


	omd::RequestGroup::process_otq_file(otq_query,my_callback_object,connection);


	omd::RequestGroupsWithTIP request_groups_with_tip;
	omd_OtqQuery_extract_queries(otq_query,&request_groups_with_tip,my_callback_object);
	omd::RequestGroupsWithTIP::const_iterator it=request_groups_with_tip.begin();

	std::string script("long L = 1; string A = \"abc\"; string UD_PROPERTIES=GET_QUERY_PROPERTY(\"USER_DEFINED_PROPERTIES\"); string DISABLE_INITIALIZATION_QUERY_FLAG=GET_QUERY_PROPERTY(\"DISABLE_INITIALIZATION_QUERY_FLAG\");");
	omd::Request req=it->get_request_group().get_request(0);
	omd::PerTickScriptQuery per_tick_script_query(script.c_str(),req.get_start_time(),req.get_end_time(),"TRD");
	omd::QueryCancellationHandle *query_cancellation_handle=omd::QueryCancellationHandle::create_instance();
	omd::OT_vector<omd::SymbolSpec> new_symbol_specs;
	int num_symbol_specs=req.get_number_of_symbol_specs();
	for (int i=0;i<num_symbol_specs;++i)
	{
		new_symbol_specs.push_back(req.get_symbol_spec(i));
	}
	omd::RequestGroup::process_per_tick_script_query(per_tick_script_query,new_symbol_specs,my_callback_object,connection,*query_cancellation_handle,it->get_time_interval_properties(),it->get_query_properties());
	omd::QueryCancellationHandle::destroy_instance(query_cancellation_handle);
}
#endif

void test_named_queues(omd::Connection &connection)
{
	test_named_queues_real(connection,true);//with default queue size
	test_named_queues_real(connection,false);//with small queue size
}
void process_request_directly(omd::Connection &connection,char const *otq_query_name,omd::RequestGroup::TimeIntervalProperties const &time_interval_properties,omd::RequestPoolProcessor::RequestParameters const &request_parameters,omd::EventProcessor::OutputCallback &callback_object)
{
	omd::OtqQuery otq_query(otq_query_name);
	std::vector<omd::SymbolSpec> symbol_specs;
	symbol_specs.push_back(	request_parameters.get_symbol_spec());
	omd::timeval_t start_time=request_parameters.get_start_time();
	omd::timeval_t end_time=request_parameters.get_end_time();
	omd_OtqQuery_set_otq_parameters(otq_query,request_parameters.get_otq_parameters());
	omd_OtqQuery_set_symbol_specs(otq_query,symbol_specs);
	otq_query.set_start_time(start_time);
	otq_query.set_end_time(end_time);
	otq_query.set_apply_times_daily_flag(time_interval_properties.get_apply_times_daily_flag(),time_interval_properties.get_timezone());
	omd::RequestGroup::process_otq_file(otq_query,callback_object,connection);
}
void extract_otq_query_parameters_from_string(char const *buffer_start,char const *buffer_end,omd::RequestGroup::otq_parameters_t *otq_parameters)
{
	otq_parameters->clear();
	std::string name;
	std::string value;
	char const *current_ptr=buffer_start;
	char const *comma_ptr;
	if (buffer_end<=buffer_start)
	{
		return;
	}
	
	while (1)
	{
		char const *equal_ptr=strchr(current_ptr,'=');
		if (equal_ptr==NULL || equal_ptr > buffer_end)
		{
			std::string msg=std::string("Unexpected format of otq query parameters:") +buffer_start;
			throw std::runtime_error(msg.c_str());
		}
		else
		{
			name=std::string(current_ptr,equal_ptr-current_ptr);
		}
		current_ptr=equal_ptr+1;
		comma_ptr=strchr(current_ptr,',');
		if (comma_ptr==NULL || comma_ptr > buffer_end)
		{
			value=std::string(current_ptr,buffer_end-current_ptr+1);
		}
		else
		{
			value=std::string(current_ptr,comma_ptr-current_ptr);
			current_ptr=comma_ptr+1;
		}
		otq_parameters->set_parameter_value(name.c_str(),value.c_str());
		if (comma_ptr==NULL || comma_ptr > buffer_end)
		{
			break;
		}
	}
	
}
void run_network_packet_analyzer_api_test(network_packet_analyzer_api_test_params_t const &params)
{
	// 1. count number of packets sent in each direction with handy adapter classes
	NetworkPacketsCallback::per_connection_direction_info_t per_connection_direction_info;

	if (params.packets_type == TCP)
	{
		NetworkPacketsCallback packet_analyzer_callback(per_connection_direction_info);
		omd::Networking::TcpPacketAnalyzer packet_analyzer(params.input_format, &packet_analyzer_callback);
		packet_analyzer.process_file(params.input_file.c_str());
	}
	else
	{
		NetworkPacketsCallback packet_analyzer_callback(per_connection_direction_info);
		omd::Networking::UdpPacketAnalyzer packet_analyzer(params.input_format, &packet_analyzer_callback);
		packet_analyzer.process_file(params.input_file.c_str());
	}

	NetworkPacketsCallback::per_connection_direction_info_t::const_iterator it = per_connection_direction_info.begin();
	NetworkPacketsCallback::per_connection_direction_info_t::const_iterator end_it = per_connection_direction_info.end();
	for (; it != end_it; ++it)
	{
		std::cout << "Packets for: " << it->first << ": " << it->second << std::endl;
	}

	// 2. count number of e.g. udp packets sent in each direction with base packet parser class
	if (params.packets_type == UDP)
	{

		std::cout << "Using network packet parser directly." << std::endl;

		per_connection_direction_info.clear();
		NetworkPacketsCallback packet_analyzer_callback(per_connection_direction_info);

		omd::Networking::NetworkPacketParser basic_packet_parser(params.input_format, omd::Networking::NetworkPacketParser::PAYLOAD_LEVEL_UDP, &packet_analyzer_callback);
		basic_packet_parser.process_file(params.input_file.c_str());

		NetworkPacketsCallback::per_connection_direction_info_t::const_iterator it = per_connection_direction_info.begin();
		NetworkPacketsCallback::per_connection_direction_info_t::const_iterator end_it = per_connection_direction_info.end();
		for (; it != end_it; ++it)
		{
			std::cout << "Packets for: " << it->first << ": " << it->second << std::endl;
		}
	}
}
void run_yyyymmddhhmmss_to_timeval_test(void)
{
	const omd::timeval_t etalon_timeval(1505828495, 0);

	std::vector< std::string > timezones;
	timezones.reserve(3);
	timezones.push_back("GMT");
	timezones.push_back("Europe/Paris");
	timezones.push_back("Asia/Yerevan");

	for (int i = 0; i < timezones.size(); ++i)
	{
		const char *timezone = timezones[i].c_str();
		const omd::OT_int64 YYYYMMDDhhmmss = omd::gmt_seconds_to_YYYYMMDDhhmmss(etalon_timeval.tv_sec, timezone);
		const omd::OT_int32 YYYYMMDD = YYYYMMDDhhmmss / 1000000;
		const omd::OT_int32 YYYY = YYYYMMDD / 10000;
		const omd::OT_int32 MM = YYYYMMDD / 100 % 100;
		const omd::OT_int32 DD = YYYYMMDD % 100;
		const omd::OT_int32 hhmmss = YYYYMMDDhhmmss % 1000000;
		const omd::OT_int32 hh = hhmmss / 10000;
		const omd::OT_int32 mm = hhmmss / 100 % 100;
		const omd::OT_int32 ss = hhmmss % 100;

		const omd::timeval_t test_timeval1 = omd::YYYYMMDDhhmmss_to_timeval(YYYYMMDDhhmmss, timezone);
		const omd::timeval_t test_timeval2 = omd::YYYYMMDDhhmmss_to_timeval(YYYY, MM, DD, hh, mm, ss, timezone);
		if (test_timeval1 != etalon_timeval || test_timeval2 != etalon_timeval)
		{
			throw omd::Exception("Incorrect timeval returned by YYYYMMDDhhmmss_to_timeval.");
		}
	}
}
void run_request_group_save_to_memory_test(void)
{
	omd::RequestGroup request_group;
	const omd::timeval_t st = omd::YYYYMMDDhhmmss_to_timeval(20010201000101LL, "GMT");
	const omd::timeval_t et = omd::YYYYMMDDhhmmss_to_timeval(20170201000101LL, "GMT");
	
	omd::Graph graph;
	omd::EventProcessor &passthrough = graph.add_root("PASSTHROUGH");
	passthrough.bind_tick_type("TRD");
	omd::EventProcessor &last_tick = passthrough.add_sink("LAST_TICK");
	last_tick.set_parameter("BUCKET_INTERVAL_UNITS", "TICKS");
	last_tick.set_parameter("BUCKET_INTERVAL", "1000");
	last_tick.add_callback(MyCallbackObject("SECOND", false));
	
	request_group.add_request("FULL_DEMO_L1::A", graph, st, et);
	request_group.add_request("FULL_DEMO_L1::AA", graph, st, et);

	omd::OT_vector<omd::OT_string> query_names;
	query_names.push_back("FIRST");
	query_names.push_back("SECOND");

	omd::Connection connection;
	connection.connect("DEFAULT");

	const std::string otq_name = "MEMORY_CACHE_TEST";
	const std::string full_otq_path = std::string("memory/") + otq_name;
	request_group.save_to_memory(otq_name.c_str(), query_names);

	MyCallbackObject my_callback("FINAL", false);
	{
		omd::OtqQuery otq_query(full_otq_path.c_str());
		otq_query.parse(connection);
		omd::RequestGroup::process_otq_file(otq_query, my_callback, connection);
	}
	std::cout << "Removing otq from memory" << std::endl;
	omd::RequestGroup::remove_from_memory(otq_name.c_str());
	try
	{
		omd::OtqQuery otq_query(full_otq_path.c_str());
		otq_query.parse(connection);
		omd::RequestGroup::process_otq_file(otq_query, my_callback, connection);
	}
	catch (std::exception const &ex)
	{
		std::cout << ex.what() << std::endl;
	}
}
void run_otq_query_ep_with_save_to_memory_test(void)
{	
	omd::Graph graph_of_inner_query;

	MyCallbackObject callback_object_inner("callback_object_inner", false);

	omd::EventProcessor &average_ep = graph_of_inner_query.add_root("AVERAGE", callback_object_inner);
	average_ep.set_parameter("BUCKET_INTERVAL", "400");
	average_ep.set_parameter("INPUT_FIELD_NAME", "ASK_PRICE");
	average_ep.bind_tick_type("QTE");

	omd::timeval_t st = omd::YYYYMMDDhhmmss_to_timeval(20060601140000LL, "GMT");
	omd::timeval_t et = omd::YYYYMMDDhhmmss_to_timeval(20060601160000LL, "GMT");

	omd::RequestGroup request_group_inner;
	request_group_inner.add_request("FULL_DEMO_L1::AA", graph_of_inner_query, st, et);

	const std::string otq_name = "inner_query.otq";
	const std::string full_otq_path = std::string("memory/") + otq_name;
	request_group_inner.save_to_memory(otq_name.c_str(), "FIRST");

	omd::Graph graph_of_host_query;
	
	MyCallbackObject callback_object_host("callback_object_host", false);

	omd::EventProcessor &otq_query_ep = graph_of_host_query.add_root("OTQ_QUERY", callback_object_host);
	otq_query_ep.set_parameter("OTQ_FILE_PATH", full_otq_path.c_str());
	otq_query_ep.set_parameter("START_DATE", "20060601");
	otq_query_ep.set_parameter("START_TIME", "140000000");
	otq_query_ep.set_parameter("END_DATE", "20060601");
	otq_query_ep.set_parameter("END_TIME", "160000000");
	otq_query_ep.set_parameter("TIMEZONE", "GMT");
	otq_query_ep.bind_tick_type("QTE");

	omd::RequestGroup request_group_host;
	request_group_host.add_request("FULL_DEMO_L1::A", graph_of_host_query, st, et);

	omd::Connection connection;
	connection.connect("DEFAULT");

	try
	{
		request_group_host.process_requests(connection);
	}
	catch (std::exception const &ex)
	{
		std::cout << ex.what() << std::endl;
	}

	request_group_inner.remove_from_memory(otq_name.c_str());
}
void run_code_ep_via_api_test(code_ep_via_api_test_params_t const &params, const char *context_name)
{
	omd::Connection connection;
	connection.connect(context_name);

	MyCallbackObject callback("code_ep_callback", false);
	omd::Graph graph;

	std::ifstream in(params.source_file_path.c_str());
	std::string code = static_cast<std::stringstream const&>(std::stringstream() << in.rdbuf()).str();

	omd::EventProcessor &code_ep = graph.add_root("CODE", callback);
	code_ep.set_parameter("LANGUAGE", params.language.c_str());
	code_ep.set_parameter("UDF_TYPE", params.udf_type.c_str());
	code_ep.set_parameter("CODE_ENTRY_METHOD", params.code_entry_method.c_str());
	code_ep.set_parameter("CODE", code.c_str());
	code_ep.set_parameter("CODE_NAME", params.code_name.c_str());
	if (!params.code_parameters.empty())
	{
		code_ep.set_parameter("CODE_PARAMETERS", params.code_parameters.c_str());
	}
	if (!params.support_multiple_sources.empty())
	{
		code_ep.set_parameter("SUPPORTS_MULTIPLE_SOURCES", params.support_multiple_sources.c_str());
	}
	if (!params.remove_gen_code_when_done.empty())
	{
		code_ep.set_parameter("REMOVE_GEN_CODE_WHEN_DONE", params.remove_gen_code_when_done.c_str());
	}
	if (!params.code_hash.empty())
	{
		code_ep.set_parameter("CODE_HASH", params.code_hash.c_str());
	}
	code_ep.bind_tick_type(params.tick_type.c_str());

	omd::timeval_t st = omd::YYYYMMDDhhmmss_to_timeval(20031201000000LL, "GMT");
	omd::timeval_t end = omd::YYYYMMDDhhmmss_to_timeval(20031201143036LL, "GMT");

	omd::RequestGroup request_group;

	std::vector<std::string> symbols;
	symbols.push_back("DEMO_L1::A");
	symbols.push_back("DEMO_L1::AA");
	int symbol_date = 0;
	request_group.add_requests(symbols, graph, st, end, symbol_date);
	request_group.process_requests(connection);
}
void run_otq_query_time_expressions_test(otq_query_time_expressions_test_params_t const &params, const char *context_name)
{
	omd::Connection connection;
	connection.connect(context_name);

	MyCallbackObject callback("time_expressions_callback", false);

	if (!params.start_expression.empty() && !params.end_expression.empty())
	{
		omd::OtqQuery otq_query(params.otq_query.c_str());

		otq_query.set_start_time_expression(params.start_expression.c_str());
		otq_query.set_end_time_expression(params.end_expression.c_str());

		omd::RequestGroup::process_otq_file(otq_query, callback, connection);
	}

	if (!params.start_expression.empty() && !params.end_time.empty())
	{
		omd::OtqQuery otq_query(params.otq_query.c_str());

		otq_query.set_start_time_expression(params.start_expression.c_str());
		
		omd::timeval_t end_time(0, 0);
		end_time.tv_sec = omd::YYYYMMDDhhmmss_to_gmt_seconds(atoll(params.end_time.c_str()), "GMT");

		otq_query.set_end_time(end_time);

		omd::RequestGroup::process_otq_file(otq_query, callback, connection);
	}

	if (!params.start_time.empty() && !params.end_expression.empty())
	{
		omd::OtqQuery otq_query(params.otq_query.c_str());

		omd::timeval_t start_time(0, 0);
		start_time.tv_sec = omd::YYYYMMDDhhmmss_to_gmt_seconds(atoll(params.start_time.c_str()), "GMT");

		otq_query.set_start_time(start_time);

		otq_query.set_end_time_expression(params.end_expression.c_str());

		omd::RequestGroup::process_otq_file(otq_query, callback, connection);
	}

}
void run_in_memory_py_files_test(in_memory_py_files_test_params_t const &params, const char *context_name)
{
	omd::Connection connection;
	connection.connect(context_name);
	// run the test for python query file
	// the test was done for file /tick/qatests/central/otqs/
	omd::OneTickLib *one_tick_lib_ptr = omd::OneTickLib::get_this_ptr();
	int num_in_memory_files = 0;
	omd::EventProcessor::EmptyOutputCallback callback;

	// Test case 1. Disabling the automatic cleanup of in-memory files
	{
		num_in_memory_files = omd::OtqQuery::get_in_memory_query_files_count();
		std::cout << "-----Disabled cleanup-----\nThe number of files in memory before running the query: " << num_in_memory_files << '\n';
		omd::OtqQuery otq_query(params.otq_query.c_str());
		otq_query.disable_cleanup_of_in_memory_python_files();
		otq_query.parse(connection, false);
		omd::RequestGroup::process_otq_file(otq_query, callback, connection);
		num_in_memory_files = omd::OtqQuery::get_in_memory_query_files_count();
		std::cout << "The number of files in memory after running the query: " << num_in_memory_files << "\n----------------\n";
	}

	// Test case 2. Manually cleaning up in-memory files
	{
		num_in_memory_files = omd::OtqQuery::get_in_memory_query_files_count();
		std::cout << "-----Manual cleanup-----\nThe number of files in memory before running the query: " << num_in_memory_files << '\n';
		omd::OtqQuery otq_query(params.otq_query.c_str());
		otq_query.parse(connection, false);
		omd::RequestGroup::process_otq_file(otq_query, callback, connection);
		otq_query.cleanup_in_memory_python_query_files();
		num_in_memory_files = omd::OtqQuery::get_in_memory_query_files_count();
		std::cout << "The number of files in memory after running the query and cleaning up: " << num_in_memory_files << "\n----------------\n";
	}

	// Test case 3. Automatically cleaning up in-memory files
	{
		num_in_memory_files = omd::OtqQuery::get_in_memory_query_files_count();
		std::cout << "-----Automatic cleanup-----\nThe number of files in memory before running the query: " << num_in_memory_files << '\n';
		{
			omd::OtqQuery otq_query(params.otq_query.c_str());
			otq_query.parse(connection, false);
			omd::RequestGroup::process_otq_file(otq_query, callback, connection);
			// in-memory files will be destroyed when otq_query object is destroyed
		}
		num_in_memory_files = omd::OtqQuery::get_in_memory_query_files_count();
		std::cout << "The number of files in memory after running the query: " << num_in_memory_files << "\n----------------\n";
	}
}
void run_db_index_info_test(const char *context, const char *db_name)
{
	omd::DbInfo::index_infos_t index_infos;
	omd::DbInfo::get_index_dbs(context, db_name, &index_infos);

	omd::DbInfo::index_infos_t::iterator it = index_infos.begin();
	omd::DbInfo::index_infos_t::iterator end_it = index_infos.end();
	for (; it != end_it; ++it)
	{
		size_t size = 0;
		std::cout << "ID " << it->get_id(&size) << " ";

		std::cout << "FIELD_NAMES" << " ";
		omd::OT_list<omd::OT_string>::const_iterator l_it = it->get_field_names()->begin();
		omd::OT_list<omd::OT_string>::const_iterator l_end_it = it->get_field_names()->end();
		for (; l_it != l_end_it; ++l_it)
		{
			std::cout << l_it->c_str() << " ";
		}

		std::cout << "TICK_TYPES" << " ";
		l_it = it->get_tick_types()->begin();
		l_end_it = it->get_tick_types()->end();
		for (; l_it != l_end_it; ++l_it)
		{
			std::cout << l_it->c_str() << " ";
		}

		std::cout << "IGNORE_SYMBOLS_WITH_MISSING_FIELDS" << " " << it->get_ignore_symbols_with_missing_fields_flag() << " ";
		std::cout << "SEPARATOR" << " " << it->get_separator() << std::endl;
	}
}
void chack_access_show_db_tick_types_test(const char *context, const char *db_name)
{
	if(global_username.empty())
	{
		std::cout<<"username is empty";
		return;
	}

	omd::Connection connection;
	connection.connect(context, global_username);
	
	try
	{
		std::cout<<"use DbInfo member function get_all_tick_types: ";
		omd::DbInfo db_info(context,db_name);

		std::list<omd::DbInfo::TickType> tick_types;
		db_info.get_all_tick_types(connection,&tick_types);
	}
	catch (std::exception const & error)
	{
		std::cout << error.what();
	}
}
static void parse_options(int argc, char const * const *argv)
{
	bool test_selected_flag=false;
	bool query_latest_time_range_flag=false;
	bool bypass_pool_flag=false;
	bool show_execution_time_flag=true;
	bool show_request_summary_only_flag=false;
	int num_worker_threads=-1;
	int requests_per_sec=-1;
	std::string otq_query_names;
	std::string file_with_requests;
	std::string tick_servers_location;
	std::string otq_file_path;
	std::string request_timezone="GMT";

	std::string otq_query_name_for_query_level_callback;

	std::string otq_query_name;
	std::string otq_file_name;
	std::string chain_query;
	std::string username;
	std::string symbol_file_name;
	std::string symbology;
	int queue_size=10000;
	int event_timeout_msec=0;
	bool bypass_cursor_flag=false;
	bool per_symbol_cursor_flag=false;
	std::string start_time_string;
	std::string end_time_string;

	std::string mount_name;
	std::string fields;

	std::vector<std::string> symbols;
	bool apply_times_daily_flag = false;
	bool running_query_flag = false;
	omd::OT_int64 symbol_date = 0;
	omd::OT_int64 adjustment_date = 0;

	std::string input_file;

	std::string rolling_log_filename_base;	

	std::string otq_save_dir;
	
	std::string sql;

	std::string time_expression;
	std::string ot_expression;

	std::string time_format;
	std::string timezone;
	std::string formatted_time;
	omd::OT_int64 seconds=0;
	int nanos=0;

	std::string config_section_str;
	std::string user_provided_resource_limits;
	std::string query_auto_termination_time;
	bool set_time_limit_via_otq_query_properties=false;
	std::string max_expected_symbols_str;
	std::string max_symbols_per_query_str;
	std::string num_threads_per_db_str;
	std::string timeout_msec_str;
	std::string unsubscribe_by_symbol_name_str;
	std::string symbol_start_time_offset_msec;
	std::string symbol_end_time_offset_msec;

	std::string input_network_file;
	std::string input_network_file_format;
	std::string network_packets_type;

	std::string language;
	std::string udf_type;
	std::string code_entry_method;
	std::string source_file_path;
	std::string code_name;
	std::string code_parameters;
	std::string support_multiple_sources;
	std::string remove_gen_code_when_done;
	std::string tick_type;
	std::string code_hash;

	std::string start_time_expression;
	std::string end_time_expression;

	std::string adjustment_rule;
	std::string adjustment_types;

	bool allow_concurrent_writes_into_other_days_flag=false;

	for (int i=1; i < argc;++i)
	{
		if (strcmp(argv[i],"-apply_times_daily")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -apply_times_daily parameter does not have a value");
			}
			if (strcmp(argv[i],"true")==0)
			{
				apply_times_daily_flag=true;
			}
		}
		else if (strcmp(argv[i], "-block_processing_test") == 0)
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -block_processing_test parameter does not have a value");
			}
			if (strcmp(argv[i], "true") == 0)
			{
				global_block_processing_test_flag = true;
				test_selected_flag = true;
			}
		}
		if (strcmp(argv[i],"-bypass_cursor")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -bypass_cursor_flag parameter does not have a value");
			}
			if (strcmp(argv[i],"true")==0)
			{
				bypass_cursor_flag=true;
			}
		}
		else if (strcmp(argv[i],"-bypass_pool")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -bypass_pool parameter does not have a value");
			}
			if (strcmp(argv[i],"true")==0)
			{
				bypass_pool_flag=true;
			}
		}
		else if (strcmp(argv[i],"-chain_query")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -chain_query parameter does not have a value");
			}
			chain_query=argv[i];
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
		else if (strcmp(argv[i],"-db_name")==0 || strcmp(argv[i],"-dbname")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -db_name/-dbname parameter does not have a value");
			}
			global_database_name=argv[i];
		}
		else if (strcmp(argv[i],"-config_file")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: config_file parameter does not have a value");
			}
			global_config_file_name=argv[i];
		}
		else if (strcmp(argv[i],"-context_name")==0 || strcmp(argv[i],"-context")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -context_name/-context parameter does not have a value");
			}
			global_context_name=argv[i];
		} 
		else if (strcmp(argv[i],"-end_time")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -end_time parameter does not have a value");
			}
			end_time_string=argv[i];
		}
		else if (strcmp(argv[i],"-event_timeout_msec")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -event_timeout_msec parameter does not have a value");
			}
			event_timeout_msec=atoi(argv[i]);
		}
		else if (strcmp(argv[i],"-fields")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -fields parameter does not have a value");
			}
			fields=argv[i];
		}
		else if (strcmp(argv[i],"-file_with_requests")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -file_with_requests parameter does not have a value");
			}
			file_with_requests=argv[i];
		}
		else if (strcmp(argv[i],"-mount")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -file_with_requests parameter does not have a value");
			}
			mount_name=argv[i];
		}
		else if (strcmp(argv[i],"-num_worker_threads")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -num_worker_threads parameter does not have a value");
			}
			num_worker_threads=atoi(argv[i]);
		}
		else if (strcmp(argv[i],"-otq_file_path")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -otq_file_path parameter does not have a value");
			}
			otq_file_path=argv[i];
		}
		else if (strcmp(argv[i],"-otq_query_names")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -otq_query_names parameter does not have a value");
			}
			otq_query_names=argv[i];
		}
		else if (strcmp(argv[i],"-otq_save_dir")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -otq_save_dir parameter does not have a value");
			}
			otq_save_dir=argv[i];
		}
		else if (strcmp(argv[i],"-per_symbol_cursor")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -per_symbol_cursor_flag parameter does not have a value");
			}
			if (strcmp(argv[i],"false")==0)
			{
				per_symbol_cursor_flag=false;
			}
		}
		else if (strcmp(argv[i],"-query_latest_time_range")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -query_latest_time_range parameter does not have a value");
			}
			if (strcmp(argv[i],"true")==0)
			{
				query_latest_time_range_flag=true;
			}
		}
		else if (strcmp(argv[i],"-queue_size")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -queue_size parameter does not have a value");
			}
			queue_size=atoi(argv[i]);
		}
		else if (strcmp(argv[i],"-otq_file_name")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -otq_file_name parameter does not have a value");
			}
			otq_file_name=argv[i];
		}
		else if (strcmp(argv[i],"-otq_query_name")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -otq_query_name parameter does not have a value");
			}
			otq_query_name=argv[i];
		}
		else if (strcmp(argv[i],"-otq_query_name_for_query_level_callback")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -otq_query_name_for_query_level_callback parameter does not have a value");
			}
			otq_query_name_for_query_level_callback=argv[i];
		}
		else if (strcmp(argv[i],"-otq_query_names")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -otq_query_names parameter does not have a value");
			}
			otq_query_names=argv[i];
		}
		else if (strcmp(argv[i],"-requests_per_sec")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -requests_per_sec parameter does not have a value");
			}
			requests_per_sec=atoi(argv[i]);
		}
		else if (strcmp(argv[i],"-request_timezone")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -request_timezone parameter does not have a value");
			}
			request_timezone=argv[i];
		}
		else if (strcmp(argv[i],"-rolling_log_filename_base")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -rolling_log_filename_base parameter does not have a value");
			}
			rolling_log_filename_base=argv[i];
		}
		else if (strcmp(argv[i],"-running_query")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -running_query parameter does not have a value");
			}
			if (strcmp(argv[i],"true")==0)
			{
				running_query_flag=true;
			}
		}
		else if (strcmp(argv[i],"-show_execution_time")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -show_execution_time parameter does not have a value");
			}
			if (strcmp(argv[i],"false")==0)
			{
				show_execution_time_flag=false;
			}
		}
		else if (strcmp(argv[i],"-show_request_summary_only")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -show_request_summary_only parameter does not have a value");
			}
			if (strcmp(argv[i],"true")==0)
			{
				show_request_summary_only_flag=true;
			}
		}
		else if (strcmp(argv[i],"-sql")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -sql parameter does not have a value");
			}
			sql=argv[i];
		}
		else if (strcmp(argv[i],"-start_time")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -start_time parameter does not have a value");
			}
			start_time_string=argv[i];
		}
		else if (strcmp(argv[i],"-symbol")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: symbol parameter does not have a value");
			}
			symbols.push_back(argv[i]);
		}
		else if (strcmp(argv[i],"-symbol_date")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: symbol_date parameter does not have a value");
			}
			char *end_ptr;
			symbol_date=strtol(argv[i],&end_ptr,10);
			if (end_ptr-argv[i]!=8)
			{
				throw std::invalid_argument("Invalid time specification. -date is expected to be presented as YYYYMMDD");
			}
		}
		else if (strcmp(argv[i],"-adjustment_date")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: adjustment_date parameter does not have a value");
			}
			char *end_ptr;
			adjustment_date=strtol(argv[i],&end_ptr,10);
			if (end_ptr-argv[i]!=8)
			{
				throw std::invalid_argument("Invalid time specification. -date is expected to be presented as YYYYMMDD");
			}
		}
		else if (strcmp(argv[i],"-symbol_file")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: symbol_file parameter does not have a value");
			}
			symbol_file_name=argv[i];
		}
		else if (strcmp(argv[i],"-symbology") == 0)
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: symbology parameter does not have a value");
			}
			symbology = argv[i];
		}
		else if (strcmp(argv[i],"-nested_otq_save_dir")==0)
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: nested_otq_save_dir parameter does not have a value");
			}
			global_nested_otq_save_dir=argv[i];
		}
		else if (strcmp(argv[i],"-otq_as_ep_save_dir") == 0)
		{
			++i;
			if(i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: nested_otq_save_dir parameter does not have a value");
			}
			global_otq_as_ep_save_dir = argv[i];
		}
		else if (strcmp(argv[i],"-serialized_config_section")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: serialized_config_section parameter does not have a value");
			}
			config_section_str=argv[i];
		}
		else if (strcmp(argv[i],"-resource_limits")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: resource_limits parameter does not have a value");
			}
			user_provided_resource_limits=argv[i];
		}
		else if (strcmp(argv[i],"-query_auto_termination_time_sec")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: query_auto_termination_time parameter does not have a value");
			}
			query_auto_termination_time=argv[i];
		}
		else if (strcmp(argv[i],"-set_time_limit_via_otq_query_properties")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: set_time_limit_via_otq_query_properties parameter does not have a value");
			}
			if (strcmp(argv[i],"true")==0)
			{
				set_time_limit_via_otq_query_properties=true;
			}
		}
		else if (strcmp(argv[i],"-allow_concurrent_writes_into_other_days")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: allow_concurrent_writes_into_other_days parameter does not have a value");
			}
			if (strcmp(argv[i],"true")==0)
			{
				allow_concurrent_writes_into_other_days_flag=true;
			}
		}
		else if (strcmp(argv[i],"-max_expected_symbols")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: max_expected_symbols_str parameter does not have a value");
			}
			max_expected_symbols_str=argv[i];
		}
		else if (strcmp(argv[i],"-max_symbols_per_query")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: max_symbols_per_query parameter does not have a value");
			}
			max_symbols_per_query_str=argv[i];
		}
		else if (strcmp(argv[i],"-num_threads_per_db")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: num_threads_per_db parameter does not have a value");
			}
			num_threads_per_db_str=argv[i];
		}
		else if (strcmp(argv[i],"-timeout_msec")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -timeout_msec parameter does not have a value");
			}
			timeout_msec_str=argv[i];
		}
		else if (strcmp(argv[i],"-symbol_start_time_offset_msec")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -symbol_start_time_offset_msec parameter does not have a value");
			}
			symbol_start_time_offset_msec=argv[i];
		}
		else if (strcmp(argv[i],"-symbol_end_time_offset_msec")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -symbol_end_time_offset_msec parameter does not have a value");
			}
			symbol_end_time_offset_msec=argv[i];
		}
		else if (strcmp(argv[i],"-test")==0)	
		{
			test_selected_flag=true;
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: test parameter does not have a value");
			}
			if (strcmp(argv[i],"configured_time_ranges")==0)
			{
				global_configured_time_ranges_test_flag=true;
			}
			else if (strcmp(argv[i],"create_multistage_query_otq")==0)
			{
				global_create_multistage_query_otq_flag=true;
			}
			else if (strcmp(argv[i],"describe_otq")==0)
			{
				global_describe_otq_test_flag=true;
			}
			else if (strcmp(argv[i],"graph")==0)
			{
				global_graph_test_flag=true;
			}
			else if (strcmp(argv[i],"use_server_monitor")==0)
			{
				global_use_server_monitor_flag=true;
			}
			else if (strcmp(argv[i],"multistage_query")==0)
			{
				global_multistage_query_flag=true;
			}
			else if (strcmp(argv[i],"save_and_load_otq")==0)
			{
				global_save_and_load_otq_test_flag=true;
			}
			else if (strcmp(argv[i],"save_and_load_chain_query")==0)
			{
				global_save_and_load_chain_query_test_flag=true;
			}
			else if (strcmp(argv[i],"save_and_load_sql_query")==0)
			{
				global_save_and_load_sql_query_test_flag=true;
			}
			else if (strcmp(argv[i], "corp_actions_q_interface_test") == 0)
			{
				global_corp_actions_q_interface_test_flag=true;
			}
			else if (strcmp(argv[i],"show_fields_of_last_raw_tick")==0)
			{
				global_show_fields_of_last_raw_tick_test_flag=true;
			}
			else if (strcmp(argv[i],"collector_with_ticks_as_structures")==0)
			{
				global_collector_with_ticks_as_structures_test_flag=true;
			}
			else if (strcmp(argv[i],"dynamic_config")==0)
			{
				global_dynamic_config_test_flag=true;
			}
			else if (strcmp(argv[i],"logging")==0)
			{
				global_logging_test_flag=true;
			}
			else if (strcmp(argv[i],"sql_query")==0)
			{
				global_sql_query_test_flag=true;
			}
			else if (strcmp(argv[i],"tick_collection")==0)
			{
				global_tick_collection_test_flag=true;
			}
			else if (strcmp(argv[i],"time_expression")==0)
			{
				global_time_expression_test_flag=true;
			}
			else if (strcmp(argv[i],"time_formatting")==0)
			{
				global_time_formatting_test_flag=true;
			}
			else if (strcmp(argv[i],"time_parsing")==0)
			{
				global_time_parsing_test_flag=true;
			}
			else if (strcmp(argv[i],"serialize_tick")==0)
			{
				global_serialize_tick_test_flag=true;
			}
			else if (strcmp(argv[i],"ot_expression")==0)
			{
				global_ot_expression_test_flag=true;
			}
			else if (strcmp(argv[i],"query_with_cursor")==0)
			{
				global_query_with_cursor_test_flag=true;
			}
			else if (strcmp(argv[i],"request_pool")==0)
			{
				global_request_pool_test_flag=true;
			}
			else if (strcmp(argv[i],"show_config")==0)
			{
				global_show_config_test_flag=true;
			}
			else if (strcmp(argv[i],"nested_otq_ep")==0)
			{
				global_nested_otq_ep_test_flag=true;
			}
			else if (strcmp(argv[i],"special_query_properties")==0)
			{
				global_special_query_properties_test_flag=true;
			}
			else if(strcmp(argv[i], "otq_as_ep") == 0)
			{
				global_otq_as_ep_test_flag = true;
			}
			else if (strcmp(argv[i],"named_queue")==0)
			{
				global_named_queue_test_flag=true;
			}
			else if (strcmp(argv[i],"remote_named_queue")==0)
			{
				global_remote_named_queue_test_flag=true;
			}
			else if (strcmp(argv[i],"per_tick_script")==0)
			{
				global_per_tick_script_query_test_flag=true;
			}
			else if (strcmp(argv[i],"chain_to_graph_conversion")==0)
			{
				global_chain_to_graph_conversion_flag=true;
			}
			else if (strcmp(argv[i],"query_level_callback_test")==0)
			{
				global_query_level_callback_test_flag=true;
			}
			else if (strcmp(argv[i],"query_synchronous_cancellation_test")==0)
			{
				global_synchronous_cancellation_test_flag=true;
			}
			else if(strcmp(argv[i],"config_section_load_test")==0)
			{
				global_config_section_load_test_flag=true;
			}
			else if(strcmp(argv[i],"user_provided_resource_limits_test")==0)
			{
				global_user_provided_resource_limits_test_flag=true;
			}
			else if(strcmp(argv[i],"query_auto_termination_test")==0)
			{
				global_query_auto_termination_test_flag=true;
			}
			else if(strcmp(argv[i],"cep_request_pool")==0)
			{
				global_cep_request_pool_test_flag=true;
			}
			else if(strcmp(argv[i],"load_context_test")==0)
			{
				global_load_context_test_flag=true;
			}
			else if(strcmp(argv[i],"load_main_config_test")==0)
			{
				global_load_main_config_test_flag=true;
			}
			else if(strcmp(argv[i],"encrypted_otq_test")==0)
			{
				global_encrypted_otq_test_flag=true;
			}
			else if (strcmp(argv[i], "network_packet_analyzer_api_test") == 0)
			{
				global_network_packet_analyzer_api_test_flag = true;
			}
			else if (strcmp(argv[i], "yyyymmddhhmmss_to_timeval_test") == 0)
			{
				global_yyyymmddhhmmss_to_timeval_test_flag = true;
			}
			else if (strcmp(argv[i], "request_group_save_to_memory_test") == 0)
			{
				global_request_group_save_to_memory_test_flag = true;
			}
			else if (strcmp(argv[i], "otq_query_ep_with_save_to_memory_test") == 0)
			{
				global_otq_query_ep_with_save_to_memory_test_flag = true;
			}
			else if (strcmp(argv[i], "code_ep_via_api_test") == 0)
			{
				global_code_ep_via_api_test_flag = true;
			}
			else if (strcmp(argv[i], "otq_query_time_expressions_test") == 0)
			{
				global_otq_query_time_expressions_test_flag = true;
			}
			else if (strcmp(argv[i], "in_memory_py_files_test") == 0)
			{
				global_in_memory_py_files_test_flag = true;
			}
			else if (strcmp(argv[i], "db_index_info_test") == 0)
			{
				global_db_index_info_test_flag = true;
			}
			else if (strcmp(argv[i], "show_db_tick_types_test") == 0)
			{
				global_show_db_tick_types_test_flag = true;
			}
			else if (strcmp(argv[i], "block_processing_test") == 0)
			{
				global_block_processing_test_flag = true;
			}
			else
			{
				throw std::invalid_argument("Invalid parameters: test parameter must have one of the following values: configured_time_ranges,describe_otq,save_and_load_otq,save_and_load_chain_query,save_and_load_sql_query,graph,use_server_monitor,multistage_query,create_multistage_query_otq,show_fields_of_last_raw_tick,dynamic_config,request_pool,show_config,query_with_cursor,logging,sql_query,tick_collection,time_expression,time_formatting,time_parsing,serialize_tick,ot_expression,load_context_test,load_main_config_test,encrypted_otq_test,block_processing_test");
			}
		}
		else if (strcmp(argv[i],"-tick_servers_location")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: tick_servers_location parameter does not have a value");
			}
			tick_servers_location=argv[i];
		}
		else if (strcmp(argv[i],"-expression")==0) // TODO: change to -time_expression
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -expression parameter does not have a value");
			}
			time_expression=argv[i];
		}
		else if (strcmp(argv[i],"-time_format")==0)
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -time_format parameter does not have a value");
			}
			time_format=argv[i];
		}
		else if (strcmp(argv[i],"-timezone")==0)
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -timezone parameter does not have a value");
			}
			timezone=argv[i];
		}
		else if (strcmp(argv[i],"-formatted_time")==0)
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -formatted_time parameter does not have a value");
			}
			formatted_time=argv[i];
		}
		else if (strcmp(argv[i],"-seconds")==0)
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -seconds parameter does not have a value");
			}
			seconds=atoll(argv[i]);
		}
		else if (strcmp(argv[i],"-nanos")==0)
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -nanos parameter does not have a value");
			}
			nanos=atoi(argv[i]);
		}
		else if (strcmp(argv[i],"-ot_expression")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -ot_expression parameter does not have a value");
			}
			ot_expression=argv[i];
		}
		else if (strcmp(argv[i],"-unsubscribe_by_symbol_name")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -unsubscribe_by_symbol_name parameter does not have a value");
			}
			unsubscribe_by_symbol_name_str=argv[i];
		}
		else if (strcmp(argv[i],"-username")==0)	
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -username parameter does not have a value");
			}
			username=argv[i];
			global_username = username;
		}
		else if (strcmp(argv[i], "-input_network_file") == 0)
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -input_network_file parameter does not have a value");
			}
			input_network_file = argv[i];
		}
		else if (strcmp(argv[i], "-input_network_file_format") == 0)
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -input_network_file_format parameter does not have a value");
			}
			if (strcmp(argv[i], "erf") == 0 || strcmp(argv[i], "pcap") == 0)
			{
				input_network_file_format = argv[i];
			}
			else
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: Incorrect value for -input_network_file_format parameter");
			}
		}
		else if (strcmp(argv[i], "-network_packets_type") == 0)
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -input_network_file_format parameter does not have a value");
			}
			if (strcmp(argv[i], "udp") == 0 || strcmp(argv[i], "tcp") == 0)
			{
				network_packets_type = argv[i];
			}
			else
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: Incorrect value for -network_packets_type parameter");
			}
		}
		else if (strcmp(argv[i], "-language") == 0)
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -language parameter does not have a value");
			}
			language = argv[i];
		}
		else if (strcmp(argv[i], "-udf_type") == 0)
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -udf_type parameter does not have a value");
			}
			udf_type = argv[i];
		}
		else if (strcmp(argv[i], "-code_entry_method") == 0)
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -code_entry_method parameter does not have a value");
			}
			code_entry_method = argv[i];
		}
		else if (strcmp(argv[i], "-source_file_path") == 0)
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -source_file_path parameter does not have a value");
			}
			source_file_path = argv[i];
		}
		else if (strcmp(argv[i], "-code_name") == 0)
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -code_name parameter does not have a value");
			}
			code_name = argv[i];
		}
		else if (strcmp(argv[i], "-code_parameters") == 0)
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -code_parameters parameter does not have a value");
			}
			code_parameters = argv[i];
		}
		else if (strcmp(argv[i], "-supports_multiple_sources") == 0)
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -supports_multiple_sources parameter does not have a value");
			}
			support_multiple_sources = argv[i];
		}
		else if (strcmp(argv[i], "-remove_gen_code_when_done") == 0)
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -remove_gen_code_when_done parameter does not have a value");
			}
			remove_gen_code_when_done = argv[i];
		}
		else if (strcmp(argv[i], "-tick_type") == 0)
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -tick_type parameter does not have a value");
			}
			tick_type = argv[i];
		}
		else if (strcmp(argv[i], "-code_hash") == 0)
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -code_hash parameter does not have a value");
			}
			code_hash = argv[i];
		}
		else if (strcmp(argv[i], "-start_time_expression") == 0)
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -start_time_expression parameter does not have a value");
			}
			start_time_expression = argv[i];
		}
		else if (strcmp(argv[i], "-end_time_expression") == 0)
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: -end_time_expression parameter does not have a value");
			}
			end_time_expression = argv[i];
		}
		else if (strcmp(argv[i], "-adjustment_rule") == 0)
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: adjustment_rule parameter does not have a value");
			}
			adjustment_rule = argv[i];
		}
		else if (strcmp(argv[i], "-adjustment_types") == 0)
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: adjustment_types parameter does not have a value");
			}
			adjustment_types = argv[i];
		}
		else if (strcmp(argv[i], "-input_file") == 0)
		{
			++i;
			if (i >= argc)
			{
				usage(argv[0]);
				throw std::invalid_argument("Invalid parameters: input_file parameter does not have a value");
			}
			input_file = argv[i];
		}
	}
	if (test_selected_flag==false)
	{
		usage(argv[0]);
		throw std::invalid_argument("Invalid parameters: no test was specified");
	}
	if (global_configured_time_ranges_test_flag==true && global_database_name.size()==0)
	{
		usage(argv[0]);
		throw std::invalid_argument("Invalid parameters: db_name was not specified for configured_time_ranges test");
	}
	if (global_describe_otq_test_flag==true)
	{
		if (otq_file_name.size()==0)
		{	
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: otq_file_name was not specified for describe_otq test");
		}
		global_describe_otq_test_params.otq_file_name=otq_file_name;
	}
	if (global_save_and_load_otq_test_flag==true)
	{
		if (otq_file_name.size()==0)
		{	
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: otq_file_name was not specified for save_and_load_otq test");
		}
		global_save_and_load_otq_test_params.otq_file_name=otq_file_name;
	}
	if (global_save_and_load_chain_query_test_flag==true)
	{
		if (otq_file_name.size()==0)
		{	
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: otq_file_name was not specified for save_and_load_chain_query test");
		}
		global_save_and_load_chain_query_test_params.otq_file_name=otq_file_name;
	}
	if (global_save_and_load_sql_query_test_flag==true)
	{
		if (otq_file_name.size()==0)
		{	
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: otq_file_name was not specified for save_and_load_sql_query test");
		}
		global_save_and_load_sql_query_test_params.otq_file_name=otq_file_name;
	}
	if (global_corp_actions_q_interface_test_flag == true)
	{
		if (symbology.size() == 0)
		{
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: symbology was not specified for corp_actions_q_interface_test test");
		}
		if (symbols.size() != 1)
		{
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: exactly one symbol parameter should be specified for corp_actions_q_interface_test test");
		}
		if (input_file.size() == 0)
		{
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: input_file was not specified for corp_actions_q_interface_test test");
		}


		global_corp_actions_q_interface_test_params.symbology = symbology;
		global_corp_actions_q_interface_test_params.symbol = symbols[0];
		global_corp_actions_q_interface_test_params.symbol_date = symbol_date;
		global_corp_actions_q_interface_test_params.adjustment_date = adjustment_date;
		global_corp_actions_q_interface_test_params.adjustment_rule = adjustment_rule;
		global_corp_actions_q_interface_test_params.adjustment_types = adjustment_types;
		global_corp_actions_q_interface_test_params.input_file = input_file;
	}
	if (global_graph_test_flag==true)
	{
		if (symbols.size()==0 && symbol_file_name.size() == 0)
		{	
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: no symbols were specified for graph_test");
		}
		global_graph_test_params.symbols=symbols;
		if(end_time_string.size() == 0)
		{
			throw std::invalid_argument("Invalid parameters: end_time was not specified for graph test");
		}
		global_graph_test_params.end_time_str=end_time_string;
		if(start_time_string.size() == 0)
		{
			throw std::invalid_argument("Invalid parameters: start_time was not specified for graph test");
		}
		global_graph_test_params.start_time_str=start_time_string;
		global_graph_test_params.timezone=request_timezone;
		global_graph_test_params.otq_save_dir=otq_save_dir;
		if (otq_save_dir.size()==0)
		{
			throw std::invalid_argument("Invalid parameters: otq_save_dir was not specified for graph test");
		}
	}
	if (global_use_server_monitor_flag==true)
	{
		if (username.size()==0)
		{	
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: username was not specified for use_server_monitor test");
		}
		global_server_monitor_test_params.username=username;
	}
	if(global_otq_as_ep_test_flag==true)
	{
		global_otq_as_ep_username = username;
	}
	if (global_create_multistage_query_otq_flag==true)
	{
		if (symbols.size()==0 && symbol_file_name.size() == 0)
		{	
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: no symbols were specified for create_multistage_query_otq_test");
		}
		if (otq_file_name.size()==0)
		{	
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: otq_file_name was not specified for create_multistage_query_otq test");
		}
		global_create_multistage_query_otq_test_params.symbols=symbols;
		global_create_multistage_query_otq_test_params.symbol_file_name=symbol_file_name;
		if(end_time_string.size() > 0)
		{
			global_create_multistage_query_otq_test_params.end_time_str=end_time_string;
		}
		if(start_time_string.size() > 0)
		{
			global_create_multistage_query_otq_test_params.start_time_str=start_time_string;
		}
		global_create_multistage_query_otq_test_params.apply_times_daily_flag=apply_times_daily_flag;
		global_create_multistage_query_otq_test_params.running_query_flag=running_query_flag;
		global_create_multistage_query_otq_test_params.timezone=request_timezone;
		global_create_multistage_query_otq_test_params.symbol_date=symbol_date;
		global_create_multistage_query_otq_test_params.otq_file_name=otq_file_name;
	}
	if (global_multistage_query_flag==true)
	{
		if (symbols.size()==0 && symbol_file_name.size() == 0)
		{	
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: no symbols were specified for multistage_query test");
		}
		global_multistage_query_test_params.symbols=symbols;
		global_multistage_query_test_params.symbol_file_name=symbol_file_name;
		if(end_time_string.size() > 0)
		{
			global_multistage_query_test_params.end_time_str=end_time_string;
		}
		if(start_time_string.size() > 0)
		{
			global_multistage_query_test_params.start_time_str=start_time_string;
		}
		global_multistage_query_test_params.apply_times_daily_flag=apply_times_daily_flag;
		global_multistage_query_test_params.running_query_flag=running_query_flag;
		global_multistage_query_test_params.timezone=request_timezone;
		global_multistage_query_test_params.symbol_date=symbol_date;
	}
	if (global_logging_test_flag==true)
	{
		if (rolling_log_filename_base.size()==0)
		{	
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: rolling_log_filename_base was not specified for logging test");
		}
		global_logging_test_params.rolling_log_filename_base=rolling_log_filename_base;
	}
	if (global_sql_query_test_flag==true)
	{
		if (sql.size()==0)
		{	
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: sql was not specified for sql_query test");
		}
		global_sql_query_test_params.sql=sql;
	}
	if (global_tick_collection_test_flag==true)
	{
	 	if (otq_query_name.size()==0)
		{
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: -otq_query_name was not specified for tick_collection test");
		}
		global_tick_collection_test_params.otq_query_name=otq_query_name;
	}
	if (global_time_expression_test_flag==true)
	{
		if (time_expression.size()==0)
		{	
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: expression was not specified for time_expression test");
		}
		global_time_expression_test_params.time_expression=time_expression;
	}
	if (global_time_formatting_test_flag==true)
	{
		if (time_format.size()==0)
		{	
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: time_format was not specified for time_formatting test");
		}
		if (timezone.size()==0)
		{	
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: timezone was not specified for time_formatting test");
		}
		if (seconds==0)
		{	
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: seconds parameter was not specified for time_formatting test");
		}
		global_time_formatting_test_params.time_format=time_format;
		global_time_formatting_test_params.timezone=timezone;
		global_time_formatting_test_params.seconds=seconds;
		global_time_formatting_test_params.nanos=nanos;
	}
	if (global_time_parsing_test_flag==true)
	{
		if (time_format.size()==0)
		{	
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: time_format was not specified for time_parsing test");
		}
		if (timezone.size()==0)
		{	
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: timezone was not specified for time_parsing test");
		}
		if (formatted_time.size()==0)
		{	
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: formatted_time parameter was not specified for time_parsing test");
		}
		global_time_parsing_test_params.time_format=time_format;
		global_time_parsing_test_params.timezone=timezone;
		global_time_parsing_test_params.formatted_time=formatted_time;
	}
	if (global_serialize_tick_test_flag==true)
	{
	 	if (otq_query_name.size()==0)
		{
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: -otq_query_name was not specified for serialize_tick test");
		}
		global_serialize_tick_test_params.otq_query_name=otq_query_name;
	}
	if (global_ot_expression_test_flag==true)
	{
		if (ot_expression.size()==0)
		{	
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: expression was not specified for ot_expression test");
		}
		global_ot_expression_test_params.ot_expression=ot_expression;
	}
	if (global_show_fields_of_last_raw_tick_test_flag==true)
	{
		if (global_database_name.size()==0)
		{	
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: -db_name/-dbname was not specified for show_fields_of_last_raw_tick test");
		}
		if (mount_name.size()==0)
		{	
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: -mount_name/-mount was not specified for show_fields_of_last_raw_tick test");
		}
		global_show_fields_of_last_raw_tick_test_params.mount_name=mount_name;
		global_show_fields_of_last_raw_tick_test_params.fields=fields;
	}
	if (global_collector_with_ticks_as_structures_test_flag==true)
	{
		if (global_database_name.size()==0)
		{	
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: -db_name/-dbname was not specified for collector_with_ticks_as_structures test");
		}
		if (mount_name.size()==0)
		{	
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: -mount_name/-mount was not specified for collector_with_ticks_as_structures test");
		}
		if (global_date <= 0)
		{
			throw std::invalid_argument("Invalid parameters: valid date was not specified for collector_with_ticks_as_structures test");
		}
		global_collector_with_ticks_as_structures_test_params.mount_name=mount_name;
		global_collector_with_ticks_as_structures_test_params.date=global_date;
		global_collector_with_ticks_as_structures_test_params.allow_concurrent_writes_into_other_days_flag=allow_concurrent_writes_into_other_days_flag;
	}
	if (global_dynamic_config_test_flag==true)
	{
	 	if (tick_servers_location.size()==0)
		{
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: -tick_servers_location was not specified for dynamic_config test");
		}
	 	if (otq_query_name.size()==0)
		{
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: -otq_query_name was not specified for dynamic_config test");
		}
		global_dynamic_config_test_params.tick_servers_location=tick_servers_location;
		global_dynamic_config_test_params.otq_query_name=otq_query_name;
		global_dynamic_config_test_params.otq_file_path=otq_file_path;
	}
	if (test_selected_flag==false)
	{
		usage(argv[0]);
		throw std::invalid_argument("Invalid parameters: no test was specified");
	}
	if (global_configured_time_ranges_test_flag==true && global_database_name.size()==0)
	{
		usage(argv[0]);
		throw std::invalid_argument("Invalid parameters: -db_name/-dbname was not specified for configured_time_ranges test");
	}
	global_otq_query_names=otq_query_names;
	if (global_request_pool_test_flag==true)
	{
		global_pool_test_params.query_latest_time_range_flag=query_latest_time_range_flag;
		global_pool_test_params.bypass_pool_flag=bypass_pool_flag;
		global_pool_test_params.show_execution_time_flag=show_execution_time_flag;
		global_pool_test_params.show_request_summary_only_flag=show_request_summary_only_flag;
		global_pool_test_params.apply_times_daily_flag=apply_times_daily_flag;
		global_pool_test_params.otq_query_names=otq_query_names;
		global_pool_test_params.file_with_requests=file_with_requests;
		global_pool_test_params.request_timezone=request_timezone;
		if (otq_query_names.size() > 0 && file_with_requests.size() == 0)
		{
			throw std::runtime_error("request_pool test requires file_with_requests parametere to be set when otq_query_names parametere is set");
		}
		if (num_worker_threads > 0)
		{
			global_pool_test_params.num_worker_threads=num_worker_threads;
		}
		if (requests_per_sec > 0)
		{
			global_pool_test_params.requests_per_sec=requests_per_sec;
		}
	}	
	if (global_query_level_callback_test_flag==true || global_synchronous_cancellation_test_flag==true)
	{
		global_query_level_callback_test_params.otq_query_name=otq_query_name_for_query_level_callback;
	}
	if (global_query_with_cursor_test_flag==true)
	{
		global_query_with_cursor_test_params.otq_query_name=otq_query_name;
		global_query_with_cursor_test_params.sql_query=sql;
		global_query_with_cursor_test_params.symbol_file_name=symbol_file_name;	
		global_query_with_cursor_test_params.request_timezone=request_timezone;
		global_query_with_cursor_test_params.queue_size=queue_size;
		global_query_with_cursor_test_params.event_timeout_msec=event_timeout_msec;
		global_query_with_cursor_test_params.bypass_cursor_flag=bypass_cursor_flag;
		global_query_with_cursor_test_params.per_symbol_cursor_flag=per_symbol_cursor_flag;
		global_query_with_cursor_test_params.show_execution_time_flag=show_execution_time_flag;
		if (start_time_string.size() > 0)
		{
			global_query_with_cursor_test_params.start_sec=omd::YYYYMMDDhhmmss_to_gmt_seconds(atoll(start_time_string.c_str()),request_timezone.c_str());
		}
		if (end_time_string.size() > 0)
		{
			global_query_with_cursor_test_params.end_sec=omd::YYYYMMDDhhmmss_to_gmt_seconds(atoll(end_time_string.c_str()),request_timezone.c_str());
		}
		if (otq_query_name.size() == 0 && global_query_with_cursor_test_params.sql_query.empty()==true)
		{
			throw std::runtime_error("query_with_cursor test requires  otq_query_name parameter to be set");
		}
	}
	if(global_config_section_load_test_flag==true)
	{
		if(config_section_str.size()==0)
		{
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: -serialized_config_section was not specified for config_section_load test");
		}
		global_config_section_load_test_params.serialized_config_section=config_section_str;
	}
	if(global_user_provided_resource_limits_test_flag==true)
	{
		if(otq_file_path.empty()==true)
		{
			throw std::invalid_argument("otq_file_path must be specified for user_provided_resource_limits_test.");
		}
		global_user_provided_resource_limits_test_params.resource_limits=user_provided_resource_limits;
		global_user_provided_resource_limits_test_params.otq_file=otq_file_path;
	}
	if(global_query_auto_termination_test_flag==true)
	{
		if(query_auto_termination_time.size()==0)
		{
			usage(argv[0]);
			throw std::invalid_argument("Invalid parameters: -query_auto_termination_time_sec was not specified for query_auto_termination_test test");
		}
		if(otq_file_path.empty()==true)
		{
			throw std::invalid_argument("otq_file_path must be specified for query_auto_termination_time_test.");
		}
		global_query_auto_termination_test_params.auto_termination_limit=atoi(query_auto_termination_time.c_str());
		global_query_auto_termination_test_params.otq_file=otq_file_path;
		global_query_auto_termination_test_params.set_time_limit_via_otq_query_properties=set_time_limit_via_otq_query_properties;
	}
	if(global_cep_request_pool_test_flag==true)
	{
		if(otq_query_name.empty()==true && chain_query.empty()==true)
		{
			throw std::invalid_argument("otq_query_name or chain query must be specified for cep_request_pool test.");
		}
		if(otq_query_name.empty()==false && chain_query.empty()==false)
		{
			throw std::invalid_argument("both otq_query_name and chain query were specified for cep_request_pool test. One and only one of these two parameters must be specified for this test");
		}
		if(file_with_requests.empty()==true)
		{
			throw std::invalid_argument("file_with_requests must be specified for cep_request_pool test.");
		}
		if (symbol_start_time_offset_msec.empty()==false && start_time_string.empty()==true)
		{
			throw std::invalid_argument("for -symbol_start_time_offset_msec option to work, -start_time option must also be set for cep_request_pool test.");
		}
		if (symbol_end_time_offset_msec.empty()==false && start_time_string.empty()==true)
		{
			throw std::invalid_argument("for -symbol_end_time_offset_msec option to work, -start_time option must also be set for cep_request_pool test.");
		}
		global_cep_request_pool_test_params.start_time_str = start_time_string;
		global_cep_request_pool_test_params.symbol_start_time_offset_msec_str = symbol_start_time_offset_msec;
		global_cep_request_pool_test_params.symbol_end_time_offset_msec_str = symbol_end_time_offset_msec;
		if (max_expected_symbols_str.empty()==true)
		{
			global_cep_request_pool_test_params.max_expected_symbols=-1;
		}
		else
		{
			global_cep_request_pool_test_params.max_expected_symbols=atoi(max_expected_symbols_str.c_str());
		}
		if (max_symbols_per_query_str.empty()==true)
		{
			global_cep_request_pool_test_params.max_symbols_per_query=-1;
		}
		else
		{
			global_cep_request_pool_test_params.max_symbols_per_query=atoi(max_symbols_per_query_str.c_str());
		}
		if (num_threads_per_db_str.empty()==true)
		{
			global_cep_request_pool_test_params.num_threads_per_db=-1;
		}
		else
		{
			global_cep_request_pool_test_params.num_threads_per_db=atoi(num_threads_per_db_str.c_str());
		}
		if (max_symbols_per_query_str.empty()==false && num_threads_per_db_str.empty()==false)
		{
			throw std::invalid_argument("only one of -max_expected_symbols and -num_threads_per_db can be specified for cep_request_pool test.");
		}
		global_cep_request_pool_test_params.timeout_msec=atoi(timeout_msec_str.c_str());
		global_cep_request_pool_test_params.file_with_requests=file_with_requests;
		global_cep_request_pool_test_params.otq_file=otq_query_name;
		global_cep_request_pool_test_params.chain_query=chain_query;
		if (strcmp(unsubscribe_by_symbol_name_str.c_str(),"true")==0)
		{
			global_cep_request_pool_test_params.unsubscribe_by_symbol_name_flag=true;
		}
		else
		{
			global_cep_request_pool_test_params.unsubscribe_by_symbol_name_flag=false;
		}
	}
	if (global_network_packet_analyzer_api_test_flag==true)
	{
		global_network_packet_analyzer_api_test_params.input_file = input_network_file;
		if (input_network_file_format == "erf")
		{
			global_network_packet_analyzer_api_test_params.input_format = omd::Networking::NetworkPacketParser::RECORD_TYPE_ERF;
		}
		else
		{
			global_network_packet_analyzer_api_test_params.input_format = omd::Networking::NetworkPacketParser::RECORD_TYPE_PCAP;
		}
		if (network_packets_type == "udp")
		{
			global_network_packet_analyzer_api_test_params.packets_type = UDP;
		}
		else
		{
			global_network_packet_analyzer_api_test_params.packets_type = TCP;
		}
	}
	if (global_code_ep_via_api_test_flag == true)
	{
		if (language.empty())
		{
			throw std::invalid_argument("-language must be specified for code_ep_via_api_test.");
		}
		global_code_ep_via_api_test_params.language = language;
		if (udf_type.empty())
		{
			throw std::invalid_argument("-udf_type must be specified for code_ep_via_api_test.");
		}
		global_code_ep_via_api_test_params.udf_type = udf_type;
		if (code_entry_method.empty())
		{
			throw std::invalid_argument("-code_entry_method must be specified for code_ep_via_api_test.");
		}
		global_code_ep_via_api_test_params.code_entry_method = code_entry_method;
		if (source_file_path.empty())
		{
			throw std::invalid_argument("-source_file_path must be specified for code_ep_via_api_test.");
		}
		global_code_ep_via_api_test_params.source_file_path = source_file_path;
		if (code_name.empty())
		{
			throw std::invalid_argument("-code_name must be specified for code_ep_via_api_test.");
		}
		global_code_ep_via_api_test_params.code_name = code_name;
		if (tick_type.empty())
		{
			throw std::invalid_argument("-tick_type must be specified for code_ep_via_api_test.");
		}
		global_code_ep_via_api_test_params.tick_type = tick_type;
		if (!code_parameters.empty())
		{
			global_code_ep_via_api_test_params.code_parameters = code_parameters;
		}
		if (!support_multiple_sources.empty())
		{
			global_code_ep_via_api_test_params.support_multiple_sources = support_multiple_sources;
		}
		if (!remove_gen_code_when_done.empty())
		{
			global_code_ep_via_api_test_params.remove_gen_code_when_done = remove_gen_code_when_done;
		}
		if (!code_hash.empty())
		{
			global_code_ep_via_api_test_params.code_hash = code_hash;
		}
	}
	if (global_otq_query_time_expressions_test_flag)
	{
		if (otq_query_name.empty())
		{
			throw std::invalid_argument("-otq_query_name must be specified for otq_query_time_expressions_test.");
		}
		global_otq_query_time_expressions_test_params.otq_query = otq_query_name;
		if (!start_time_string.empty())
		{
			global_otq_query_time_expressions_test_params.start_time = start_time_string;
		}
		if (!end_time_string.empty())
		{
			global_otq_query_time_expressions_test_params.end_time = end_time_string;
		}
		if (!start_time_expression.empty())
		{
			global_otq_query_time_expressions_test_params.start_expression = start_time_expression;
		}
		if (!end_time_expression.empty())
		{
			global_otq_query_time_expressions_test_params.end_expression = end_time_expression;
		}
	}
	if (global_in_memory_py_files_test_flag)
	{
		if (otq_file_name.empty())
		{
			throw std::invalid_argument("-otq_file_name must be specified for in_memory_py_files_test.");
		}
		global_in_memory_py_files_test_params.otq_query = otq_file_name;
	}
	if (global_db_index_info_test_flag)
	{
		if (global_database_name.size() == 0)
		{
			throw std::invalid_argument("Invalid parameters: -db_name/-dbname was not specified for db_index_info_test.");
		}
	}
	if (global_show_db_tick_types_test_flag)
	{
		if (global_database_name.size() == 0)
		{
			throw std::invalid_argument("Invalid parameters: -db_name/-dbname was not specified for show_db_tick_types_test.");
		}
	}
}
static void usage(char const *program_name)
{
	printf("usage: %s -test ...|block_processing_test|yyyymmddhhmmss_to_timeval_test|query_auto_termination_test|cep_request_pool|configured_time_ranges|request_pool|query_with_cursor|dynamic_config|use_server_monitor|multistage_query|create_multistage_query_otq|show_config|describe_otq|graph|show_fields_of_last_raw_tick|collector_with_ticks_as_structures|logging|sql_query|tick_collection|time_expression|time_formatting|time_parsing|serialize_tick|ot_expression|encrypted_otq_test [-config_file <config file name>] [-context_name/-context <context_name>]\n"
	"Alternatively: -block_processing_test true (with -config_file / -context as needed) runs the tick-block graph test without -test.\n"
	"Test-specific parameters:\n"
	"Parameters for test configured_time_ranges:\n"
	"-db_name/-dbname <database name> -date < date as YYYYMMDD>\n"
	"\n"
	"Parameters for test dynamic_config:\n"
	"-tick_servers_location < addresses to use in TICK_SERVERS section of generated locator>\n" 
	"-otq_file_path <value to set in OTQ_FILE_PATH config var>\n"
	"-otq_query_name <otq query name>\n"
	"\n"
	"Parameters for test request_pool:\n"
	"-query_latest_time_range <true/false>\n"
	"-bypass_pool <true/false>\n"
	"-show_execution_time <true/false>\n"
	"-show_request_summary_only <true/false>\n"
	"-otq_query_names <comma-separated otq query names>\n"
	"-file_with_requests <file_with_requests>\n"
	"-request_timezone <timezone>\n"
	"-num_worker_threads <num_worker_threads>\n"
	"-requests_per_sec <speed with which requests from the file are submitted>\n"
	"\n"
	"Parameters for test query_with_cursor:\n"
	"-otq_query_name <otq query name>\n"
	"-per_symbol_cursor <true/false>\n"
	"-bypass_cursor <true/false>\n"
	"-symbol_file <file with symbols, one per line>\n"
	"-start_time <start time as YYYYMMDDhhmmss>\n"
	"-end_time <end time as YYYYMMDDhhmmss>\n"
	"-request_timezone <timezone>\n"
	"-queue_size <max number of ticks in the queue>\n"
	"-event_timeout_msec <number of msec to wait for the next event>\n"
	"-show_execution_time <true/false>\n"
	"\n"
	"Parameters for test describe_otq:\n"
	"-otq_file_name <otq query name>\n"
	"\n"
	"Parameters for test save_and_load_otq:\n"
	"-otq_file_name <otq query name>\n"
	"\n"
	"Parameters for test save_and_load_chain_query:\n"
	"-otq_file_name <otq query name>\n"
	"\n"
	"Parameters for test save_and_load_sql_query:\n"
	"-otq_file_name <otq query name>\n"
	"\n"
	"Parameters for test graph:\n"
	"-symbol <symbol name to run the query for>\n"
	"-start_time <start time as YYYYMMDDhhmmss>\n"
	"-end_time <end time as YYYYMMDDhhmmss>\n"
	"-request_timezone <timezone>\n"
	"-otq_save_dir <otq_save_dir>\n"
	"\n"
	"Parameters for test show_fields_of_last_raw_tick:\n"
	"-db_name/-dbname <database name>\n"
	"-mount <mount name>\n"
	"-fields <comma-separated list of fields to show>\n"
	"\n"
	"Parameters for test collector_with_ticks_as_structures:\n"
	"-db_name/-dbname <database name>\n"
	"-mount <mount name>\n"
	"-date <date of ticks submitted by the colelctor>\n"
	"-allow_concurrent_writes_into_other_days <true/false>\n"
	"\n"
	"Parameters for test logging:\n"
	"-rolling_log_filename_base <unique identifier of the process on a given host>\n"
	"\n"
	"Parameters for test sql_query:\n"
	"-sql <sql statement>\n"
	"\n"
	"Parameters for test tick_collection:\n"
	"-otq_query_name <otq query name>\n"
	"\n"
	"Parameters for test block_processing_test:\n"
	"No extra flags; uses a fixed 10-minute GMT window, symbol LOCAL::, QUERY_PROPERTY_ENABLE_TICK_BLOCK_SUPPORT=true.\n"
	"\n"
	"Parameters for test time_expression:\n"
	"-expression <time expression>\n"
	"\n"
	"Parameters for test time_formatting:\n"
	"-time_format <time formaat>\n"
	"-timezone <timezone>\n"
	"-seconds <time in seconds since epoch>\n"
	"-nanos <nanoseconds part of time>\n"
	"\n"
	"Parameters for test time_parsing:\n"
	"-time_format <time formaat>\n"
	"-timezone <timezone>\n"
	"-formatted_time <formatted time string>\n"
	"\n"
	"Parameters for test serialize_tick:\n"
	"-otq_query_name <otq query name>\n"
	"\n"
	"Parameters for test ot_expression:\n"
	"-ot_expression <ot_expression>\n"
	"\n"
	"Parameters for test nested_otq_ep:\n"
	"-nested_otq_ep\n"
	"-nested_otq_save_dir <directory for saving nested OTQs created by API>\n"
	"\n"
	"Parameters for test otq_as_ep:\n"
	"-otq_as_ep\n"
	"-otq_as_ep_save_dir <directory for saving queries containing OTQ as EPs created by API>\n"
	"-username <username of the user on behalf of whom the connection is established>\n"
	"\n"
	"Parameters for test chain_to_graph_conversion:\n"
	"-chain_to_graph_conversion\n"
	"\n"
	"Parameters for test use_server_monitor:\n"
	"-username <username of the user on behalf of whom the connection is established>\n"
	"\n"
	"Parameters for query_level_callback_test:\n"
	"-otq_query_name_for_query_level_callback <otq query name>\n"
	"\n"
	"Parameters for test multistage_query:\n"
	"-symbol <symbol name to run the query for>\n"
	"-symbol_file <file name which contains a list of symbols>\n"
	"-start_time <start time as YYYYMMDDhhmmss>\n"
	"-end_time <end time as YYYYMMDDhhmmss>\n"
	"-symbol_date <symbol date as YYYYMMDD>\n"
	"-request_timezone <timezone>\n"
	"-apply_times_daily <true/false>\n"
	"-running_query <true/false>\n"
	"\n"
	"Parameters for test create_multistage_query_otq:\n"
	"-symbol <symbol name to run the query for>\n"
	"-symbol_file <file name which contains a list of symbols>\n"
	"-start_time <start time as YYYYMMDDhhmmss>\n"
	"-end_time <end time as YYYYMMDDhhmmss>\n"
	"-symbol_date <symbol date as YYYYMMDD>\n"
	"-request_timezone <timezone>\n"
	"-apply_times_daily <true/false>\n"
	"-running_query <true/false>\n"
	"-otq_file_name <otq query name>\n"
	"\n"
	"Parameters for config_section_load_test:\n"
	"-serialized_config_section <configuration section string representation>\n"
	"\n"
	"Parameters for user_provided_resource_limits_test:\n"
	"-resource_limits <resource limits in form of RESOURE=LIMIT comma separated list(resource types: CPU_TIME,SOCKET_READ_BYTES,SOCKET_WRITE_BYTES,ARCHIVES_READ_BYTES,PEAK_MEMORY_MB)>\n"
	"\n"
	"Parameters for query_auto_termination_test:\n"
	"-query_auto_termination_time_sec <integer representing amount of seconds after which the query must be terminated>\n"
	"\n"
	"Parameters for cep_request_pool:\n"
	"-otq_query_name <otq query name>\n"
	"-max_expected_symbols <integer representing the maximal number of expected symbols>\n"
	"-max_symbols_per_query <integer representing the maximal number of symbols per worker thread >\n"
	"-num_threads_per_db <integer representing number of worker threads. If specified, symbols are assigned to worker threads using round robin algorithm>\n"
	"-timeout_msec <integer representing the number of msescs to wait untill removing subscriptions and printing statistics(this timeout will be counted after all subscriptions are made)>\n"
	"-file_with_requests <File with subscription/unsubscription requests. Structure: 3 comma-separated fields per line: subscription ID, symbol name ,operation (A(add) or D(delete)) >\n"
	"-unsubscribe_by_symbol_name <true|false, if true, remove_subscription uses symbol spec, otherwize it uses symbol handle. default is false>\n"
	"-start_time <start time for query as YYYYMMDDhhmmss. default is 'now'.>\n"
	"-symbol_start_time_offset_msec <signed integer offset from now. This value is used to calculate and set _PARAM_START_TIME>\n"
	"-symbol_end_time_offset_msec <signed integer offset from now. This value is used to calculate and set _PARAM_END_TIME>\n"
	"\n"
	"Parameters for load_context_test:\n"
	"-context_name <name of context to load>\n"
	"\n"
	"Parameters for load_main_config_test: None\n"
	"Parameters for network_packet_analyzer_api_test:\n"
	"-input_network_file <input network packet file>\n"
	"-input_network_file_format <input file format: erf or pcap>\n"
	"-network_packets_type <packets of interest: udp or tcp>\n"
	"Parameters for yyyymmddhhmmss_to_timeval_test: None\n"
	"Parameters for request_group_save_to_memory_test: None\n"
	"Parameters for otq_query_ep_with_save_to_memory_test: None\n"
	"Parameters for code_ep_via_api_test:\n"
	"-language\n"
	"-udf_type\n"
	"-code_entry_method\n"
	"-source_file_path\n"
	"-code_name\n"
	"-code_parameters\n"
	"-support_multiple_sources\n"
	"-remove_gen_code_when_done\n"
	"-tick_type\n"
	"-code_hash\n"
	"Parameters for otq_query_time_expressions_test\n"
	"-otq_query_name\n"
	"-start_time\n"
	"-end_time\n"
	"-start_time_expression\n"
	"-end_time_expression\n"
	"Test parameter can appear on command line multiple times\n",program_name);
}
