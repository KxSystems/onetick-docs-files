#include "client_lib/onetick.h"
#include "client_lib/OneTickUtil.h"
#include "client_lib/OneTickDataType.h"
#include "client_lib/OneTickException.h"
#include "client_lib/OneTickLibVersionCheck.h"

#include <iostream>
#include <iomanip>
#include <sstream>
#include <memory>
#include <queue>
#include <fstream>

#ifdef WIN32
#define FLAG_INT64_TYPE "%I64d"
#else
#define FLAG_INT64_TYPE "%lld"
#endif

namespace Global
{
    int parallel_queries_count = 0;
    std::string queries_file;
    std::string output_dir;
    std::string context = "DEFAULT";
    bool verbose = false;
    std::string otq_prefix = "";
    bool plain_cb = false;
    bool empty_cb = false;
    bool regtest_mode = false;
    int output_buffer_size = (1 << 12);
}

const int QUERIES_ARRAY_SIZE = 100;

int main_func();

omd::OT_int64 timeval_diff(const omd::timeval_t& start, const omd::timeval_t& end)
{
    return (end.tv_sec - start.tv_sec) * 1000 + (end.tv_usec - start.tv_usec) / 1000;
}

void usage(char const *program_name)
{
    printf("Usage:  %s\n"
        "        -help (optional)\n"
        "                show help/usage info\n"
        "        -N <value>\n"
        "                the number of queries to execute concurrently (N)\n"
        "        -queries_parameters_file <value>\n"
        "                the file containing query instance references and parameter values\n"
        "        -output_dir <value>\n"
        "                the directory where output files will be created\n"
        "        -context <value>  (optional, default value: DEFAULT)\n"
        "                context to operate in\n"
        "        -otq_prefix <value>  (optional, default value: <empty>)\n"
        "                prefix to use to locate queries corresponding to a query id\n"
        "        -verbose\n"
        "                control output to stderr\n"
        "        -use_unoptimized_cb\n"
        "                use unoptimized callback\n"
        "        -show_only_num_events\n"
        "                print only number of ticks per symbol received by callbacks\n"
        "        -regtest_mode\n"
        "                doesn't output values that change instance  to  instance  (e.g. execution time)\n"
        "        -output_buffer_size <value>  (optional, default value: 4096)\n"
        "                size of output buffer\n",
        program_name);
}

bool parse_options(int argc, char** argv)
{
    for (int i=1; i < argc;++i)
    {
        if (strcmp(argv[i], "-help") == 0)
        {
            usage(argv[0]);
            return true;
        }
        if (strcmp(argv[i],"-N") == 0)	
        {
            ++i;
            if (i >= argc)
            {
                usage(argv[0]);
                throw std::invalid_argument("Invalid parameters");
            }
            Global::parallel_queries_count = atoi(argv[i]);
        }
        else if (strcmp(argv[i],"-queries_parameters_file") == 0)
        {
            ++i;
            if (i >= argc)
            {
                usage(argv[0]);
                throw std::invalid_argument("Invalid parameters");
            }
            Global::queries_file = argv[i];
        }
        else if (strcmp(argv[i],"-output_dir") == 0)	
        {
            ++i;
            if (i >= argc)
            {
                usage(argv[0]);
                throw std::invalid_argument("Invalid parameters");
            }
            Global::output_dir = argv[i];
        }
        else if (strcmp(argv[i],"-context") == 0)	
        {
            ++i;
            if (i >= argc)
            {
                usage(argv[0]);
                throw std::invalid_argument("Invalid parameters");
            }
            Global::context = argv[i];
        }
        else if (strcmp(argv[i],"-otq_prefix") == 0)	
        {
            ++i;
            if (i >= argc)
            {
                usage(argv[0]);
                throw std::invalid_argument("Invalid parameters");
            }
            Global::otq_prefix = argv[i];
        }
        else if (strcmp(argv[i],"-verbose") == 0)	
        {
            Global::verbose = true;
        }
        else if (strcmp(argv[i],"-use_unoptimized_cb") == 0)	
        {
            Global::plain_cb = true;
        }
        else if (strcmp(argv[i],"-show_only_num_events") == 0)	
        {
            Global::empty_cb = true;
        }
        else if (strcmp(argv[i],"-regtest_mode") == 0)	
        {
            Global::regtest_mode = true;
        }
        else if (strcmp(argv[i],"-output_buffer_size") == 0)	
        {
            ++i;
            if (i >= argc)
            {
                usage(argv[0]);
                throw std::invalid_argument("Invalid parameters");
            }
            Global::output_buffer_size = atoi(argv[i]);
        }
    }
    if (Global::parallel_queries_count == 0 || Global::queries_file.empty() || Global::output_dir.empty())
    {
        usage(argv[0]);
        throw std::invalid_argument("Invalid parameters");
    }
    return false;
}

