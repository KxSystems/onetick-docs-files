#include <string>
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <iostream>
#include "client_lib/onetick.h"
#include "client_lib/OneTickLibVersionCheck.h"

#include "ExampleUtil.h"

namespace
{
std::string global_context_name="DEFAULT";	
std::string global_db_name;

class MyInfoCallback : public omd::EventProcessor::OutputCallback
{
    std::string name;
    std::string label;
	std::string symbol;
	std::string timezone;

public:
    MyInfoCallback(const std::string& tz) : timezone(tz){}
    MyInfoCallback(const std::string& tz, const std::string& n);

	~MyInfoCallback(){};

private:
	MyInfoCallback(const MyInfoCallback&);
	MyInfoCallback& operator = (const MyInfoCallback&);				

	omd::EventProcessor::OutputCallback* replicate() const;
	void destroy();
	void  process_callback_label (char const *label) ;
    void process_symbol_name(char const* symbol_name);
	void  process_symbol_group_name (char const *symbol_group_name);
	void  process_tick_type (omd::tick_type_t const &tick_type);
	void process_tick_descriptor(const omd::TickDescriptor & tick_descriptor);
	void process_event(const omd::Tick& tick, const omd::timeval_t& time);
	void  process_sorting_order (bool sorted_by_time_flag); 
	void  process_data_quality_change (char const *symbol_name, omd::DataQualityType data_quality, struct omd::timeval_t const &time); 
    void done();
	void  process_error (int error_code, char const *error_msg) ;
};
MyInfoCallback::MyInfoCallback(const std::string& tz, const std::string& n)
{
    timezone = tz;
    if(!n.empty())
    {
        name = n;
        name.append(": ");
    }
}
omd::EventProcessor::OutputCallback* MyInfoCallback::replicate() const
{
    MyInfoCallback *cb = new MyInfoCallback(this->timezone.c_str());
    cb->symbol = symbol;
    cb->label = label;
    cb->name = name;
	return cb;
}
void MyInfoCallback::destroy()
{
	delete this;
}
void  MyInfoCallback::process_callback_label (char const *l)
{
    label.assign(l);
    std::cout << name << "Processing callback label " << label << std::endl;
    if(!label.empty())
    {
        label.append(": ");
    }
}
void MyInfoCallback::process_symbol_name(char const *symbol_name)
{
    std::cout << name << label << "Processing symbol name: " << symbol_name << std::endl;
    symbol.assign(symbol_name);
}
void MyInfoCallback::process_symbol_group_name(char const *symbol_group_name)
{
    std::cout << name << label << "Processing symbol group name: " << symbol_group_name << std::endl;
}
void MyInfoCallback::process_tick_type(omd::tick_type_t const &tick_type)
{
    std::cout << name << label << "Processing tick_type: " << tick_type.get_tick_type_spec() << std::endl;
}
void MyInfoCallback::process_tick_descriptor(const omd::TickDescriptor & tick_descriptor)
{
    std::cout << name << label << "Processing tick descriptor: " << std::endl;
    for (int i = 0; i < tick_descriptor.get_num_of_fields(); ++i)
    {
		omd::TickField field = tick_descriptor.get_field(i);
        std::cout << "   " << field.get_name() << " type: " << ExampleUtil::dataType2String(field.get_type()) << " size: " << field.get_size()<< std::endl;
    }
}
void MyInfoCallback::process_event(const omd::Tick& tick, const omd::timeval_t& time)
{
    std::string strt = ExampleUtil::secs2String(time.tv_sec, time.tv_usec/10, timezone.c_str());
    std::cout << name << label << "Processing tick: " << strt << " " << " " << symbol << std::endl;
    for (int i = 0; i < tick.get_num_of_fields(); ++i)
    {
        switch(tick.get_type(i))
        {
            case omd::DataType::TYPE_INT8:
            case omd::DataType::TYPE_INT16:
            case omd::DataType::TYPE_INT32:
            case omd::DataType::TYPE_UINT32:
			    std::cout << tick.get_int(i) << " ";
                break;
            case omd::DataType::TYPE_INT64:
			    std::cout << tick.get_int64(i) << " ";
                break;
            case omd::DataType::TYPE_STRING:
            {
                std::string str;
                omd_Tick_get_string_by_index(tick,i, str);
			    std::cout << str.c_str() << " ";
                break;
            }
			case omd::DataType::TYPE_VARSTRING:
			{
				std::string str;
				omd_Tick_get_string_by_index(tick,i,str);
				size_t str_size=str.size();
				for (size_t j=0;j < str_size;++j)
				{
					std::cout << std::setw(2) << std::setfill('0') << std::hex << (int)str[j];
				}
			    std::cout << " ";
				break;
			}
            case omd::DataType::TYPE_FLOAT:
            case omd::DataType::TYPE_DOUBLE:
			    std::cout << tick.get_double(i) << " ";
                break;
            case omd::DataType::TYPE_TIME32:
            {
        		std::string strt;
                omd::gmt_seconds_to_string(strt, tick.get_int(i), timezone.c_str());
			    std::cout << strt << " ";
                break;
            }
            case omd::DataType::TYPE_TIME_MSEC64:
            case omd::DataType::TYPE_TIME_NSEC64:
            {
                omd::OT_int64 t = tick.get_int64(i);
                std::string strt = ExampleUtil::secs2String(t/1000, t%1000, timezone.c_str());
			    std::cout << strt << " ";
                break;
            }
            default:
            {
		        std::string value;
	            tick.field_as_string(i, value);
		        std::cout << value.c_str() << " ";
            }
        }
    }
	std::cout << std::endl;
}
void MyInfoCallback::process_error(int error_code, char const *error_msg)
{
    std::cout << name << "Processing error: " << error_code << " " << error_msg << std::endl;
}
void MyInfoCallback::process_sorting_order(bool sorted_by_time_flag) 
{
    std::cout << name << label << "Processing sorting order: sorted_by_time flag is ";
	if(!sorted_by_time_flag)
		std::cout << "not ";
	std::cout << "set" << std::endl;
}
void MyInfoCallback::process_data_quality_change (char const *symbol_name, omd::DataQualityType data_quality, struct omd::timeval_t const &time) 
{
    std::cout << name << label << "Processing data_quality_change: symbol: " << symbol_name << " data quality type: " << ExampleUtil::dataQualityType2String(data_quality);
	std::string strt;
    omd::gmt_seconds_to_string(strt, time.tv_sec, timezone.c_str());
	std::cout << " time: " << strt << std::endl;
}
void MyInfoCallback::done()
{
    std::cout << name << label << "Done: " << symbol << std::endl;
}
};