int main(int argc, char** argv)
{
	try
	{
		omd::OneTickLib lib(NULL);
		ONE_TICK_LIB_VERSION_CHECK

        bool usage_only = parse_options(argc, argv);
        if( usage_only )
            return 0;

		omd::timeval_t start = omd::OneTickUtil::get_current_time();

		int result = main_func();

        omd::timeval_t end = omd::OneTickUtil::get_current_time();
        omd::OT_int64 execution_msec = timeval_diff(start, end);

		std::cerr << "Total execution time (ms): " << execution_msec << std::endl;

		return result;
	
	}
	catch(const std::exception& ex)
	{
		std::cerr << "Exception occurred: " << ex.what() << std::endl;
		return -1;
	}
	catch(...)
	{
		std::cerr << "Unknown exception occurred: " << std::endl;
		return -1;
	}

	return 0;
}

// The query instance that is put onto the queue for execution.

struct QueryInstance
{
    std::string file_name;
	std::string query_name;
	std::string parameters_id;

	omd::RequestGroupWithTIP request_group;
	omd::RequestGroup::otq_parameters_t parameters;
};

class QueryInstanceQueue
{
public:
    QueryInstanceQueue():
      empty_queue_condition_(mutex_)
    {}

    void push(QueryInstance* query)
    {
        omd::OneTickUtil::MutexLocker locker(mutex_);
        queue_.push(query);
        empty_queue_condition_.signal();
    }

    void pop(QueryInstance** result)
    {
        omd::OneTickUtil::MutexLocker locker(mutex_);

        while(queue_.empty())
        {
            empty_queue_condition_.wait();
        }

        *result = queue_.front();
        queue_.pop();
    }

private:
    omd::OneTickUtil::Mutex mutex_;
    omd::OneTickUtil::Condition empty_queue_condition_;
    std::queue<QueryInstance*> queue_;
};

typedef std::list<omd::OtqQuery*> OtqQueryList;

// Maintains a buffer of fixed-size lines that consist of fixed size columns.
// Columns are space padded and separated by one space; every line is prefixed by two spaces
// When the buffer is filled, the output is flushed.

class FixedSizeOutput
{
public:
	FixedSizeOutput(int buffer_size, std::ofstream* output)
		: buffer_size_(buffer_size), output_(output), line_start_position_(0)
	{	
	}

	~FixedSizeOutput()
	{
		if(line_start_position_)
			flush();
	}

	typedef std::vector<int> FieldLengths;

	void init_buffer(const FieldLengths& lengths)
	{
		field_lengths_ = lengths;
		field_offsets_.resize(field_lengths_.size());

		line_length_ = 2; // Prefix
		for(int i = 0; i < field_lengths_.size(); ++i)
		{
			field_offsets_[i] = line_length_;
			line_length_ += field_lengths_[i] + 1;			
		}

		line_start_position_ = 0;

		++line_length_; // EOL		

		// Allocate a whole number of lines.
		int actual_allocated_size = (buffer_size_ / line_length_ + 1) * line_length_;

		buffer_.resize(actual_allocated_size);
	}

	void complete_line(bool hash_prefix)
	{
		// Line prefix.
		buffer_[line_start_position_] = hash_prefix ? '#' : ' ';
		buffer_[line_start_position_ + 1] = ' ';

		buffer_[line_start_position_ + line_length_ - 1] = '\n';

		line_start_position_ += line_length_;
		if(line_start_position_ >= buffer_.size())
			flush();
	}

	void write_value(int value_index, double value)
	{
		int length = sprintf(temp_buffer_, "%.4f", value);

		int field_start_position = field_offsets_[value_index];
		int field_length = field_lengths_[value_index];

		int padding = field_length - length;

		for(int i = 0; i < padding; ++i)
			buffer_[line_start_position_ + field_start_position + i] = ' ';
		
		memcpy(&buffer_[0] + line_start_position_ + field_start_position + padding, temp_buffer_, length);
		buffer_[line_start_position_ + field_start_position + field_length] = ' ';
	}

	void write_value(int value_index, omd::OT_int64 value)
	{
		int length = sprintf(temp_buffer_, FLAG_INT64_TYPE, value);

		int field_start_position = field_offsets_[value_index];
		int field_length = field_lengths_[value_index];

		int padding = field_length - length;

		for(int i = 0; i < padding; ++i)
			buffer_[line_start_position_ + field_start_position + i] = ' ';
		
		memcpy(&buffer_[0] + line_start_position_ + field_start_position + padding, temp_buffer_, length);
		buffer_[line_start_position_ + field_start_position + field_length] = ' ';
	}

	void write_value(int value_index, int value)
	{
		int length = sprintf(temp_buffer_, "%d", value);

		int field_start_position = field_offsets_[value_index];
		int field_length = field_lengths_[value_index];

		int padding = field_length - length;

		for(int i = 0; i < padding; ++i)
			buffer_[line_start_position_ + field_start_position + i] = ' ';
		
		memcpy(&buffer_[0] + line_start_position_ + field_start_position + padding, temp_buffer_, length);
		buffer_[line_start_position_ + field_start_position + field_length] = ' ';
	}

	void write_value(int value_index, const char* value, int value_length)
	{
		int field_start_position = field_offsets_[value_index];
		int field_length = field_lengths_[value_index];

		// Override long values.
		if(value_length > field_length)
			value_length = field_length; 

		int length = value_length;
		
		for( ; length > 0 && !value[length - 1]; --length)
			{}

		int padding = field_length - length;

		for(int i = 0; i < padding; ++i)
			buffer_[line_start_position_ + field_start_position + i] = ' ';

		memcpy(&buffer_[0] + line_start_position_ + field_start_position + padding, value, length);
		
		buffer_[line_start_position_ + field_start_position + field_length] = ' ';
	}

	// Note: flushes only complete lines.
	void flush()
	{
		if(line_start_position_)
			output_->write(&buffer_[0], line_start_position_);
		line_start_position_ = 0;
	}

private:

	char temp_buffer_[50];

	std::ofstream* output_;

	int buffer_size_;
	FieldLengths field_lengths_;
	std::vector<int> field_offsets_;
	
	int line_length_;
	int line_start_position_;

	std::vector<char> buffer_;
};


class BufferedOutputCallback : public omd::EventProcessor::OutputCallback
{
	typedef std::vector<omd::TickField> TickFields;
	TickFields tick_fields_;

	FixedSizeOutput output_buffer_;
public:

	BufferedOutputCallback(std::ofstream* output): output_buffer_(Global::output_buffer_size, output){}

	BufferedOutputCallback(const BufferedOutputCallback& rhs)
		: output_buffer_(rhs.output_buffer_)
	{		
	}
	
	virtual omd::EventProcessor::OutputCallback* replicate()const
	{
		return new BufferedOutputCallback(*this);
	}

	virtual void process_symbol_name(const char*){}

	virtual void destroy()
	{
		delete this;
	}

	virtual void done()
	{
		output_buffer_.flush();
	}

	virtual void process_tick_descriptor(const omd::TickDescriptor& tick_descriptor)
	{
		tick_fields_.clear();
		int num_fields = tick_descriptor.get_num_of_fields();

		tick_fields_.reserve(num_fields);

		FixedSizeOutput::FieldLengths field_output_widths;
		field_output_widths.reserve(num_fields);		

		for (int i = 0; i < num_fields; ++i)
		{
			tick_fields_.push_back(tick_descriptor.get_field(i));
		
			omd::DataType::data_type_t field_type = tick_fields_.back().get_type();

			if(field_type == omd::DataType::TYPE_STRING)
				field_output_widths.push_back(tick_fields_.back().get_size());
			else if(field_type == omd::DataType::TYPE_DOUBLE || field_type == omd::DataType::TYPE_FLOAT)
				field_output_widths.push_back(22);
			else if(tick_fields_.back().get_size() == 8)
				field_output_widths.push_back(21);
			else
				field_output_widths.push_back(11);
		}

		output_buffer_.flush();

		output_buffer_.init_buffer(field_output_widths);

		for(int i = 0; i < num_fields; ++i)
		{
			output_buffer_.write_value(i, tick_fields_[i].get_name(), strlen(tick_fields_[i].get_name()));
		}

		output_buffer_.complete_line(true);
	}