void main_func(char const *context_name,char const *db_name);
void load(char const *context_name,char const *db_name);
void query(char const *context_name,char const *db_name);
static void parse_options(int argc, char const * const *argv);
static void usage(char const *program_name);

int main (int argc, char const * const *argv)
{
	try
	{
		parse_options(argc,argv);
		main_func(global_context_name.c_str(),global_db_name.c_str());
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
void main_func(char const *context_name,char const *db_name)
{
    // Initialize OneTick API
    omd::OneTickLib lib(NULL);
	ONE_TICK_LIB_VERSION_CHECK

	load(context_name,db_name);
	query(context_name,db_name);
}
void load(char const *context_name,char const *db_name)
{
	// Create and initialize loader object
	omd::MemoryLoader memory_loader(context_name,db_name);

	// Construct and initialize tick descriptors.
	// Each tick descriptor must have a unique name. 
    // Macros are used to add fields.

	// Setting track_changes_flag to false for the tick descriptor, indicating that
	// additional fields don't have to be added to a tick to support handling of corrections and cancellations.  
	bool track_changes_flag=false;

	omd::TickDescriptorDynamic tick_descriptor("td_with_varlens",track_changes_flag);
	tick_descriptor.add_varstring_field("TEST");
	omd::MemoryLoader::TickDescriptorHandle tick_descriptor_handle=memory_loader.submit_tick_descriptor(tick_descriptor);

	// Submit a couple of ticks
	struct tm *time_struct_ptr;
	time_t cur_time=time(NULL);
	time_struct_ptr=localtime(&cur_time);
	time_struct_ptr->tm_hour=9;
	time_struct_ptr->tm_min=30;
	time_struct_ptr->tm_sec=0;
	time_t time_sec=mktime(time_struct_ptr);
	time_t time_msec=100;	
	omd::timeval_t timeval(time_sec,time_msec*1000);

	omd::DynamicTick tick(tick_descriptor_handle);

	memory_loader.submit_tick("TEST_SYMBOL-BIN",tick_descriptor_handle,timeval,tick); //a varlen string is empty by default

	std::string str;
	for (int i=0;i < 32;++i)
	{
		str.push_back((char)i);
	}
	tick.set_value("TEST",str);
	memory_loader.submit_tick("TEST_SYMBOL-BIN",tick_descriptor_handle,timeval,tick);
}
void query(char const *context_name,char const *db_name)
{
	//connect to One Tick database. 
	omd::Connection connection;
	connection.connect(context_name); 

	//create top level graph
	omd::Graph graph;

	MyInfoCallback callback_object("GMT");

	//add PASSTHROUGH
	omd::EventProcessor &passthrough =
		graph.add_root("PASSTHROUGH", callback_object);

	std::string symbol_name=db_name;
	symbol_name+="::TEST_SYMBOL";
	passthrough.bind(symbol_name.c_str());
	passthrough.bind_tick_type("BIN");

	//add all requests to the request group
	struct tm *time_struct_ptr;
	time_t cur_time=time(NULL);
	time_struct_ptr=localtime(&cur_time);
	time_struct_ptr->tm_hour=9;
	time_struct_ptr->tm_min=30;
	time_struct_ptr->tm_sec=0;
	time_t time_sec=mktime(time_struct_ptr);
	time_t time_msec=100;	
	omd::timeval_t start_datetime(time_sec,time_msec*1000);
	time_struct_ptr->tm_min=35;
	time_sec=mktime(time_struct_ptr);
	omd::timeval_t end_datetime(time_sec,time_msec*1000);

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
	}
	if (global_db_name.size()==0)
	{
		usage(argv[0]);
		throw std::invalid_argument("dbname was not specified");
	}
}
static void usage(char const *program_name)
{
	printf("usage: %s [-context_name/-context <context_name>] -dbname <dbname> \n",program_name);
}