	virtual void process_event(const omd::Tick& tick, const omd::timeval_t& time)
    {
		for (int i = 0; i < tick_fields_.size(); ++i)
		{
			const omd::TickField& field = tick_fields_[i];

			if (field.get_type() == omd::DataType::TYPE_STRING)
			{
				char string_field_buf[256];
				int num_read_bytes;
				tick.get_bytes(i, string_field_buf, sizeof(string_field_buf) - 1, &num_read_bytes);

				string_field_buf[num_read_bytes] = 0;
				
				output_buffer_.write_value(i, string_field_buf, num_read_bytes);
			}
			else if(field.get_type() == omd::DataType::TYPE_DOUBLE || field.get_type() == omd::DataType::TYPE_FLOAT)
			{
				output_buffer_.write_value(i, tick.get_double(i));
			}
			else
			{
				output_buffer_.write_value(i, tick.get_int64(i));
			}
		}

		output_buffer_.complete_line(false);
	}
};


class OutputCallback : public omd::EventProcessor::OutputCallback
{
	typedef std::vector<omd::TickField> TickFields;
	TickFields tick_fields_;

	std::vector<int> field_output_widths_;

	std::ofstream* output_;
public:

	OutputCallback(std::ofstream* output): output_(output){}

	OutputCallback(const OutputCallback& rhs)
		: output_(rhs.output_)
	{		
	}
	
	virtual omd::EventProcessor::OutputCallback* replicate()const
	{
		return new OutputCallback(*this);
	}

	virtual void process_symbol_name(const char*){}

	virtual void destroy()
	{
		delete this;
	}

	virtual void process_tick_descriptor(const omd::TickDescriptor& tick_descriptor)
	{
		tick_fields_.clear();
		int num_fields = tick_descriptor.get_num_of_fields();

		tick_fields_.reserve(num_fields);
		field_output_widths_.reserve(num_fields);

		(*output_) << "# ";

		for (int i = 0; i < num_fields; ++i)
		{
			tick_fields_.push_back(tick_descriptor.get_field(i));

			if(i != 0)
				(*output_) << std::setw(1) << ' ';

			omd::DataType::data_type_t field_type = tick_fields_.back().get_type();

			if(field_type == omd::DataType::TYPE_STRING)
				field_output_widths_.push_back(tick_fields_.back().get_size());
			else if(field_type == omd::DataType::TYPE_DOUBLE || field_type == omd::DataType::TYPE_FLOAT)
				field_output_widths_.push_back(22);
			else if(tick_fields_.back().get_size() == 8)
				field_output_widths_.push_back(21);
			else
				field_output_widths_.push_back(11);

			(*output_) << std::setw(field_output_widths_.back()) << tick_fields_.back().get_name();
		}
		(*output_) << '\n';
	}

	virtual void process_event(const omd::Tick& tick, const omd::timeval_t& time)
	{
		(*output_) << std::setw(1) << "  ";

		for (int i = 0; i < tick_fields_.size(); ++i)
		{
			if(i != 0)
				(*output_) << std::setw(1) << ' ';

			(*output_) << std::setw(field_output_widths_[i]);
			
			const omd::TickField& field = tick_fields_[i];

			if (field.get_type() == omd::DataType::TYPE_STRING)
			{
				char string_field_buf[256];
				int num_read_bytes;
				tick.get_bytes(i, string_field_buf, sizeof(string_field_buf) - 1, &num_read_bytes);

				string_field_buf[num_read_bytes] = 0;
				(*output_) << string_field_buf;
			}
			else if(field.get_type() == omd::DataType::TYPE_DOUBLE || field.get_type() == omd::DataType::TYPE_FLOAT)
			{
				(*output_) << tick.get_double(i);
			}
			else
			{
				(*output_) << tick.get_int64(i);
			}
		}

		(*output_) << '\n';
	}	
};


class EmptyOutputCallback : public omd::EventProcessor::OutputCallback
{
    int number_of_ticks_;
    const char* symbol_name;
    std::ofstream* output_;
public:

    EmptyOutputCallback(std::ofstream* output): number_of_ticks_(0), output_(output){}

    EmptyOutputCallback(const EmptyOutputCallback& rhs)
        : number_of_ticks_(0), output_(rhs.output_)
    {		
    }

    virtual omd::EventProcessor::OutputCallback* replicate()const
    {
        return new EmptyOutputCallback(*this);
    }
    
    virtual void destroy()
    {
        delete this;
    }

    virtual void process_tick_descriptor(const omd::TickDescriptor& tick_descriptor)
    {
    }

    virtual void process_event(const omd::Tick& tick, const omd::timeval_t& time)
    {
        number_of_ticks_++;
    }

    virtual void process_symbol_name(char const *p_symbol_name)
    {
        symbol_name = p_symbol_name;
    }

    virtual void done()
    {
        (*output_) << number_of_ticks_ << (number_of_ticks_ == 1 ? " tick" : " ticks") << " received for symbol " << symbol_name << std::endl;
    }
};

class QueryProcessor : public omd::OneTickUtil::Runnable
{
public:
    QueryProcessor(int instance_id, QueryInstanceQueue* query_instance_queue) 
        : query_instance_queue_(query_instance_queue),instance_id_(instance_id)
    {}

    virtual void destroy()
    {
        delete this;
    }

    virtual omd::OneTickUtil::Runnable* replicate()
    {
        return new QueryProcessor(*this);
    }

    virtual void* run()
    {
        if(Global::verbose)
            std::cerr << "Thread " << instance_id_ << " started" << std::endl;

        char buffer[20];
        sprintf(buffer, "%d", instance_id_);

        std::ofstream output_file((Global::output_dir + "/output_" + std::string(buffer) + ".txt").c_str());

        output_file << std::fixed << std::setprecision(4);


        omd::Connection connection;
        connection.connect(Global::context.c_str());
        connection.use_connection_pool();

        while(1)
        {
            QueryInstance* query_instance_ptr;
            query_instance_queue_->pop(&query_instance_ptr);
            std::unique_ptr<QueryInstance> query_instance(query_instance_ptr);

            if(query_instance->query_name.empty())
            {
                if(Global::verbose)
                    std::cerr << "Thread " << instance_id_ << " exited" << std::endl;
                return NULL;
            }

            if(Global::verbose)
                std::cerr << " Thread " << instance_id_ << " picked up parameters id " << query_instance->parameters_id << std::endl;

            omd::timeval_t start = omd::OneTickUtil::get_current_time();

            omd::OT_int64 query_start_readable = omd::gmt_seconds_to_YYYYMMDDhhmmss(start.tv_sec, "") * 1000 + start.tv_usec / 1000;

            output_file << "#Instance," << query_instance->parameters_id << ',' 
                << (Global::regtest_mode ? 0 : query_start_readable) << std::endl; // Flush.

            OutputCallback cb(&output_file);
            BufferedOutputCallback buffered_cb(&output_file);
            EmptyOutputCallback empty_cb(&output_file);

            try
            {
                if(Global::empty_cb)
                    query_instance->request_group.get_request_group().replace_callbacks(empty_cb);
                else if(Global::plain_cb)
                    query_instance->request_group.get_request_group().replace_callbacks(cb); 
                else
                    query_instance->request_group.get_request_group().replace_callbacks(buffered_cb);

                query_instance->request_group.get_request_group().process_requests(connection, query_instance->request_group.get_time_interval_properties());
            }
            catch(const std::exception& ex)
            {
                std::cerr << "Query " << query_instance->parameters_id << " exited with an exception: " << ex.what() << std::endl;
                output_file << "Exception: " << ex.what() << std::endl;
            }

            omd::timeval_t end = omd::OneTickUtil::get_current_time();

            omd::OT_int64 query_end_readable = omd::gmt_seconds_to_YYYYMMDDhhmmss(end.tv_sec, "") * 1000 + end.tv_usec / 1000;

            output_file << "#Execution," << query_instance->file_name << "::"
                << query_instance->request_group.get_description().get_query_name() << ','
                << query_instance->parameters_id << ','
                << (Global::regtest_mode ? 0 : query_start_readable) << ',' 
                << (Global::regtest_mode ? 0 : query_end_readable) << ',' 
                << (Global::regtest_mode ? omd::OT_int64(0) : timeval_diff(end, start)) << std::endl;

        }
        return NULL;
    }

private:
    int instance_id_;
    QueryInstanceQueue* query_instance_queue_;
};


void read_queries_file(QueryInstanceQueue& query_instance_queue);

int main_func()
{
	QueryInstanceQueue query_instance_queue;

    std::vector<omd::OneTickUtil::Thread*> processing_threads(Global::parallel_queries_count);
    std::vector<QueryProcessor> query_processors;
    for(int i = 0; i < Global::parallel_queries_count; ++i)
    {
        query_processors.push_back(QueryProcessor(i + 1, &query_instance_queue));
    }

	for(int i = 0; i < Global::parallel_queries_count; ++i)
	{
		processing_threads[i] = new omd::OneTickUtil::Thread(query_processors[i]);
        processing_threads[i]->run();
	}

	try
	{
		read_queries_file(query_instance_queue);
	}
	catch(const std::exception& ex)
	{
		std::cerr << "Exception occurred while parsing the queries file: " << ex.what() << std::endl;
	}

	// File ended, send stop notifications to the threads.
	for(int i = 0; i < Global::parallel_queries_count; ++i)
	{
		// Empty query instance causes a stop.
		query_instance_queue.push(new QueryInstance);
	}

	for(int i = 0; i < Global::parallel_queries_count; ++i)
	{
		if(Global::verbose)
			std::cerr << "Waiting for thread " << i + 1 << std::endl;

		processing_threads[i]->join(NULL);
		delete processing_threads[i];
	}

	return 0;
}

void split(const std::string& str, const std::string& separators, std::vector<std::string>* parts)
{
    int pos = 0, newpos;
    while((newpos = str.find_first_of(separators, pos)) != std::string::npos)
    {
        parts->push_back(std::string(str, pos, newpos - pos));
        pos = newpos + 1;
    }

    parts->push_back(std::string(str, pos));
}

// Read and parse query lines from the file, push them onto the queue.
void read_queries_file(QueryInstanceQueue& query_instance_queue)
{
	OtqQueryList queries_list;

	std::ifstream file(Global::queries_file.c_str());

	if(!file)
    {
        std::stringstream msg;
        msg << "failed to open " << Global::queries_file << " for reading";
		throw omd::Exception(msg.str().c_str(), omd::Exception::ERROR_INVALID_ARGUMENT,__FILE__,__LINE__);
    }

	std::string line;

	std::vector<std::string> components;

	omd::Connection connection;
	connection.connect(Global::context.c_str());

	int line_number = 0;
	while(std::getline(file, line))
	{
		++line_number;

		if(!line.size() ||			
			(line.size() && line[0] == '#')){ continue; } // Support comments and empty lines.

		components.clear();

		split(line, ",", &components);

        if(components.size() < 2)
        {
            std::stringstream msg;
            msg << "line " << line_number << " in queries file is invalid - expected every line to contain an .otq file name (or .otq::query), parameters id, and an optional sequence of param_name=param_value pairs";
            throw omd::Exception(msg.str().c_str(), omd::Exception::ERROR_INVALID_INPUT,__FILE__,__LINE__);
        }

		omd::OtqQuery* otq_query = new omd::OtqQuery(components[0].c_str());
		queries_list.push_back(otq_query);
        
		QueryInstance query_instance;

        query_instance.file_name = components[0].substr(0, components[0].find("::"));
		query_instance.query_name = components[0];
		query_instance.parameters_id = components[1];

		char buffer[500];

		for(int i = 2; i < components.size(); i++)
		{
            size_t equal_pos = components[i].find('=');
            if(equal_pos == std::string::npos || equal_pos == 0 || equal_pos == components[i].size() - 1)
            {
                std::stringstream msg;
                msg << "invalid parameter format: " << components[i] << ". Expected a param_name=param_value pair";
                throw omd::Exception(msg.str().c_str(), omd::Exception::ERROR_INVALID_INPUT,__FILE__,__LINE__);
            }
            std::string param = components[i].substr(0, equal_pos);
            std::string value = components[i].substr(equal_pos + 1);
            query_instance.parameters[param.c_str()] = value.c_str();
		}

		otq_query->set_otq_parameters(query_instance.parameters);
		otq_query->parse(connection);

		omd::EventProcessor::EmptyOutputCallback empty_output_callback;

        omd::RequestGroupWithTIP** request_groups_with_tip;
        int request_groups_count;
		otq_query->extract_queries(&request_groups_with_tip, &request_groups_count, empty_output_callback);

        for (int i = 0; i < request_groups_count; ++i)
        {
            QueryInstance* request_group_instance = new QueryInstance(query_instance);
            request_group_instance->request_group = *(request_groups_with_tip[i]);
            query_instance_queue.push(request_group_instance);
        }
	}
}
