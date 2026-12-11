#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "client_lib/onetick.h"
#include "client_lib/OneTickLibVersionCheck.h"

#include <cmath>
#include <float.h>
#include <sstream>

#ifdef _WIN32
#include <windows.h>
#include <sys/timeb.h>
#define DLL_EXPORT __declspec(dllexport)
#define strcasecmp(s1,s2) _stricmp(s1,s2)
void sleep_milli(unsigned milliseconds)
{
	Sleep((DWORD)(milliseconds));
}

#else

#define DLL_EXPORT
#include <sys/time.h>
#include <unistd.h>

void sleep_milli(unsigned milliseconds)
{
	usleep(milliseconds * (omd::OT_int64)1000);
}
#endif //_WIN32

namespace
{
	inline bool my_isnan(double value)
	{
		return value != value;
	}
}

class MyUDEPProcessor1 : public omd::UDProcessorGeneric
{
//this UDEP will act as a simple Passthrough

	struct tick_struct_t
	{
	};
	virtual omd::TickDescriptor describe_tick(void)
	{
		bool track_changes_flag=false; //track_changes_flag value is not used in UDEP, can be either true or false
		return omd::TickDescriptorForStruct<tick_struct_t>("empty struct",track_changes_flag);
	}
	virtual bool process_event(class omd::Tick const &input_tick,class omd::Tick *output_tick,omd::timeval_t &timestamp,int source_index)
	{
		return true;
	}
	virtual void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor,int source_index)
	{
	}

};

class MyUDEPProcessor2 : public omd::UDProcessorGeneric
{
//this UDEP will output 3 ticks for every Nth tick

	struct tick_struct_t
	{
		double double_value;
		char string_value[4];
		double price;
		tick_struct_t(void):double_value(300.00),price(0)
		{
			memcpy(string_value,"AAAA",4);	
		}
	};
	tick_struct_t tick_struct;
	int each_N;
	int counter;

	virtual omd::TickDescriptor describe_tick(void)
	{
		omd::TickDescriptorForStruct<tick_struct_t> tick_descriptor("udep struct",false);
		TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,double_value);
		TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,string_value);
		TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,price);
		return tick_descriptor;
	}
	virtual bool process_event(omd::Tick const &input_tick,omd::Tick *output_tick,omd::timeval_t &timestamp,int source_index)
	{
		tick_struct.double_value-=0.01;
		output_tick->set_value(0,tick_struct.double_value);
		int num_written_bytes;
		output_tick->set_value(1,tick_struct.string_value,sizeof(tick_struct.string_value),&num_written_bytes);
		tick_struct.price=tick_struct.double_value;
		output_tick->set_value("PRICE",tick_struct.price);
		this->counter++;
		bool propagate_flag=(this->counter % this->each_N==0);
		if (propagate_flag==true)
		{
			set_num_additional_events_to_output(2);
		}
		return propagate_flag;
	}
	virtual void propagate_additional_event(omd::Tick *output_tick,omd::timeval_t &timestamp)
	{
		tick_struct.double_value=20;
		output_tick->set_value(0,tick_struct.double_value);
		int num_written_bytes;
		output_tick->set_value(1,tick_struct.string_value,sizeof(tick_struct.string_value),&num_written_bytes);
		output_tick->set_value("PRICE",tick_struct.price);
	}

	virtual void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor,int source_index)
	{
	}

	virtual bool done(class omd::Tick *output_tick,omd::timeval_t &timestamp)
	{
		return false;
	}

	public:

	MyUDEPProcessor2(omd::EventProcessor::Parameters const &func_params):each_N(1),counter(0)
	{
		omd::EventProcessor::Parameters::const_iterator it=func_params.begin();
		omd::EventProcessor::Parameters::const_iterator end_it=func_params.end();
		for (;it!=end_it;++it)
		{
			if (strcmp(it->get_name(),"Each Nth tick")==0)
			{
				this->each_N=atoi(it->get_value());	
				if (this->each_N <= 0)
				{
					throw omd::Exception("Value of parameter 'Each Nth tick' must be a positive integer" );
				}
			}
		}
	}
};

class MyUDEPProcessor3 : public omd::UDProcessorForAggrs
{
	
	struct tick_struct_t
	{
		double myvwap;
		int volume;
		tick_struct_t(void):myvwap(0), volume(0)
		{
		}
	};
	tick_struct_t tick_struct;
	
	int volume;
	double turnover;

	virtual omd::TickDescriptor describe_tick()
	{
		omd::TickDescriptorForStruct<tick_struct_t> tick_descriptor("udep struct",false);
		TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,myvwap);
		TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,volume);

		return tick_descriptor;
	}
	virtual void process_event(omd::Tick const &input_tick, omd::timeval_t const &timestamp,int source_index)
	{
		double price=input_tick.get_double("PRICE");
		int size=input_tick.get_int("SIZE");
		this->volume+=size;
		this->turnover+=price*size;
	}

	virtual void age_out_tick(omd::Tick const &tick, omd::timeval_t const &timestamp,int source_index)
	{
		double price=tick.get_double("PRICE");
		int size=tick.get_int("SIZE");
		this->volume-=size;
		this->turnover-=price*size;
	}

	virtual void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor,int source_index)
	{
	}

	virtual void finalize_calculations(class omd::Tick *output_tick,
		omd::timeval_t const &timestamp)
	{
		tick_struct.myvwap = this->turnover/this->volume;
		tick_struct.volume = this->volume;
		output_tick->set_value(0, tick_struct.myvwap);
		output_tick->set_value(1, tick_struct.volume);
	}

	virtual void reset()
	{
		this->turnover=0;
		this->volume=0;
	}

	public:
	MyUDEPProcessor3(void)
	{
		reset();
	}
};

class MyUDEPProcessor4 : public omd::UDProcessorForAggrs
{
//this UDEP outputs value 12.0 in the end of each aggregation bucket intreval. After all buckets, it outputs 5 ticks with value 11.0. The latter is demonstrate seldom needed capability of aggregation UDFs to output ticks after all buckets have been processed
	struct tick_struct_t
	{
		int result;
	};
	virtual omd::TickDescriptor describe_tick()
	{
		omd::TickDescriptorForStruct<tick_struct_t> tick_descriptor("udep struct",false);
		TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,result);
		return tick_descriptor;
	}
	virtual void process_event(class omd::Tick const &input_tick,omd::timeval_t const &timestamp,int source_index)
	{
	}
	virtual void finalize_calculations(class omd::Tick *output_tick,omd::timeval_t const &timestamp)
	{
		output_tick->set_value("RESULT",12.00);
	}
	virtual void reset(void)
	{
	}

	virtual void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor,int source_index)
	{
	}

	virtual void done(void)
	{
		set_num_additional_events_to_output(5);
	}
	virtual void propagate_additional_event(omd::Tick *output_tick,omd::timeval_t &timestamp)
	{
		output_tick->set_value("RESULT",11.00);
	}
};

class ConstInManyFieldsAggrUDEP : public omd::UDProcessorForAggrs
{
public:
	class SharedInfo: public omd::UDProcessorSharedInfo
	{
		bool initialized_flag;
		double constant;
		public:

		virtual void destroy(void)
		{
			delete this;
		}

		SharedInfo(void):initialized_flag(false),constant(0.0)
		{
		}
		bool is_initialized(void) const
		{
			return this->initialized_flag;
		}
		void set_constant(double constant_param)
		{
			this->constant=constant_param;
			this->initialized_flag=true;
		}
		double get_constant(void) const
		{
			return this->constant;
		}
	};

private:
//this UDEP outputs value of specified constant (default is 12.0) in the end of each aggregation bucket interval
	struct tick_struct_t
	{
		int result;

		double result1;
		double result2;
		double result3;
	};
	virtual omd::TickDescriptor describe_tick()
	{
		omd::TickDescriptorForStruct<tick_struct_t> tick_descriptor("udep struct",false);
		TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,result);
		TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,result1);
		TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,result2);
		TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,result3);
		return tick_descriptor;
	}
	virtual void process_event(class omd::Tick const &input_tick,omd::timeval_t const &timestamp,int source_index)
	{
	}
	virtual void finalize_calculations(class omd::Tick *output_tick,omd::timeval_t const &timestamp)
	{
		SharedInfo *shared_info=dynamic_cast<SharedInfo*>(get_shared_info());
		double constant=shared_info->get_constant();
		output_tick->set_value("RESULT",constant);
		
		output_tick->set_value("RESULT1",constant);
		output_tick->set_value("RESULT2",constant);
		output_tick->set_value("RESULT3",constant);
	}
	virtual void reset(void)
	{
	}

	virtual void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor,int source_index)
	{
	}
	public:
	ConstInManyFieldsAggrUDEP(omd::EventProcessor::Parameters const &func_params,ConstInManyFieldsAggrUDEP::SharedInfo *shared_info)
	{
		if (shared_info->is_initialized()==false)
		{
			omd::EventProcessor::Parameters::const_iterator it=func_params.begin();
			omd::EventProcessor::Parameters::const_iterator end_it=func_params.end();
			for (;it!=end_it;++it)
			{
				if (strcasecmp(it->get_name(),"CONSTANT")==0 && it->get_value()[0]!=0)
				{
					shared_info->set_constant(atof(it->get_value()) );
					break;
				}
			}
			if (it==end_it)
			{
				shared_info->set_constant(12.0);
			}
		}
	}
};


class MyDataSourceProcessorIfTickGenerator : public omd::UDProcessorGeneric
{
	class IteratableDataSourceInterface : public omd::UDIterableDataSourceInterface
	{
		MyDataSourceProcessorIfTickGenerator &data_source_processor;
		// this functions returns next tick timestamp, which will be propagated when "propagate_additional_event" is called
		// "0" timestamp (i.e. omd::timeval_t(0,0) ) means data source EP has no more ticks to propagate
		virtual omd::timeval_t get_next_tick_date_time(omd::OT_int64 *omd_seq_param)
		{
			*omd_seq_param=0;
			return this->data_source_processor.get_next_tick_date_time();
		}
		public:
		IteratableDataSourceInterface(MyDataSourceProcessorIfTickGenerator &data_source_processor):data_source_processor(data_source_processor)
		{
		}
	};

	struct generated_tick_struct_t
	{
		double double_value;
		char string_value[4];
		double price;
		generated_tick_struct_t(void):double_value(300.00),price(0)
		{
			memcpy(string_value,"AAAA",4);	
		}
	};
	generated_tick_struct_t tick_struct;
	IteratableDataSourceInterface *iterable_datasource_if;
	int num_ticks_to_propagate;
	int num_propagated_ticks;
	omd::timeval_t tick_datetime;
	omd::timeval_t end_datetime;


	virtual omd::TickDescriptor describe_tick(void)
	{
		omd::TickDescriptorForStruct<generated_tick_struct_t> tick_descriptor("udep struct",false);
		TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,double_value);
		TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,string_value);
		TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,price);
		return tick_descriptor;
	}

	virtual bool process_event(omd::Tick const &input_tick,omd::Tick *output_tick,omd::timeval_t &timestamp,int source_index)
	{
		throw omd::Exception("For data source EPs this methods can't be called");
		return false;
	}
	
	virtual void propagate_additional_event(omd::Tick *output_tick,omd::timeval_t &timestamp)
	{
		tick_struct.double_value=20;
		output_tick->set_value(0,tick_struct.double_value);
		int num_written_bytes;
		output_tick->set_value(1,tick_struct.string_value,sizeof(tick_struct.string_value),&num_written_bytes);
		output_tick->set_value("PRICE",tick_struct.price);
		timestamp=this->tick_datetime;

		tick_struct.price += 0.1;
		++this->num_propagated_ticks;
		++this->tick_datetime.tv_sec;
	}

	virtual void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor,int source_index)
	{
	}

	virtual bool done(class omd::Tick *output_tick,omd::timeval_t &timestamp)
	{
		return false;
	}

	virtual bool is_data_source(void) const
	{
		return true;
	}
	
	virtual omd::UDIterableDataSourceInterface *expose_iterable_data_source_interface(void)
	{
		return this->iterable_datasource_if;
	}

	omd::timeval_t get_next_tick_date_time()
	{
		if (this->num_propagated_ticks<this->num_ticks_to_propagate && this->tick_datetime<this->end_datetime)
		{
			return this->tick_datetime;
		}
		return omd::timeval_t(0,0);
	}
	
	public:

	MyDataSourceProcessorIfTickGenerator(omd::timeval_t const & start_datetime,omd::timeval_t const & end_datetime,omd::EventProcessor::Parameters const &func_params):num_ticks_to_propagate(3),num_propagated_ticks(0),iterable_datasource_if(NULL),tick_datetime(start_datetime),end_datetime(end_datetime)
	{
		omd::EventProcessor::Parameters::const_iterator it=func_params.begin();
		omd::EventProcessor::Parameters::const_iterator end_it=func_params.end();
		for (;it!=end_it;++it)
		{
			if (strcmp(it->get_name(),"NUM_TICKS")==0)
			{
				this->num_ticks_to_propagate=atoi(it->get_value());	
				if (this->num_ticks_to_propagate <= 0)
				{
					throw omd::Exception("Value of parameter 'NUM_TICKS' must be a positive integer" );
				}
			}
		}
		this->iterable_datasource_if=new IteratableDataSourceInterface(*this);
	}
	~MyDataSourceProcessorIfTickGenerator()
	{
		delete this->iterable_datasource_if;
	}
};


 
//this UDF is a source, outputs numbers from 1 to 1000
class CounterUDEP : public omd::UDProcessorGeneric
{
	struct tick_struct_t
	{
		int counter;
		tick_struct_t(void):counter(0)
		{
		}
	};

	tick_struct_t tick_struct;
	bool produce_ticks_in_done_method_flag;

	virtual omd::TickDescriptor describe_tick()
	{
		omd::TickDescriptorForStruct<tick_struct_t> tick_descriptor("udep struct",false);
		TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,counter);
		return tick_descriptor;
	}
	virtual void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor,int source_index)
	{
	}

	virtual bool done(class omd::Tick *output_tick,omd::timeval_t &timestamp)
	{
		if (this->produce_ticks_in_done_method_flag==true)
		{
			set_num_additional_events_to_output(1);
		}
		return false;
	}
	virtual void propagate_additional_event(omd::Tick *output_tick,omd::timeval_t &timestamp)
	{
		++tick_struct.counter;
		output_tick->set_value(0,tick_struct.counter);
		if (tick_struct.counter < 1000)
		{
			set_num_additional_events_to_output(1);
		}
	}
	virtual void set_symbol_name(char const *symbol_name_param,omd::timeval_t const & symbol_datetime,int source_index)
	{
		if (this->produce_ticks_in_done_method_flag==false)
		{
			set_num_additional_events_to_output(1);
		}
	}
	virtual bool process_event(omd::Tick const &input_tick,omd::Tick *output_tick,omd::timeval_t &timestamp,int source_index)
	{
		return true;
	}

	virtual bool is_data_source(void) const
	{
		return true;
	}
	public:
	CounterUDEP(omd::EventProcessor::Parameters const &func_params):produce_ticks_in_done_method_flag(false)
	{
		omd::EventProcessor::Parameters::const_iterator it=func_params.begin();
		omd::EventProcessor::Parameters::const_iterator end_it=func_params.end();
		for (;it!=end_it;++it)
		{
			if (strcasecmp(it->get_name(),"PRODUCE_TICKS_IN_DONE_METHOD")==0)
			{
				this->produce_ticks_in_done_method_flag=true;
			}
		}
	}
};

//This UDEP takes two inputs, COLL and TICKS. For every tick from TICKS source, it joins it with every tick that arrived from COLL source. 
//Ticks from the COLL source were serialized only to demonstrate serialization and deserialization. omd::TickCollection is usually a preferred mechanism of storing a collection of ticks in memory. 

class JoinTicksWithCollectionUDEP: public omd::UDProcessorGeneric
{

	typedef std::list<char *> serialized_ticks_t;
	struct tick_struct_t
	{
	};

	int coll_index;
	int ticks_index;
	omd::TickDescriptor *coll_tick_descriptor;
	omd::TickDescriptor *ticks_tick_descriptor;
	serialized_ticks_t coll_ticks;
	serialized_ticks_t::const_iterator coll_ticks_it;
	char *current_tick_serialization_buffer;
	int current_tick_serialization_buffer_size;
	int first_coll_field_index;
	
	virtual void set_source_order_for_source_name(char const *source_name,int source_order)
	{
		if (strcmp(source_name,"COLL")==0)
		{
			this->coll_index=source_order;
		}
		else if (strcmp(source_name,"TICKS")==0)
		{
			this->ticks_index=source_order;
		}
		else
		{
			std::string err_msg="Error in OMD::JoinTicksWithCollectionUDEP: unknown source name, expecting COLL or TICKS: ";
			err_msg+=source_name;
			throw omd::Exception(err_msg.c_str());
		}
	}
	virtual omd::TickDescriptor describe_tick()
	{
		bool track_changes_flag=false; //track_changes_flag value is not used in UDEP, can be either true or false
		return omd::TickDescriptorForStruct<tick_struct_t>("empty struct",track_changes_flag);
	}
	virtual bool should_propagate_ticks(int source_index) const
	{
		return (this->coll_tick_descriptor!=NULL && this->ticks_tick_descriptor!=NULL);
	}
	virtual void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor,int source_index)
	{
		if (source_index==this->coll_index)
		{
			if (this->coll_tick_descriptor!=NULL)
			{
				delete this->coll_tick_descriptor;
			}
			this->coll_tick_descriptor=new omd::TickDescriptor(tick_descriptor);
		}
		else if (source_index==this->ticks_index)
		{
			if (this->ticks_tick_descriptor!=NULL)
			{
				delete this->ticks_tick_descriptor;
			}
			this->ticks_tick_descriptor=new omd::TickDescriptor(tick_descriptor);
		}
		if ( this->ticks_tick_descriptor!=NULL && this->coll_tick_descriptor!=NULL)
		{
			bool track_changes_flag=false; //track_changes_flag value is not used in UDEP, can be either true or false
			omd::TickDescriptorDynamic new_tick_descriptor("",track_changes_flag);
			bool dont_compress_flag=true;
	
			{
				int num_fields=this->ticks_tick_descriptor->get_num_of_fields();
				for (int i=0;i<num_fields;++i)
				{
					omd::TickField const &field=this->ticks_tick_descriptor->get_field(i);
					omd::DataType::data_type_t data_type=field.get_type();
					if (data_type==omd::DataType::TYPE_STRING)
					{
						new_tick_descriptor.add_string_field(field.get_name(),field.get_size(),dont_compress_flag);
					}
					else
					{
						new_tick_descriptor.add_field(field.get_name(),data_type,dont_compress_flag);
					}
				}
			}

			this->first_coll_field_index=this->ticks_tick_descriptor->get_num_of_fields();

			{
				int num_fields=this->coll_tick_descriptor->get_num_of_fields();
				for (int i=0;i<num_fields;++i)
				{
					omd::TickField const &field=this->coll_tick_descriptor->get_field(i);
					omd::DataType::data_type_t data_type=field.get_type();
					std::string field_name="COLL.";
					field_name+=field.get_name();
					if (data_type==omd::DataType::TYPE_STRING)
					{
						new_tick_descriptor.add_string_field(field_name.c_str(),field.get_size(),dont_compress_flag);
					}
					else
					{
						new_tick_descriptor.add_field(field_name.c_str(),data_type,dont_compress_flag);
					}
				}
			}

			bool varlen_fields_present_flag;
			this->current_tick_serialization_buffer_size=this->ticks_tick_descriptor->get_serialized_tick_size(&varlen_fields_present_flag);
			if (varlen_fields_present_flag==true)
			{
				throw omd::Exception("Error in OMD::JoinTicksWithCollectionUDEP: this EP currently does not support variable-length strings");
			}
			delete []this->current_tick_serialization_buffer;
			this->current_tick_serialization_buffer=new char[this->current_tick_serialization_buffer_size];
			
			change_output_tick_descriptor(new_tick_descriptor);
		}
	}
	virtual bool done(class omd::Tick *output_tick,omd::timeval_t &timestamp)
	{
		if (this->coll_index==-1)
		{
			throw omd::Exception("Error in OMD::JoinTicksWithCollectionUDEP: source with name COLL was not connected to this UDEP");
		}
		if (this->ticks_index==-1)
		{
			throw omd::Exception("Error in OMD::JoinTicksWithCollectionUDEP: source with name TICKS was not connected to this UDEP");
		}
		return false;
	}
	virtual bool process_event(omd::Tick const &input_tick,omd::Tick *output_tick,omd::timeval_t &timestamp,int source_index)
	{
		if (source_index==this->coll_index)
		{
			bool varlen_fields_present_flag;
			int serialization_buffer_size=this->coll_tick_descriptor->get_serialized_tick_size(&varlen_fields_present_flag);
			if (varlen_fields_present_flag==true)
			{
				throw omd::Exception("Error in OMD::JoinTicksWithCollectionUDEP: this EP currently does not support variable-length strings");
			}
			char *serialization_buffer=new char[serialization_buffer_size];
			int full_tick_size;
			bool network_byte_order_flag=false;
			input_tick.serialize(*this->coll_tick_descriptor,timestamp,serialization_buffer,serialization_buffer_size,network_byte_order_flag,&full_tick_size);
			this->coll_ticks.push_back(serialization_buffer);
			return false;
		}
		else if (source_index==this->ticks_index)
		{
			if (this->coll_tick_descriptor==NULL)
			{
				return false;
			}
			int full_tick_size;
			bool network_byte_order_flag=false;
			input_tick.serialize(*this->ticks_tick_descriptor,timestamp,this->current_tick_serialization_buffer,this->current_tick_serialization_buffer_size,network_byte_order_flag,&full_tick_size);

			this->coll_ticks_it=this->coll_ticks.begin();
			set_num_additional_events_to_output(this->coll_ticks.size());
		}
		return false;
	}
	virtual void propagate_additional_event(omd::Tick *output_tick,omd::timeval_t &timestamp)
	{
		int tick_serialization_version=this->ticks_tick_descriptor->get_tick_serialization_version();
		if (tick_serialization_version!=1)
		{
			throw omd::Exception("Error in OMD::JoinTicksWithCollectionUDEP: unsupported tick_serialization_version");
		}

		int initial_field_index=0;
		add_all_fields_to_output_tick(output_tick,initial_field_index,this->current_tick_serialization_buffer,*this->ticks_tick_descriptor);	
		initial_field_index=this->first_coll_field_index;
		add_all_fields_to_output_tick(output_tick,initial_field_index,*this->coll_ticks_it,*this->coll_tick_descriptor);	
		++this->coll_ticks_it;
	}

	void add_all_fields_to_output_tick(omd::Tick *output_tick,int initial_field_index,char const *serialization_buffer,omd::TickDescriptor const &tick_descriptor)
	{
		int num_fields=tick_descriptor.get_num_of_fields();
		char const *buffer=serialization_buffer;
		buffer+=12; //skip timestamp, including PICOS part
		for (int i=0;i<num_fields;++i)
		{
			omd::TickField const &field=tick_descriptor.get_field(i);
			omd::DataType::data_type_t data_type=field.get_type();
			switch (data_type)
			{
				case omd::DataType::TYPE_INT8:
				{
					omd::OT_int8 val=*buffer;
					output_tick->set_value(i+initial_field_index,val);
					++buffer;
					break;
				}
				case omd::DataType::TYPE_INT16:
				{
					omd::OT_int16 val;
					memcpy((char*)&val,buffer,sizeof(val));
					output_tick->set_value(i+initial_field_index,val);
					buffer+=sizeof(val);
					break;
				}
				case omd::DataType::TYPE_INT32:
				case omd::DataType::TYPE_UINT32:
				case omd::DataType::TYPE_TIME32:
				case omd::DataType::TYPE_MSEC_DAY_OFFSET:
				{
					omd::OT_int32 val;
					memcpy((char*)&val,buffer,sizeof(val));
					output_tick->set_value(i+initial_field_index,val);
					buffer+=sizeof(val);
					break;
				}
				case omd::DataType::TYPE_INT64:
				case omd::DataType::TYPE_TIME_MSEC64:
				{
					omd::OT_int64 val;
					memcpy((char*)&val,buffer,sizeof(val));
					output_tick->set_value(i+initial_field_index,val);
					buffer+=sizeof(val);
					break;
				}
				case omd::DataType::TYPE_TIME_NSEC64:
				{
					omd::OT_int64 val;
					memcpy((char*)&val,buffer,sizeof(val));
					output_tick->set_nsectime(i+initial_field_index,val);
					buffer+=sizeof(val);
					break;
				}
				case omd::DataType::TYPE_FLOAT:
				{
					omd::OT_float val;
					memcpy((char*)&val,buffer,sizeof(val));
					output_tick->set_value(i+initial_field_index,val);
					buffer+=sizeof(val);
					break;
				}
				case omd::DataType::TYPE_DOUBLE:
				{
					omd::OT_double val;
					memcpy((char*)&val,buffer,sizeof(val));
					output_tick->set_value(i+initial_field_index,val);
					buffer+=sizeof(val);
					break;
				}
				default:
				{
					int num_written_bytes;
					output_tick->set_value(i+initial_field_index,buffer,field.get_size(),&num_written_bytes);
					buffer+=field.get_size();
				}
			}
		}
	}

	public:

	JoinTicksWithCollectionUDEP(omd::EventProcessor::Parameters const &func_params):coll_index(-1),ticks_index(-1),coll_tick_descriptor(NULL),ticks_tick_descriptor(NULL),current_tick_serialization_buffer(NULL),current_tick_serialization_buffer_size(0),first_coll_field_index(-1)
	{
		omd::EventProcessor::Parameters::const_iterator it=func_params.begin();
		omd::EventProcessor::Parameters::const_iterator end_it=func_params.end();
		for (;it!=end_it;++it)
		{
		}
	}

	~JoinTicksWithCollectionUDEP(void)
	{
		delete this->coll_tick_descriptor;
		delete this->ticks_tick_descriptor;

		serialized_ticks_t::iterator it=this->coll_ticks.begin();
		serialized_ticks_t::iterator end_it=this->coll_ticks.end();

		for (;it!=end_it;++it)
		{
			delete []*it;
		}

		delete []this->current_tick_serialization_buffer;
	}
};

//This UDEP adds state keys to its input stream, to allow handling of its output stream by OB_.. EPs
class InjectStateKeys: public omd::UDProcessorGeneric
{
	char ** state_key_fields;
	int num_state_key_fields;
	bool intercept_initialization_ticks;

	struct tick_struct_t
	{
	};
	virtual omd::TickDescriptor describe_tick(void)
	{
		bool track_changes_flag=false; //track_changes_flag value is not used in UDEP, can be either true or false
		omd::TickDescriptorForStruct<tick_struct_t> tick_descriptor("empty struct",track_changes_flag);
		tick_descriptor.set_state_key_fields(this->state_key_fields,this->num_state_key_fields);
		return tick_descriptor;
	}
	virtual bool process_event(class omd::Tick const &input_tick,class omd::Tick *output_tick,omd::timeval_t &timestamp,int source_index)
	{
		return true;
	}
	virtual void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor,int source_index)
	{
	}
	virtual bool can_process_initialization_ticks(void) const
	{
		return true;
	}
	virtual bool can_process_ticks_with_status(void) const
	{
		return true;
	}
	virtual bool process_initialization_event(class omd::Tick const &input_tick,class omd::Tick *output_tick,omd::timeval_t &timestamp,bool *need_more_ticks_flag,int source_index)
	{
		*need_more_ticks_flag=false;
		return (!this->intercept_initialization_ticks);
	}
	virtual bool process_initialization_event_with_status(class omd::Tick const &input_tick,class omd::Tick *output_tick,omd::timeval_t &timestamp,bool *need_more_ticks_flag,int tick_status,int source_index)
	{
		*need_more_ticks_flag=false;
		return (!this->intercept_initialization_ticks);
	}
	virtual bool process_event_with_status(omd::Tick const &input_tick,omd::Tick *output_tick,omd::timeval_t &timestamp,int tick_status,int source_index)
	{
		return true;
	}
	void extract_state_keys(char const *state_keys_str,std::vector<std::string> *state_key_vector)
	{
		char const *tmp_state_keys_str=state_keys_str;
		char const *tmp_state_keys_str2=state_keys_str;
		char const *comma_ptr=strchr(state_keys_str,',');
		while (comma_ptr!=NULL)
		{
			while (isspace(*tmp_state_keys_str))
			{
				++tmp_state_keys_str;
			}	
			if (comma_ptr==tmp_state_keys_str)
			{
				comma_ptr=strchr(comma_ptr+1,',');
				tmp_state_keys_str=comma_ptr+1;
				continue;
			}
			tmp_state_keys_str2=comma_ptr;
			--tmp_state_keys_str2;
			while (isspace(*tmp_state_keys_str2))
			{
				--tmp_state_keys_str2;
			}
			state_key_vector->push_back(std::string(tmp_state_keys_str,tmp_state_keys_str2-tmp_state_keys_str+1));
			tmp_state_keys_str=comma_ptr+1;
			comma_ptr=strchr(comma_ptr+1,',');
		}
		while (isspace(*tmp_state_keys_str))
		{
			++tmp_state_keys_str;
		}	
		int length=strlen(tmp_state_keys_str);
		if (length > 0)
		{
			tmp_state_keys_str2=tmp_state_keys_str+length-1;
			while (isspace(*tmp_state_keys_str2))
			{
				--tmp_state_keys_str2;
			}
			state_key_vector->push_back(std::string(tmp_state_keys_str,tmp_state_keys_str2-tmp_state_keys_str+1));
		}
	}	
	public:

	bool report_interrupted_events(void) const
	{
		return false;
	}
	InjectStateKeys(omd::EventProcessor::Parameters const &func_params): state_key_fields(NULL), num_state_key_fields(0),intercept_initialization_ticks(false)
	{
		omd::EventProcessor::Parameters::const_iterator it=func_params.begin();
		omd::EventProcessor::Parameters::const_iterator end_it=func_params.end();
		for (;it!=end_it;++it)
		{
			if (strcasecmp(it->get_name(),"STATE_KEYS")==0)
			{
				char const *state_keys_str=it->get_value();
				std::vector<std::string> state_key_vector;
				extract_state_keys(state_keys_str,&state_key_vector);
				
				this->state_key_fields=new char *[state_key_vector.size()];
				this->num_state_key_fields=state_key_vector.size();
				for (int i=0;i<this->num_state_key_fields;++i)
				{
					this->state_key_fields[i]=new char[state_key_vector[i].size()+1];
					memcpy(this->state_key_fields[i],state_key_vector[i].c_str(),strlen(state_key_vector[i].c_str())+1);
				}
			}
			else if (strcasecmp(it->get_name(),"INTERCEPT_INITIALIZATION_TICKS")==0 && it->get_value()[0]!=0)
			{
				this->intercept_initialization_ticks=(strcasecmp(it->get_value(),"true")==0);
			}
		}
	}
	~InjectStateKeys(void)
	{
		for (int i=0;i<this->num_state_key_fields;++i)
		{
			delete []this->state_key_fields[i];
		}
		delete []this->state_key_fields;
	}
};

//This UDEP adds demonstrates usage of shared info for sharing data across multiple instances of UDEP node within a single processing thread

class SharedInfoExample: public omd::UDProcessorGeneric
{
public:
	class SharedInfo: public omd::UDProcessorSharedInfo
	{
		bool initialized_flag;
		int shared_value;
		public:

		virtual void destroy(void)
		{
			delete this;
		}
		SharedInfo(void):initialized_flag(false),shared_value(0)
		{
		}
		bool is_initialized(void) const
		{
			return this->initialized_flag;
		}
		int get_shared_value(void) const
		{
			return this->shared_value;
		}
		void set_shared_value(int shared_value_param)
		{
			this->shared_value=shared_value_param;
		}
	};

private:
	struct tick_struct_t
	{
		int shared_value;
		char timezone[20];
		tick_struct_t(void):shared_value(0)
		{
		}
	};
	tick_struct_t tick_struct;

	virtual omd::TickDescriptor describe_tick()
	{
		omd::TickDescriptorForStruct<tick_struct_t> tick_descriptor("udep struct",false);
		TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,shared_value);
		TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,timezone);
		return tick_descriptor;
	}

	virtual void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor,int source_index)
	{
		SharedInfo *shared_info=dynamic_cast<SharedInfo*>(get_shared_info());
		strncpy(this->tick_struct.timezone,shared_info->get_timezone(),sizeof(this->tick_struct.timezone));
		
	}

	virtual bool process_event(class omd::Tick const &input_tick,class omd::Tick *output_tick,omd::timeval_t &timestamp,int source_index)
	{
		SharedInfo *shared_info=dynamic_cast<SharedInfo*>(get_shared_info());
		output_tick->set_value(0,shared_info->get_shared_value());
		int num_written_bytes;
		output_tick->set_value(1,this->tick_struct.timezone,sizeof(this->tick_struct.timezone),&num_written_bytes);
		return true;
	}
	public:

	SharedInfoExample(omd::EventProcessor::Parameters const &func_params,SharedInfoExample::SharedInfo *shared_info)
	{
		omd::EventProcessor::Parameters::const_iterator it=func_params.begin();
		omd::EventProcessor::Parameters::const_iterator end_it=func_params.end();
		for (;it!=end_it;++it)
		{
			if (strcasecmp(it->get_name(),"SHARED_VALUE")==0 && it->get_value()[0]!=0)
			{
				shared_info->set_shared_value(atoi(it->get_value()) );
				break;
			}
			if (it==end_it)
			{
				shared_info->set_shared_value(0);
			}
		}
	}
};
//This UDEP subscribes to and counts initialization ticks (ticks before start time) until it reaches hidden Z tick. This EP is expected to be applied to time series with tick type PRL or OB
class CountTicksAfterZTickUDEP : public omd::UDProcessorGeneric
{
	struct tick_struct_t
	{
		int counter;
		tick_struct_t(void):counter(0)
		{
		}
	};
	tick_struct_t tick_struct;
	bool include_hidden_ticks_flag;
	bool z_tick_found_flag;

	virtual omd::TickDescriptor describe_tick()
	{
		omd::TickDescriptorForStruct<tick_struct_t> tick_descriptor("udep struct",false);
		TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,counter);
		return tick_descriptor;
	}
	virtual void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor,int source_index)
	{
	}

	virtual bool can_process_initialization_ticks(void) const
	{
		return true;
	}

	virtual bool can_process_ticks_with_status(void) const
	{
		return true;
	}

	virtual void process_interrupted_initialization_tick(int source_order)
	{
		throw omd::Exception("Error in OMD::CountTicksAfterZTick: some EP that is a source of OMD::CountTicksAfterZTick intercepts initialization ticks");
	}

	virtual void process_interrupted_initialization_tick_with_status(int status,int source_order)
	{
		throw omd::Exception("Error in OMD::CountTicksAfterZTick: some EP that is a source of OMD::CountTicksAfterZTick intercepts initialization ticks with status");
	}

	virtual void process_interrupted_tick_with_status(int status,int source_order)
	{
		throw omd::Exception("Error in OMD::CountTicksAfterZTick: some EP that is a source of OMD::CountTicksAfterZTick intercepts ticks with status");
	}

	virtual omd::OT_int64 get_initialization_time_sec(void)
	{
		return 86400; //goback up to 1 day
	}

	virtual bool process_initialization_event(class omd::Tick const &input_tick,class omd::Tick *output_tick,omd::timeval_t &timestamp,bool *need_more_ticks_flag,int source_index)
	{
		if (this->z_tick_found_flag==true)
		{
			*need_more_ticks_flag=false;
			return false;
		}
		*need_more_ticks_flag=true;
		++this->tick_struct.counter;
		return false;
	}

	virtual bool process_initialization_event_with_status(class omd::Tick const &input_tick,class omd::Tick *output_tick,omd::timeval_t &timestamp,bool *need_more_ticks_flag,int tick_status,int source_index)
	{
		if (this->z_tick_found_flag==true)
		{
			*need_more_ticks_flag=false;
			return false;
		}
		if (this->include_hidden_ticks_flag==true)
		{
			++this->tick_struct.counter;
		}
		if (tick_status==31) //hidden Z tick
		{
			this->z_tick_found_flag=true;
		}
		*need_more_ticks_flag=!this->z_tick_found_flag;
		return (false);
	}
	virtual bool done(class omd::Tick *output_tick,omd::timeval_t &timestamp)
	{
		if (this->z_tick_found_flag==false)
		{
			throw omd::Exception("Error in OMD::CountTicksAfterZTick: hidden Z tick was not found");
		}
		output_tick->set_value(0,this->tick_struct.counter);
		return true;
	}
	virtual bool process_event_with_status(omd::Tick const &input_tick,omd::Tick *output_tick,omd::timeval_t &timestamp,int tick_status,int source_index)
	{
		if (this->include_hidden_ticks_flag==true)
		{
			++this->tick_struct.counter;
		}
		return false;
	}
	virtual bool process_event(omd::Tick const &input_tick,omd::Tick *output_tick,omd::timeval_t &timestamp,int source_index)
	{
		++this->tick_struct.counter;
		return false;
	}
public:
	CountTicksAfterZTickUDEP(omd::EventProcessor::Parameters const &func_params):include_hidden_ticks_flag(false),z_tick_found_flag(false)
	{
		omd::EventProcessor::Parameters::const_iterator it=func_params.begin();
		omd::EventProcessor::Parameters::const_iterator end_it=func_params.end();
		for (;it!=end_it;++it)
		{
			if (strcasecmp(it->get_name(),"INCLUDE_HIDDEN_TICKS")==0)
			{
				if (strcmp(it->get_value(),"true")==0)
				{
					this->include_hidden_ticks_flag=true;
				}
			}
		}
	}	
};

class MyUDEPProcessor5 : public omd::UDProcessorFilter
{
//This filter outputs trades that are greater than the latest mid quote
	int trd_index;
	int quote_index;
	int ask_price_index;
	int bid_price_index;
	int price_index;
	double current_mid_price;

	virtual bool should_propagate_ticks(int source_index) const
	{
		return (source_index==this->trd_index);
	}

	virtual void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor,int source_index)
	{
		int num_fields=tick_descriptor.get_num_of_fields();
		for (int i=0;i<num_fields;++i)
		{
			omd::TickField field=tick_descriptor.get_field(i);
			if (strcmp(field.get_name(),"ASK_PRICE")==0)
			{
				this->ask_price_index=i;
			}
			else if (strcmp(field.get_name(),"BID_PRICE")==0)
			{
				this->bid_price_index=i;
			}
			else if (strcmp(field.get_name(),"PRICE")==0)
			{
				this->price_index=i;
			}
		}
	}


	virtual bool tick_matches(class omd::Tick const &input_tick,omd::timeval_t const &timestamp,int source_index)
	{
		if (source_index==this->trd_index ) 
		{
			double price=input_tick.get_double(this->price_index);
			if (price <= this->current_mid_price )
			{
				return false;
			}
			else
			{
				return true;
			}
		}
		else if (source_index==this->quote_index)
		{
			double ask_price=input_tick.get_double(this->ask_price_index);
			double bid_price=input_tick.get_double(this->bid_price_index);
			this->current_mid_price=(ask_price+bid_price)/2;
			return false;
		}
		return false;
	}
	virtual void set_source_order_for_source_name(char const *source_name,int source_order)
	{
		if (strcmp(source_name,"TRD")==0)
		{
			this->trd_index=source_order;
		}
		else if (strcmp(source_name,"QTE")==0)
		{
			this->quote_index=source_order;
		}
	}
	public:
	MyUDEPProcessor5(void):trd_index(0),quote_index(1),ask_price_index(-1),bid_price_index(-1),price_index(-1),current_mid_price(-1)
	{
	}
};


class MyUDEPProcessor6 : public omd::UDProcessorGeneric
{
//this UDEP will print closing price, reported as a symbol parameter, next to the trade price, for ticks of type TRD

	struct tick_struct_t
	{
		double closing_price;
		double trade_price;
		tick_struct_t(void):closing_price(-1),trade_price(-1)
		{
		}
	};

	double closing_price;
	int price_index;
	int trd_index;

	virtual omd::TickDescriptor describe_tick(void)
	{
		bool track_changes_flag=false; //track_changes_flag value is not used in UDEP, can be either true or false
		omd::TickDescriptorForStruct<tick_struct_t> tick_descriptor("udep struct",track_changes_flag);
		TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,closing_price);
		TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,trade_price);
		return tick_descriptor;
	}
	virtual void process_symbol_parameters(omd::NameValuePairs const &symbol_params ,int source_index)
	{
		int num_params=symbol_params.size();
		for (int i=0;i<num_params;++i)
		{
			omd::NameValuePair const &name_value_pair=symbol_params.get_name_value_pair(i);
			if (strcmp(name_value_pair.get_name(),"CLOSE")==0)
			{
				this->closing_price=atof(name_value_pair.get_value());		
			}
		}

	}
	virtual bool process_event(class omd::Tick const &input_tick,class omd::Tick *output_tick,omd::timeval_t &timestamp,int source_index)
	{
		if (source_index==this->trd_index)
		{
			output_tick->set_value(0,this->closing_price);
			double trade_price=input_tick.get_double(this->price_index);
			output_tick->set_value(1,trade_price);
		}
		return true;
	}
	virtual void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor,int source_index)
	{
		if (source_index!=this->trd_index)
		{
			return;
		}
		if (this->closing_price == -1)
		{
			throw omd::Exception("Error in OMD::TRD_AND_CLOSE_PRICE: symbol parameters did not contain parameter CLOSE");
		}
		int num_fields=tick_descriptor.get_num_of_fields();
		for (int i=0;i<num_fields;++i)
		{
			omd::TickField field=tick_descriptor.get_field(i);
			if (strcmp(field.get_name(),"PRICE")==0)
			{
				this->price_index=i;
			}
		}
		if (this->price_index < 0)
		{
			throw omd::Exception("Error in OMD::TRD_AND_CLOSE_PRICE: attribute PRICE was not found in tick descriptor");
		}
		if (this->trd_index < 0)
		{
			throw omd::Exception("Error in OMD::TRD_AND_CLOSE_PRICE: none of the sources has type TRD");
		}
	}
	virtual void process_source_tick_type(omd::tick_type_t const &tick_type,int source_order)
	{
		if (strcasecmp("TRD",tick_type.get_tick_type())==0)
		{
			this->trd_index = source_order;
		}
	}

	public:

	MyUDEPProcessor6(void):closing_price(-1),price_index(-1),trd_index(-1)
	{
	}

};
class MyUDEPProcessorSleep: public omd::UDProcessorFilter
{
//propagate each tick after sleeping for specified number of milliseconds
	long sleep_time_msec;

	virtual void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor,int source_index)
	{
	}

	virtual bool tick_matches(class omd::Tick const &input_tick,omd::timeval_t const &timestamp,int source_index)
	{
		flush_output();
		sleep_milli(this->sleep_time_msec);
		return true;
	}
	public:

	MyUDEPProcessorSleep(omd::EventProcessor::Parameters const &func_params):sleep_time_msec(0)
	{
		omd::EventProcessor::Parameters::const_iterator it=func_params.begin();
		omd::EventProcessor::Parameters::const_iterator end_it=func_params.end();
		for (;it!=end_it;++it)
		{
			if (strcmp(it->get_name(),"SLEEP_TIME_MSEC")==0)
			{
				this->sleep_time_msec=atol(it->get_value());
			}
		}
	}
};

class MyUDEPProcessorTickChangesItsTD: public omd::UDProcessorGeneric
{
	int num_processed_events;
	struct tick_struct1_t
	{
		double double_value1;
		double double_value2;
		tick_struct1_t(void):double_value1(100.00),double_value2(200.00)
		{
		}
	};
	struct tick_struct2_t
	{
		double double_value1;
		tick_struct2_t(void):double_value1(300.00)
		{
		}
	};
		
	virtual omd::TickDescriptor describe_tick(void)
	{
		bool track_changes_flag=false; //track_changes_flag value is not used in UDEP, can be either true or false
		omd::TickDescriptorForStruct<tick_struct1_t> tick_descriptor("one-field struct",track_changes_flag);
		return tick_descriptor;
	}
	virtual void propagate_changed_output_tick_descriptor(void)
	{
		if (this->num_processed_events%2==0)
		{
			bool track_changes_flag=false; //track_changes_flag value is not used in UDEP, can be either true or false
			omd::TickDescriptorForStruct<tick_struct1_t> tick_descriptor("one-field struct",track_changes_flag);
			TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,double_value1);
			TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,double_value2);
			change_output_tick_descriptor(tick_descriptor);
		}
		else
		{
			bool track_changes_flag=false; //track_changes_flag value is not used in UDEP, can be either true or false
			omd::TickDescriptorForStruct<tick_struct2_t> tick_descriptor("two-field struct",track_changes_flag);
			TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,double_value1);
			change_output_tick_descriptor(tick_descriptor);
		}
	}
	virtual bool process_event(omd::Tick const &input_tick,omd::Tick *output_tick,omd::timeval_t &timestamp,int source_index)
	{
		set_num_additional_events_to_output(1);
		request_tick_descriptor_change();
		return false;
	}
	virtual void propagate_additional_event(omd::Tick *output_tick,omd::timeval_t &timestamp)
	{
		if (this->num_processed_events%2==0)
		{
			output_tick->set_value(0,this->num_processed_events);
			output_tick->set_value(1,2*this->num_processed_events);
		}
		else
		{
			output_tick->set_value(0,this->num_processed_events);
		}
		++this->num_processed_events;
	}
	virtual void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor,int source_index)
	{
	}
	public:

	MyUDEPProcessorTickChangesItsTD(omd::EventProcessor::Parameters const &func_params):num_processed_events(0)
	{
	}
};

class MyUDEPProcessorFrequentTDChanges: public omd::UDProcessorGeneric
{
	int num_processed_events;

	struct tick_struct1_t
	{
		double double_value1;
		double double_value2;
		tick_struct1_t(void):double_value1(100.00),double_value2(200.00)
		{
		}
		
	};
	struct tick_struct2_t
	{
		double double_value1;
		tick_struct2_t(void):double_value1(300.00)
		{
		}
	};
	virtual omd::TickDescriptor describe_tick(void)
	{
		bool track_changes_flag=false; //track_changes_flag value is not used in UDEP, can be either true or false
		omd::TickDescriptorForStruct<tick_struct1_t> tick_descriptor("one-field struct",track_changes_flag);
		TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,double_value1);
		TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,double_value2);
		return tick_descriptor;
	}
	virtual void propagate_changed_output_tick_descriptor(void)
	{
		if (this->num_processed_events%2==0)
		{
			bool track_changes_flag=false; //track_changes_flag value is not used in UDEP, can be either true or false
			omd::TickDescriptorForStruct<tick_struct1_t> tick_descriptor("one-field struct",track_changes_flag);
			TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,double_value1);
			TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,double_value2);
			change_output_tick_descriptor(tick_descriptor);
		}
		else
		{
			bool track_changes_flag=false; //track_changes_flag value is not used in UDEP, can be either true or false
			omd::TickDescriptorForStruct<tick_struct2_t> tick_descriptor("two-field struct",track_changes_flag);
			TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,double_value1);
			change_output_tick_descriptor(tick_descriptor);
		}
	}
	virtual bool process_event(omd::Tick const &input_tick,omd::Tick *output_tick,omd::timeval_t &timestamp,int source_index)
	{
		if (this->num_processed_events%2==0)
		{
			output_tick->set_value(0,this->num_processed_events);
			output_tick->set_value(1,2*this->num_processed_events);
		}
		else
		{
			output_tick->set_value(0,this->num_processed_events);
		}
		if (this->num_processed_events == 10)
		{
			//an example of producing per-symbol errors
			bool ticks_may_follow_flag=true;
			report_symbol_error(omd::SymbolError::GENERIC_WARNING,"sample warning message",ticks_may_follow_flag);
		}
		++this->num_processed_events;
		request_tick_descriptor_change();
		return true;
	}
	virtual void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor,int source_index)
	{
	}
	public:

	MyUDEPProcessorFrequentTDChanges(omd::EventProcessor::Parameters const &func_params):num_processed_events(0)
	{
	}
};
class MyUDEPProcessorTimerEventHandling: public omd::UDProcessorGeneric
{
	struct tick_struct_t
	{
	};

	omd::TickCollection tick_collection;
	bool tick_transmission_as_additional_ticks_flag;

	virtual omd::TickDescriptor describe_tick(void)
	{
		bool track_changes_flag=false; //track_changes_flag value is not used in UDEP, can be either true or false
		return omd::TickDescriptorForStruct<tick_struct_t>("empty struct",track_changes_flag);
	}

	public:

	virtual void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor,int source_index)
	{
		change_output_tick_descriptor(tick_descriptor);
	}

	virtual bool process_event(omd::Tick const &input_tick,omd::Tick *output_tick,omd::timeval_t &timestamp,int source_index)
	{
		this->tick_collection.add_tick(input_tick,timestamp);
		return false;
	}

	virtual void propagate_additional_event(omd::Tick *output_tick,omd::timeval_t &timestamp)
	{
		omd::TickCollection::iterator it=this->tick_collection.begin();
		omd::TickCollection::CollectionTick collection_tick=*it;
		output_tick->copy_values(collection_tick);
		timestamp=collection_tick.get_time();
		this->tick_collection.erase(it);
	}

	virtual bool done(class omd::Tick *output_tick,omd::timeval_t &timestamp)
	{
		if (tick_transmission_as_additional_ticks_flag==true)
		{
			set_num_additional_events_to_output(this->tick_collection.size());
		}
		else
		{
			omd::TickCollection::iterator it=this->tick_collection.begin();
			omd::TickCollection::iterator end_it=this->tick_collection.end();
			for (;it!=end_it;++it)
			{
				omd::TickCollection::CollectionTick collection_tick=*it;
				submit_output_tick(collection_tick,collection_tick.get_time());
			}
			this->tick_collection.clear();
		}	
		return false;
	}

	virtual int get_max_introduced_delay_msec(void) const
	{
		return 2000; //delay is by frequency of hearbeats, which should come at least once a second. To allow for delay in sending out a heartbeat, setting max_introduced_delay to 2 seconds
	}

	virtual bool introduces_delay(void) const
	{
		return true;
	}

	virtual void process_timer_event(omd::timeval_t &timestamp,int *time_msec_till_next_timer_event,int source_index)
	{
		if (tick_transmission_as_additional_ticks_flag==true)
		{
			set_num_additional_events_to_output(this->tick_collection.size());
		}
		else
		{
			omd::TickCollection::iterator it=this->tick_collection.begin();
			omd::TickCollection::iterator end_it=this->tick_collection.end();
			for (;it!=end_it;++it)
			{
				omd::TickCollection::CollectionTick collection_tick=*it;
				submit_output_tick(collection_tick,collection_tick.get_time());
			}
			this->tick_collection.clear();
		}
		*time_msec_till_next_timer_event=1000;
	}

	MyUDEPProcessorTimerEventHandling(omd::EventProcessor::Parameters const &func_params):tick_transmission_as_additional_ticks_flag(false)
	{
		omd::EventProcessor::Parameters::const_iterator it=func_params.begin();
		omd::EventProcessor::Parameters::const_iterator end_it=func_params.end();
		for (;it!=end_it;++it)
		{
			if (strcmp(it->get_name(),"TICK_SUBMISSION_METHOD")==0)
			{
				if (strcasecmp(it->get_value(),"DIRECT")==0)
				{
					this->tick_transmission_as_additional_ticks_flag=false;
				}
				else if (strcasecmp(it->get_value(),"AS_ADDITIONAL_TICKS")==0)
				{
					this->tick_transmission_as_additional_ticks_flag=true;
				}
			}
		}
	}
};
class DelayUDEP: public omd::UDProcessorGeneric
{
//this UDEP will add increase timestamp od each tick by <delay_msec>

	long delay_msec;
	omd::timeval_t end_datetime;

	struct tick_struct_t
	{
	};
	virtual omd::TickDescriptor describe_tick(void)
	{
		bool track_changes_flag=false; //track_changes_flag value is not used in UDEP, can be either true or false
		return omd::TickDescriptorForStruct<tick_struct_t>("empty struct",track_changes_flag);
	}
	virtual bool introduces_delay(void) const
	{
		return true;
	}
	virtual bool process_event(class omd::Tick const &input_tick,class omd::Tick *output_tick,omd::timeval_t &timestamp,int source_index)
	{
		long tv_usec=timestamp.tv_usec+delay_msec%1000*1000;
		timestamp.tv_sec+=this->delay_msec/1000+tv_usec/1000000;
		timestamp.tv_usec=tv_usec%1000000;

		if (!(timestamp < end_datetime))
		{
			return false;
		}
		return true;
		
	}
	virtual void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor,int source_index)
	{
	}
	public:
	DelayUDEP(omd::EventProcessor::Parameters const &func_params,omd::timeval_t const & end_datetime):delay_msec(0),end_datetime(end_datetime)
	{
		omd::EventProcessor::Parameters::const_iterator it=func_params.begin();
		omd::EventProcessor::Parameters::const_iterator end_it=func_params.end();
		for (;it!=end_it;++it)
		{
			if (strcmp(it->get_name(),"DELAY_MSEC")==0)
			{
				this->delay_msec=atol(it->get_value());
			}
		}
	}

};
class PriceMultiplierUDEP: public omd::UDProcessorGeneric
{
//this UDEP will output the tick that is identical to the input tick, except price field will be modified

	double multiplier;
	int price_index;

	struct tick_struct_t
	{
	};
	virtual omd::TickDescriptor describe_tick(void)
	{
		bool track_changes_flag=false; //track_changes_flag value is not used in UDEP, can be either true or false
		return omd::TickDescriptorForStruct<tick_struct_t>("empty struct",track_changes_flag);
	}
	public:
	PriceMultiplierUDEP(omd::EventProcessor::Parameters const &func_params):multiplier(1),price_index(-1)
	{
		omd::EventProcessor::Parameters::const_iterator it=func_params.begin();
		omd::EventProcessor::Parameters::const_iterator end_it=func_params.end();
		for (;it!=end_it;++it)
		{
			if (strcmp(it->get_name(),"Multiplier")==0)
			{
				this->multiplier=atof(it->get_value());
			}
		}
	}
	virtual bool process_event(omd::Tick const &input_tick,omd::Tick *output_tick,omd::timeval_t &timestamp,int source_index)
	{
		output_tick->copy_values(input_tick);
		double price=input_tick.get_double(this->price_index);
		output_tick->set_value(this->price_index,this->multiplier*price);
		return true;
	}
	virtual void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor,int source_index)
	{
		int num_fields=tick_descriptor.get_num_of_fields();
		for (int i=0;i<num_fields;++i)
		{
			omd::TickField field=tick_descriptor.get_field(i);
			if (strcasecmp(field.get_name(),"PRICE")==0)
			{
				this->price_index=i;
				break;
			}
		}
		if (this->price_index==-1)
		{
			throw omd::Exception("Error in OMD::PRICE_MULTIPLIER :PRICE attribute not found in input ticks");
		}	
		change_output_tick_descriptor(tick_descriptor);
	}
};

class ChangeVarstringFieldUDEP: public omd::UDProcessorGeneric
{
//this UDEP will output the tick that is identical to the input tick, except varstring field will be modified

	char value_buf[100];
	char current_letter;
	int varstring_field_index;
	std::string varstring_field_name;

	struct tick_struct_t
	{
	};
	virtual omd::TickDescriptor describe_tick(void)
	{
		bool track_changes_flag=false; //track_changes_flag value is not used in UDEP, can be either true or false
		return omd::TickDescriptorForStruct<tick_struct_t>("empty struct",track_changes_flag);
	}

	public:

	virtual void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor,int source_index)
	{
		int num_fields=tick_descriptor.get_num_of_fields();
		for (int i=0;i<num_fields;++i)
		{
			omd::TickField field=tick_descriptor.get_field(i);
			if (strcasecmp(field.get_name(),this->varstring_field_name.c_str())==0)
			{
				this->varstring_field_index=i;
				break;
			}
		}
		if (this->varstring_field_index==-1)
		{
			std::string err_msg="Error in OMD::CHANGE_VARSTRING_FIELD: ";
			err_msg+=this->varstring_field_name;
			err_msg+="  attribute not found in input ticks";
			throw omd::Exception(err_msg.c_str());
		}	
		change_output_tick_descriptor(tick_descriptor);
	}

	virtual bool process_event(omd::Tick const &input_tick,omd::Tick *output_tick,omd::timeval_t &timestamp,int source_index)
	{
		output_tick->copy_values(input_tick);
		int num_written_bytes;
		for (int i=0;i<this->current_letter-'A'+1;++i)
		{
			this->value_buf[i]=this->current_letter;
		}
		output_tick->set_value(this->varstring_field_index,this->value_buf,this->current_letter-'A'+1,&num_written_bytes);
		++this->current_letter;
		if (this->current_letter > 'Z')
		{
			this->current_letter='A';
		}
		return true;
	}

	ChangeVarstringFieldUDEP(omd::EventProcessor::Parameters const &func_params):current_letter('A'),varstring_field_index(-1)
	{
		omd::EventProcessor::Parameters::const_iterator it=func_params.begin();
		omd::EventProcessor::Parameters::const_iterator end_it=func_params.end();
		for (;it!=end_it;++it)
		{
			if (strcmp(it->get_name(),"VARSTRING_FIELD_NAME")==0)
			{
				this->varstring_field_name=it->get_value();
				break;
			}
		}
		if (this->varstring_field_name.empty())
		{
			throw omd::Exception("Error in OMD::CHANGE_VARSTRING_FIELD: parameter VARSTRING_FIELD_NAME was not specified");
		}
	}
};

class SkipBadTickUDEP: public omd::UDProcessorGeneric
{
//this UDEP will eliminate the ticks in which value of FIELD parameter differs from the neighboring ticks JUMP_THRESHOLD times or more

	struct sample_price_t
	{
		double price;
		int num_violations;
		int num_comparisons;
		sample_price_t(void):price(0),num_violations(0),num_comparisons(0)
		{
		}
	};

	typedef std::vector<sample_price_t> sample_prices_t;

	omd::TickCollection tick_collection;
	int num_ticks_in_sample;

	omd::TickCollection::iterator first_sample_tick_iterator;
	int first_sample_tick_index;
	sample_prices_t sample_prices;
	int num_ticks_with_violations;
	double jump_threshold;
	double prev_price;
	std::string price_field_name;
	int price_attribute_index;
	
	struct tick_struct_t
	{
	};

	void update_violation_counts(sample_price_t *sample_price)
	{
		double price=sample_price->price;
		int num_violations=0;
		int num_comparisons=0;
		sample_prices_t::iterator it=this->sample_prices.begin();
		sample_prices_t::iterator end_it=this->sample_prices.end();
		for (;it!=end_it;++it)
		{
			if (my_isnan(it->price))
			{
				if (it->num_violations==0)
				{
					++this->num_ticks_with_violations;
				}
				++(it->num_violations);
				++(it->num_comparisons);
			}
			else if (!my_isnan(price))
			{
				if (it->price/price >= this->jump_threshold || price/it->price >= this->jump_threshold)
				{
					if (it->num_violations==0)
					{
						++this->num_ticks_with_violations;
					}
					++(it->num_violations);
					++(it->num_comparisons);
					++num_violations;
				}
				++num_comparisons;
			}
			else
			{
				++num_violations;
				++num_comparisons;
			}
		}
		sample_price->num_violations=num_violations;
		sample_price->num_comparisons=num_comparisons;
	}


	virtual bool introduces_delay(void) const
	{
		return true;
	}

	virtual omd::TickDescriptor describe_tick(void)
	{
		bool track_changes_flag=false; //track_changes_flag value is not used in UDEP, can be either true or false
		return omd::TickDescriptorForStruct<tick_struct_t>("empty struct",track_changes_flag);
	}
	public:
	SkipBadTickUDEP(omd::EventProcessor::Parameters const &func_params):num_ticks_in_sample(10),first_sample_tick_index(0),num_ticks_with_violations(0),jump_threshold(2),prev_price(-1),price_attribute_index(-1)
	{
		omd::EventProcessor::Parameters::const_iterator it=func_params.begin();
		omd::EventProcessor::Parameters::const_iterator end_it=func_params.end();
		for (;it!=end_it;++it)
		{
			if (strcmp(it->get_name(),"JUMP_THRESHOLD")==0)
			{
				this->jump_threshold=atof(it->get_value());
			}
			if (strcmp(it->get_name(),"FIELD")==0)
			{
				this->price_field_name=it->get_value();
			}
		}
		if (this->price_field_name.size()==0)
		{
			throw omd::Exception("Error in OMD::SKIP_BAD_TICK: parameter FIELD was not specified");
		}
		if (this->jump_threshold == 0)
		{
			throw omd::Exception("Error in OMD::SKIP_BAD_TICK: parameter JUMP_THRESHOLD was not specified");
		}
	}
	virtual bool process_event(omd::Tick const &input_tick,omd::Tick *output_tick,omd::timeval_t &timestamp,int source_index)
	{
		double price=input_tick.get_double(this->price_attribute_index);

		int sample_size=this->sample_prices.size();
		sample_price_t *sample_price;

		if (sample_size==this->num_ticks_in_sample)
		{
			sample_price=&this->sample_prices[this->first_sample_tick_index];
			if ( sample_price->num_violations < (sample_price->num_comparisons+1)/2 || sample_price->num_violations==0)
			{
				omd::TickCollection::CollectionTick collection_tick=*first_sample_tick_iterator;
				//just to test get_num_of_fields
				int num_fields=collection_tick.get_num_of_fields();
				submit_output_tick(collection_tick,collection_tick.get_time());
			}
			if (sample_price->num_violations > 0)
			{
				--this->num_ticks_with_violations;
			}
			this->tick_collection.insert_tick(first_sample_tick_iterator,input_tick,timestamp);	
			omd::TickCollection::iterator remove_it=first_sample_tick_iterator;
			++first_sample_tick_iterator;
			this->tick_collection.erase(remove_it);

			if (first_sample_tick_iterator==this->tick_collection.end())
			{
				first_sample_tick_iterator=this->tick_collection.begin();
			}
			++first_sample_tick_index;
			if (first_sample_tick_index==this->num_ticks_in_sample)
			{
				first_sample_tick_index=0;
			}
		}	
		else
		{
			this->tick_collection.add_tick(input_tick,timestamp);
			sample_price=&(*this->sample_prices.insert(this->sample_prices.end(),sample_price_t()) );
			if (sample_size==0)
			{
				first_sample_tick_iterator=this->tick_collection.begin();
			}
		}
		sample_price->price=price;
		sample_price->num_violations=0;
		if (my_isnan(price))
		{
			update_violation_counts(sample_price);
		}
		else if (this->num_ticks_with_violations==0)
		{
			if (! my_isnan(this->prev_price))
			{
				if (price / this->prev_price >= this->jump_threshold || this->prev_price / price >=this->jump_threshold)
				{
					update_violation_counts(sample_price);
				}
			}
		}
		else
		{
			update_violation_counts(sample_price);
		}
		this->prev_price=price;

		return false;
	}

	virtual void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor,int source_index)
	{
		int num_fields=tick_descriptor.get_num_of_fields();
		for (int i=0;i<num_fields;++i)
		{
			omd::TickField field=tick_descriptor.get_field(i);
			if (strcasecmp(field.get_name(),this->price_field_name.c_str())==0)
			{
				this->price_attribute_index=i;
				break;
			}
		}
		if (this->price_attribute_index==-1)
		{
			throw omd::Exception("Error in OMD::SKIP_BAD_TICK: attribute specified by parameter FIELD not found in input ticks");
		}	
		change_output_tick_descriptor(tick_descriptor);
	}
	virtual bool done(class omd::Tick *output_tick,omd::timeval_t &timestamp)
	{
		int num_ticks_to_propagate=this->sample_prices.size();
		for (int i=0;i<num_ticks_to_propagate;++i)
		{
			if ( this->sample_prices[this->first_sample_tick_index].num_violations < (this->sample_prices[this->first_sample_tick_index].num_comparisons+1)/2 || this->sample_prices[this->first_sample_tick_index].num_violations==0)
			{
				omd::TickCollection::CollectionTick collection_tick=*first_sample_tick_iterator;
				//just to test get_num_of_fields
				int num_fields=collection_tick.get_num_of_fields();
				submit_output_tick(collection_tick,collection_tick.get_time());
			}
			++first_sample_tick_iterator;
			if (first_sample_tick_iterator==this->tick_collection.end())
			{
				first_sample_tick_iterator=this->tick_collection.begin();
			}
			++first_sample_tick_index;
			if (first_sample_tick_index==this->num_ticks_in_sample)
			{
				first_sample_tick_index=0;
			}
		}
		return false;
	}
};

class SkipBadTickFilterUDEP: public omd::UDProcessorFilter
{
//this UDEP will eliminate the ticks in which value of FIELD parameter differs from the neighboring ticks JUMP_THRESHOLD times or more
//It is identical to SkipBadTickFilterUDEP, except it is implemented as a filter

	struct sample_price_t
	{
		double price;
		int num_violations;
		int num_comparisons;
		sample_price_t(void):price(0),num_violations(0),num_comparisons(0)
		{
		}
	};

	typedef std::vector<sample_price_t> sample_prices_t;

	omd::TickCollection tick_collection;
	int num_ticks_in_sample;

	omd::TickCollection::iterator first_sample_tick_iterator;
	int first_sample_tick_index;
	sample_prices_t sample_prices;
	int num_ticks_with_violations;
	double jump_threshold;
	double prev_price;
	std::string price_field_name;
	int price_attribute_index;
	bool discard_on_match_flag;
	
	struct tick_struct_t
	{
	};

	void update_violation_counts(sample_price_t *sample_price)
	{
		double price=sample_price->price;
		int num_violations=0;
		int num_comparisons=0;
		sample_prices_t::iterator it=this->sample_prices.begin();
		sample_prices_t::iterator end_it=this->sample_prices.end();
		for (;it!=end_it;++it)
		{
			if (my_isnan(it->price))
			{
				if (it->num_violations==0)
				{
					++this->num_ticks_with_violations;
				}
				++(it->num_violations);
				++(it->num_comparisons);
			}
			else if (!my_isnan(price))
			{
				if (it->price/price >= this->jump_threshold || price/it->price >= this->jump_threshold)
				{
					if (it->num_violations==0)
					{
						++this->num_ticks_with_violations;
					}
					++(it->num_violations);
					++(it->num_comparisons);
					++num_violations;
				}
				++num_comparisons;
			}
			else
			{
				++num_violations;
				++num_comparisons;
			}
		}
		sample_price->num_violations=num_violations;
		sample_price->num_comparisons=num_comparisons;
	}


	virtual bool introduces_delay(void) const
	{
		return true;
	}

	public:
	SkipBadTickFilterUDEP(omd::EventProcessor::Parameters const &func_params):num_ticks_in_sample(10),first_sample_tick_index(0),num_ticks_with_violations(0),jump_threshold(2),prev_price(-1),price_attribute_index(-1),discard_on_match_flag(false)
	{
		omd::EventProcessor::Parameters::const_iterator it=func_params.begin();
		omd::EventProcessor::Parameters::const_iterator end_it=func_params.end();
		for (;it!=end_it;++it)
		{
			if (strcmp(it->get_name(),"JUMP_THRESHOLD")==0)
			{
				this->jump_threshold=atof(it->get_value());
			}
			else if (strcmp(it->get_name(),"FIELD")==0)
			{
				this->price_field_name=it->get_value();
			}
			else if (strcmp(it->get_name(),"DISCARD_ON_MATCH")==0)
			{
				this->discard_on_match_flag=(strcasecmp(it->get_value(),"true")==0);
				if (this->discard_on_match_flag==true)
				{
					throw omd::Exception("Error in OMD::SKIP_BAD_TICK_FILTER: parameter DISCARD_ON_MATCH is set to TRUE. Propagation of mismatched ticks is not currently supported by this UDEP");
				}
			}
		}
		if (this->price_field_name.size()==0)
		{
			throw omd::Exception("Error in OMD::SKIP_BAD_TICK_FILTER: parameter FIELD was not specified");
		}
		if (this->jump_threshold == 0)
		{
			throw omd::Exception("Error in OMD::SKIP_BAD_TICK_FILTER: parameter JUMP_THRESHOLD was not specified");
		}
	}
	virtual bool tick_matches(class omd::Tick const &input_tick,omd::timeval_t const &timestamp,int source_index)
	{
		double price=input_tick.get_double(this->price_attribute_index);

		int sample_size=this->sample_prices.size();
		sample_price_t *sample_price;

		if (sample_size==this->num_ticks_in_sample)
		{
			sample_price=&this->sample_prices[this->first_sample_tick_index];
			if ( sample_price->num_violations < (sample_price->num_comparisons+1)/2 || sample_price->num_violations==0)
			{
				omd::TickCollection::CollectionTick collection_tick=*first_sample_tick_iterator;
				//just to test get_num_of_fields
				int num_fields=collection_tick.get_num_of_fields();
				submit_output_tick(collection_tick,collection_tick.get_time());
			}
			if (sample_price->num_violations > 0)
			{
				--this->num_ticks_with_violations;
			}
			this->tick_collection.insert_tick(first_sample_tick_iterator,input_tick,timestamp);	
			omd::TickCollection::iterator remove_it=first_sample_tick_iterator;
			++first_sample_tick_iterator;
			this->tick_collection.erase(remove_it);

			if (first_sample_tick_iterator==this->tick_collection.end())
			{
				first_sample_tick_iterator=this->tick_collection.begin();
			}
			++first_sample_tick_index;
			if (first_sample_tick_index==this->num_ticks_in_sample)
			{
				first_sample_tick_index=0;
			}
		}	
		else
		{
			this->tick_collection.add_tick(input_tick,timestamp);
			sample_price=&(*this->sample_prices.insert(this->sample_prices.end(),sample_price_t()) );
			if (sample_size==0)
			{
				first_sample_tick_iterator=this->tick_collection.begin();
			}
		}
		sample_price->price=price;
		sample_price->num_violations=0;
		if (my_isnan(price))
		{
			update_violation_counts(sample_price);
		}
		else if (this->num_ticks_with_violations==0)
		{
			if (! my_isnan(this->prev_price))
			{
				if (price / this->prev_price >= this->jump_threshold || this->prev_price / price >=this->jump_threshold)
				{
					update_violation_counts(sample_price);
				}
			}
		}
		else
		{
			update_violation_counts(sample_price);
		}
		this->prev_price=price;

		return false;
	}

	virtual void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor,int source_index)
	{
		int num_fields=tick_descriptor.get_num_of_fields();
		for (int i=0;i<num_fields;++i)
		{
			omd::TickField field=tick_descriptor.get_field(i);
			if (strcasecmp(field.get_name(),this->price_field_name.c_str())==0)
			{
				this->price_attribute_index=i;
				break;
			}
		}
		if (this->price_attribute_index==-1)
		{
			throw omd::Exception("Error in OMD::SKIP_BAD_TICK_FILTER: attribute specified by parameter FIELD not found in input ticks");
		}	
	}
	virtual void done (void)
	{
		int num_ticks_to_propagate=this->sample_prices.size();
		for (int i=0;i<num_ticks_to_propagate;++i)
		{
			if ( this->sample_prices[this->first_sample_tick_index].num_violations < (this->sample_prices[this->first_sample_tick_index].num_comparisons+1)/2 || this->sample_prices[this->first_sample_tick_index].num_violations==0)
			{
				omd::TickCollection::CollectionTick collection_tick=*first_sample_tick_iterator;
				//just to test get_num_of_fields
				int num_fields=collection_tick.get_num_of_fields();
				submit_output_tick(collection_tick,collection_tick.get_time());
			}
			++first_sample_tick_iterator;
			if (first_sample_tick_iterator==this->tick_collection.end())
			{
				first_sample_tick_iterator=this->tick_collection.begin();
			}
			++first_sample_tick_index;
			if (first_sample_tick_index==this->num_ticks_in_sample)
			{
				first_sample_tick_index=0;
			}
		}
	}
};


class MyOBUDEPProcessorVwap : public omd::UDProcessorForOBAggrs
{
	struct tick_struct_t
	{
		double sell_vwap;
		int sell_volume;
		double buy_vwap;
		int buy_volume;
		tick_struct_t(void):sell_vwap(0.0), sell_volume(0), buy_vwap(0.0), buy_volume(0)
		{
		}
	};
	tick_struct_t tick_struct;

	virtual omd::TickDescriptor describe_tick()
	{
		omd::TickDescriptorForStruct<tick_struct_t> tick_descriptor("udep struct",false);
		TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,sell_vwap);
		TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,sell_volume);
		TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,buy_vwap);
		TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,buy_volume);

		return tick_descriptor;
	}

	virtual void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor,int source_index)
	{
	}

	virtual void finalize_calculations(class omd::Tick *output_tick,omd::timeval_t const &timestamp)
	{
		this->tick_struct=tick_struct_t();

		// compute for sell side
		SellBookIterator sell_book_it=get_sell_iterator_begin();
		SellBookIterator sell_book_it_end=get_sell_iterator_end();

		for (;sell_book_it!=sell_book_it_end;++sell_book_it)
		{
			double price=sell_book_it.get_price();
			omd::OT_int64 size=sell_book_it.get_aggregated_info().size;
			tick_struct.sell_vwap += price * size;
			tick_struct.sell_volume += size;
		}



		// compute for buy side
		BuyBookIterator buy_book_it=get_buy_iterator_begin();
		BuyBookIterator buy_book_it_end=get_buy_iterator_end();
		for (;buy_book_it!=buy_book_it_end;++buy_book_it)
		{
			double price=buy_book_it.get_price();
			omd::OT_int64 size=buy_book_it.get_aggregated_info().size;
			tick_struct.buy_vwap += price * size;
			tick_struct.buy_volume += size;
		}


		output_tick->set_value(0, tick_struct.sell_volume != 0 ? (tick_struct.sell_vwap / tick_struct.sell_volume) : 0.0);
		output_tick->set_value(1, tick_struct.sell_volume);
		output_tick->set_value(2, tick_struct.buy_volume != 0 ? (tick_struct.buy_vwap / tick_struct.buy_volume) : 0.0);
		output_tick->set_value(3, tick_struct.buy_volume);
	}


	virtual void reset()
	{
		this->tick_struct=tick_struct_t();
	}

	public:
	MyOBUDEPProcessorVwap(void)
	{
		reset();
	}
};


class MyOBUDEPProcessorSnapshot : public omd::UDProcessorForOBAggrs
{
	struct aggregated_book_entry_t
	{
		omd::OT_double price;
		omd::OT_int64 size;
		omd::OT_int64 update_datetime;
		omd::OT_int64 last_reported_size;
		omd::OT_int16 level;
		omd::OT_int8 side;
	};
	SellBookIterator sell_book_it,sell_book_it_end;
	BuyBookIterator buy_book_it,buy_book_it_end;
	int level_field_id;
	int update_time_field_id;
	omd::OT_int16 book_level;
	int current_book_side;
	double last_price;


	virtual omd::TickDescriptor describe_tick()
	{
		omd::TickDescriptorForStruct<aggregated_book_entry_t> tick_descriptor("ob_udep_aggreaged_book_entry_td",false);
		TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,price);
		TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,size);
		TICK_DESCRIPTOR_ADD_FIELD_WITH_TYPE(tick_descriptor,update_datetime,omd::DataType::TYPE_TIME_NSEC64);
		TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,last_reported_size);
		TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,level);
		TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor,side);

		return tick_descriptor;
	}

	virtual void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor,int source_index)
	{
		if (this->is_aggregated_book()==false)
		{
			omd::TickDescriptorDynamic new_td("UDEP_OB_SNAPSHOT_TD",false);
			bool dont_compress_flag=true;
			int num_fields=tick_descriptor.get_num_of_fields();
			int i=0;
			for (i=0;i<num_fields;++i)
			{
				omd::TickField const &field=tick_descriptor.get_field(i);
				omd::DataType::data_type_t data_type=field.get_type();
				if (data_type==omd::DataType::TYPE_STRING)
				{
					new_td.add_string_field(field.get_name(),field.get_size(),dont_compress_flag);
				}
				else
				{
					new_td.add_field(field.get_name(),data_type,dont_compress_flag);
				}
			}

			new_td.add_field("LEVEL",omd::DataType::TYPE_INT16,dont_compress_flag);
			this->level_field_id=num_fields;
			new_td.add_field("UPDATE_TIME",omd::DataType::TYPE_TIME_NSEC64,dont_compress_flag);
			this->update_time_field_id=num_fields+1;

			this->change_output_tick_descriptor(new_td);
		}
	}

	virtual void finalize_calculations(class omd::Tick *output_tick,omd::timeval_t const &timestamp)
	{
		this->sell_book_it=get_sell_iterator_begin();
		this->sell_book_it_end=get_sell_iterator_end();
		this->buy_book_it=get_buy_iterator_begin();
		this->buy_book_it_end=get_buy_iterator_end();

		this->last_price=0.0;
		this->book_level=0.0;

		omd::timeval_t timestamp_tmp=timestamp;
		if (this->sell_book_it!=this->sell_book_it_end)
		{
			current_book_side=1;
			propagate_additional_event(output_tick,timestamp_tmp);
			set_num_additional_events_to_output(get_num_levels(true)-1 + get_num_levels(false));
		}
		else
		{
			current_book_side=0;
			if (this->buy_book_it!=this->buy_book_it_end)
			{
				propagate_additional_event(output_tick,timestamp_tmp);
				set_num_additional_events_to_output(get_num_levels(false)-1);
			}
			else
			{
				do_not_propagate_current_output_tick();
			}
		}
	}

	virtual void propagate_additional_event(omd::Tick *output_tick,omd::timeval_t &timestamp)
	{
		if (this->current_book_side==1)
		{
			if (this->last_price!=this->sell_book_it.get_price())
			{
				++this->book_level;
				this->last_price=this->sell_book_it.get_price();
			}
			propagate_book_entry(output_tick,is_aggregated_book(),this->current_book_side,this->sell_book_it);
			++this->sell_book_it;
			if (this->sell_book_it==this->sell_book_it_end)
			{
				this->current_book_side=0;
				this->book_level=0;
			}
		}
		else
		{
			if (this->last_price!=this->buy_book_it.get_price())
			{
				++this->book_level;
				this->last_price=this->buy_book_it.get_price();
			}
			propagate_book_entry(output_tick,is_aggregated_book(),this->current_book_side,this->buy_book_it);
			++this->buy_book_it;
		}
	}

	virtual void reset()
	{
		this->book_level=0;
	}

	template <typename IteratorType>
	void propagate_book_entry(omd::Tick *output_tick,bool is_aggregated_book_flag,bool buy_sell_flag,IteratorType it)
	{
		if (is_aggregated_book_flag==true)
		{
			output_tick->set_value(0,it.get_price());
			output_tick->set_value(1,it.get_aggregated_info().size);
			output_tick->set_nsectime(2,it.get_aggregated_info().update_datetime_nsec);
			output_tick->set_value(3,it.get_aggregated_info().last_reported_size);
			output_tick->set_value(4,this->book_level);
			output_tick->set_value(5,(int)buy_sell_flag);
		}
		else
		{
			omd::Tick const *it_tick=it.get_tick();
			output_tick->copy_values(*it_tick);
			// for non aggregated books we have added 2 fields
			output_tick->set_value(this->level_field_id,this->book_level);
			output_tick->set_nsectime(this->update_time_field_id,it.get_aggregated_info().update_datetime_nsec);
		}
	}

	public:
	MyOBUDEPProcessorSnapshot(void):level_field_id(-1),update_time_field_id(-1),book_level(0),current_book_side(-1),last_price(0.0)
	{
		reset();
	}
};

// ***************** Creators **************************************************

class MyUDEPProcessorCreator1 : public omd::UDProcessorFactory::UDProcessorGenericCreator
{
	virtual omd::UDProcessorGeneric *create(omd::timeval_t const & start_datetime,omd::timeval_t const & end_datetime,omd::EventProcessor::Parameters const &func_params)  const
	{
		return new MyUDEPProcessor1();
	}
	virtual void destroy(omd::UDProcessor *ud_processor) const
	{
		delete ud_processor;
	}
	virtual bool appends_new_fields(void) const
	{
		return true;
	}
	public:
};
class MyUDEPProcessorCreator2 : public omd::UDProcessorFactory::UDProcessorGenericCreator
{
	virtual omd::UDProcessorGeneric *create(omd::timeval_t const & start_datetime,omd::timeval_t const & end_datetime,omd::EventProcessor::Parameters const &func_params)  const
	{
		return new MyUDEPProcessor2(func_params);
	}
	virtual void destroy(omd::UDProcessor *ud_processor) const
	{
		delete ud_processor;
	}
	virtual bool appends_new_fields(void) const
	{
		return true;
	}
	public:
	MyUDEPProcessorCreator2(void)
	{
		{
			omd::EventProcessorDescription::ParameterDescription func_param("Each Nth tick","1","Propagate each Nth tick" );
			add_parameter_description(func_param);
		}
		{
			omd::EventProcessorDescription::ParameterDescription func_param("RENAME_FIELDS","","renaming output fields in the format: old_name1=new_name1,old_name2=new_name2,..." );
			add_parameter_description(func_param);
		}
	}
};

class MyUDEPProcessorCreator3 : public omd::UDProcessorFactory::UDProcessorForAggrsCreator
{
	virtual omd::UDProcessorForAggrs *create(omd::timeval_t const & start_datetime,omd::timeval_t const & end_datetime,omd::EventProcessor::Parameters const &func_params)  const
	{
		return new MyUDEPProcessor3();
	}
	virtual void destroy(omd::UDProcessor *ud_processor) const
	{
		delete ud_processor;
	}
	public:
};


class MyUDEPProcessorCreator4 : public omd::UDProcessorFactory::UDProcessorForAggrsCreator
{
	virtual omd::UDProcessorForAggrs *create(omd::timeval_t const & start_datetime,omd::timeval_t const & end_datetime,omd::EventProcessor::Parameters const &func_params)  const
	{
		return new MyUDEPProcessor4();
	}
	virtual void destroy(omd::UDProcessor *ud_processor) const
	{
		delete ud_processor;
	}
	
	public:
};
class MyUDEPProcessorCreator5 : public omd::UDProcessorFactory::UDProcessorFilterCreator
{
	virtual omd::UDProcessorFilter *create(omd::timeval_t const & start_datetime,omd::timeval_t const & end_datetime,omd::EventProcessor::Parameters const &func_params)  const
	{
		return new MyUDEPProcessor5();
	}
	virtual void destroy(omd::UDProcessor *ud_processor) const
	{
		delete ud_processor;
	}

	virtual void get_expected_tick_types(omd::StringCollection *tick_types) const
	{
		tick_types->push_back("TRD");
		tick_types->push_back("QTE");
		return;
	}
	
	public:
};
class MyUDEPProcessorCreator6 : public omd::UDProcessorFactory::UDProcessorGenericCreator
{
	virtual omd::UDProcessorGeneric *create(omd::timeval_t const & start_datetime,omd::timeval_t const & end_datetime,omd::EventProcessor::Parameters const &func_params)  const
	{
		return new MyUDEPProcessor6();
	}
	virtual void destroy(omd::UDProcessor *ud_processor) const
	{
		delete ud_processor;
	}
	virtual bool appends_new_fields(void) const
	{
		return false;
	}
	public:
};
class MyUDEPProcessorCreator7 : public omd::UDProcessorFactory::UDProcessorGenericCreator
{
	virtual omd::UDProcessorGeneric *create(omd::timeval_t const & start_datetime,omd::timeval_t const & end_datetime,omd::EventProcessor::Parameters const &func_params)  const
	{
		return new PriceMultiplierUDEP(func_params);
	}
	virtual void destroy(omd::UDProcessor *ud_processor) const
	{
		delete ud_processor;
	}
	virtual bool appends_new_fields(void) const
	{
		return false;
	}
	public:

	MyUDEPProcessorCreator7(void)
	{
		omd::EventProcessorDescription::ParameterDescription func_param("Multiplier","1","" );
		add_parameter_description(func_param);
	}
};
class MyUDEPProcessorCreator8 : public omd::UDProcessorFactory::UDProcessorGenericCreator
{
	virtual omd::UDProcessorGeneric *create(omd::timeval_t const & start_datetime,omd::timeval_t const & end_datetime,omd::EventProcessor::Parameters const &func_params)  const
	{
		return new SkipBadTickUDEP(func_params);
	}
	virtual void destroy(omd::UDProcessor *ud_processor) const
	{
		delete ud_processor;
	}
	virtual bool appends_new_fields(void) const
	{
		return false;
	}
	public:

	MyUDEPProcessorCreator8(void)
	{
		{
			omd::EventProcessorDescription::ParameterDescription func_param("FIELD","","" );
			add_parameter_description(func_param);
		}
		{
			omd::EventProcessorDescription::ParameterDescription func_param("JUMP_THRESHOLD","2","" );
			add_parameter_description(func_param);
		}	
	}
};

class MyUDEPProcessorCreator9 : public omd::UDProcessorFactory::UDProcessorGenericCreator
{
	virtual omd::UDProcessorGeneric *create(omd::timeval_t const & start_datetime,omd::timeval_t const & end_datetime,omd::EventProcessor::Parameters const &func_params)  const
	{
		return new DelayUDEP(func_params,end_datetime);
	}
	virtual void destroy(omd::UDProcessor *ud_processor) const
	{
		delete ud_processor;
	}
	virtual bool appends_new_fields(void) const
	{
		return true;
	}
	public:
	MyUDEPProcessorCreator9(void)
	{
		{
			omd::EventProcessorDescription::ParameterDescription func_param("DELAY_MSEC","0","" );
			add_parameter_description(func_param);
		}
	}
};

class MyUDEPProcessorCreator10 : public omd::UDProcessorFactory::UDProcessorFilterCreator 
{
	virtual omd::UDProcessorFilter *create(omd::timeval_t const & start_datetime,omd::timeval_t const & end_datetime,omd::EventProcessor::Parameters const &func_params)  const
	{
		return new SkipBadTickFilterUDEP(func_params);
	}
	virtual void destroy(omd::UDProcessor *ud_processor) const
	{
		delete ud_processor;
	}
	public:

	MyUDEPProcessorCreator10(void)
	{
		{
			omd::EventProcessorDescription::ParameterDescription func_param("FIELD","","" );
			add_parameter_description(func_param);
		}
		{
			omd::EventProcessorDescription::ParameterDescription func_param("JUMP_THRESHOLD","2","" );
			add_parameter_description(func_param);
		}	
	}
};
class MyUDEPProcessorCreator11 : public omd::UDProcessorFactory::UDProcessorForAggrsCreator
{
	virtual omd::UDProcessorForAggrs *create(omd::timeval_t const & start_datetime,omd::timeval_t const & end_datetime,omd::EventProcessor::Parameters const &func_params)  const
	{
		return create(start_datetime,end_datetime,func_params,NULL);	
	}
	virtual omd::UDProcessorForAggrs *create(omd::timeval_t const & start_datetime,omd::timeval_t const & end_datetime,omd::EventProcessor::Parameters const &func_params,omd::UDProcessorSharedInfo *shared_info)  const
	{
		return new ConstInManyFieldsAggrUDEP(func_params,dynamic_cast< ConstInManyFieldsAggrUDEP::SharedInfo*> (shared_info) );
	}
	virtual void destroy(omd::UDProcessor *ud_processor) const
	{
		delete ud_processor;
	}

	virtual class omd::UDProcessorSharedInfo *create_shared_info(omd::timeval_t const &start_datetime,omd::timeval_t const & end_datetime,omd::EventProcessor::Parameters const &func_params)
	{
		return new ConstInManyFieldsAggrUDEP::SharedInfo;
	}
	
	public:
	MyUDEPProcessorCreator11(void)
	{
		omd::EventProcessorDescription::ParameterDescription func_param("Constant","","constant to use" );
		add_parameter_description(func_param);
	}
};
class MyUDEPProcessorCreatorChangeVarstringField: public omd::UDProcessorFactory::UDProcessorGenericCreator
{
	virtual omd::UDProcessorGeneric *create(omd::timeval_t const & start_datetime,omd::timeval_t const & end_datetime,omd::EventProcessor::Parameters const &func_params)  const
	{
		return new ChangeVarstringFieldUDEP(func_params);
	}
	virtual void destroy(omd::UDProcessor *ud_processor) const
	{
		delete ud_processor;
	}
	virtual bool appends_new_fields(void) const
	{
		return false;
	}
	public:

	MyUDEPProcessorCreatorChangeVarstringField(void)
	{
		omd::EventProcessorDescription::ParameterDescription func_param("VARSTRING_FIELD_NAME","","" );
		add_parameter_description(func_param);
	}
};
class MyUDEPProcessorCreatorDataSourceIfTickGenerator : public omd::UDProcessorFactory::UDProcessorGenericCreator
{
	virtual omd::UDProcessorGeneric * create(omd::timeval_t const & start_datetime,omd::timeval_t const & end_datetime,omd::EventProcessor::Parameters const &func_params)  const
	{
		return new MyDataSourceProcessorIfTickGenerator(start_datetime,end_datetime,func_params);
	}
	virtual void destroy(omd::UDProcessor *ud_processor) const
	{
		delete ud_processor;
	}
	virtual bool appends_new_fields(void) const
	{
		return false;
	}
	public:
	MyUDEPProcessorCreatorDataSourceIfTickGenerator()
	{
		omd::EventProcessorDescription::ParameterDescription func_param("NUM_TICKS","0","" );
		add_parameter_description(func_param);
	}
};
class MyUDEPProcessorCreatorCounter : public omd::UDProcessorFactory::UDProcessorGenericCreator
{
	virtual omd::UDProcessorGeneric * create(omd::timeval_t const & start_datetime,omd::timeval_t const & end_datetime,omd::EventProcessor::Parameters const &func_params)  const
	{
		return new CounterUDEP(func_params);
	}
	virtual void destroy(omd::UDProcessor *ud_processor) const
	{
		delete ud_processor;
	}
	virtual bool appends_new_fields(void) const
	{
		return false;
	}
	
	public:
	MyUDEPProcessorCreatorCounter(void)
	{
		omd::EventProcessorDescription::ParameterDescription func_param("PRODUCE_TICKS_IN_DONE_METHOD","false","" );
		omd::EventProcessorDescription::ParameterDescription::Choices choices;
		choices.push_back("true");
		choices.push_back("false");
		func_param.set_choices(choices);
		add_parameter_description(func_param);
	}
};
class MyUDEPProcessorCreatorSleep: public omd::UDProcessorFactory::UDProcessorFilterCreator
{
	virtual omd::UDProcessorFilter *create(omd::timeval_t const & start_datetime,omd::timeval_t const & end_datetime,omd::EventProcessor::Parameters const &func_params)  const
	{
		return new MyUDEPProcessorSleep(func_params);
	}
	virtual void destroy(omd::UDProcessor *ud_processor) const
	{
		delete ud_processor;
	}

	public:
	MyUDEPProcessorCreatorSleep(void)
	{
		omd::EventProcessorDescription::ParameterDescription func_param("SLEEP_TIME_MSEC","0","" );
		add_parameter_description(func_param);
	}
};

class MyUDEPProcessorCreatorFrequentTDChanges:public omd::UDProcessorFactory::UDProcessorGenericCreator
{
	virtual omd::UDProcessorGeneric *create(omd::timeval_t const & start_datetime,omd::timeval_t const & end_datetime,omd::EventProcessor::Parameters const &func_params)  const
	{
		return new MyUDEPProcessorFrequentTDChanges(func_params);
	}
	virtual void destroy(omd::UDProcessor *ud_processor) const
	{
		delete ud_processor;
	}
	virtual bool appends_new_fields(void) const
	{
		return false;
	}
	public:
};

class MyUDEPProcessorCreatorTickChangesItsTD:public omd::UDProcessorFactory::UDProcessorGenericCreator
{
	virtual omd::UDProcessorGeneric *create(omd::timeval_t const & start_datetime,omd::timeval_t const & end_datetime,omd::EventProcessor::Parameters const &func_params)  const
	{
		return new MyUDEPProcessorTickChangesItsTD(func_params);
	}
	virtual void destroy(omd::UDProcessor *ud_processor) const
	{
		delete ud_processor;
	}
	virtual bool appends_new_fields(void) const
	{
		return false;
	}
	public:
};

class MyUDEPProcessorCreatorTimerEventHandling:public omd::UDProcessorFactory::UDProcessorGenericCreator
{
	virtual omd::UDProcessorGeneric *create(omd::timeval_t const & start_datetime,omd::timeval_t const & end_datetime,omd::EventProcessor::Parameters const &func_params)  const
	{
		return new MyUDEPProcessorTimerEventHandling(func_params);
	}
	virtual void destroy(omd::UDProcessor *ud_processor) const
	{
		delete ud_processor;
	}
	virtual bool appends_new_fields(void) const
	{
		return false;
	}

	public:
	MyUDEPProcessorCreatorTimerEventHandling(void)
	{
		omd::EventProcessorDescription::ParameterDescription func_param("TICK_SUBMISSION_METHOD","DIRECT","" );
		omd::EventProcessorDescription::ParameterDescription::Choices choices;
		choices.push_back("DIRECT");
		choices.push_back("AS_ADDITIONAL_TICKS");
		func_param.set_choices(choices);
		add_parameter_description(func_param);
	}
};
 
class MyUDEPProcessorCreatorInjectStateKeys: public omd::UDProcessorFactory::UDProcessorGenericCreator
{
	virtual omd::UDProcessorGeneric * create(omd::timeval_t const & start_datetime,omd::timeval_t const & end_datetime,omd::EventProcessor::Parameters const &func_params)  const
	{
		return new InjectStateKeys(func_params);
	}
	virtual void destroy(omd::UDProcessor *ud_processor) const
	{
		delete ud_processor;
	}
	virtual bool appends_new_fields(void) const
	{
		return true;
	}
	public:
	MyUDEPProcessorCreatorInjectStateKeys(void)
	{
		omd::EventProcessorDescription::ParameterDescription func_param("STATE_KEYS","","");
		this->add_parameter_description(func_param);
		{
			omd::EventProcessorDescription::ParameterDescription func_param("INTERCEPT_INITIALIZATION_TICKS","false","");
			omd::EventProcessorDescription::ParameterDescription::Choices choices;
			choices.push_back("true");
			choices.push_back("false");
			func_param.set_choices(choices);
			this->add_parameter_description(func_param);
		}
	}
};
class MyUDEPProcessorCreatorSharedInfoExample: public omd::UDProcessorFactory::UDProcessorGenericCreator
{
	virtual class omd::UDProcessorSharedInfo *create_shared_info(omd::timeval_t const &start_datetime,omd::timeval_t const & end_datetime,omd::EventProcessor::Parameters const &func_params)
	{
		return new SharedInfoExample::SharedInfo;
	}
	virtual omd::UDProcessorGeneric * create(omd::timeval_t const & start_datetime,omd::timeval_t const & end_datetime,omd::EventProcessor::Parameters const &func_params)  const
	{
		return create(start_datetime,end_datetime,func_params,NULL);
	}
	virtual omd::UDProcessorGeneric * create(omd::timeval_t const & start_datetime,omd::timeval_t const & end_datetime,omd::EventProcessor::Parameters const &func_params,omd::UDProcessorSharedInfo *shared_info)  const
	{
		return new SharedInfoExample(func_params,dynamic_cast< SharedInfoExample::SharedInfo*> (shared_info));
	}
	virtual void destroy(omd::UDProcessor *ud_processor) const
	{
		delete ud_processor;
	}
	virtual bool appends_new_fields(void) const
	{
		return true;
	}
	public:
	MyUDEPProcessorCreatorSharedInfoExample(void)
	{
		omd::EventProcessorDescription::ParameterDescription func_param("SHARED_VALUE","","");
		this->add_parameter_description(func_param);
	}
};
class MyUDEPProcessorCreatorCountTicksAfterZTick: public omd::UDProcessorFactory::UDProcessorGenericCreator
{
	virtual omd::UDProcessorGeneric * create(omd::timeval_t const & start_datetime,omd::timeval_t const & end_datetime,omd::EventProcessor::Parameters const &func_params)  const
	{
		return new CountTicksAfterZTickUDEP(func_params);
	}
	virtual void destroy(omd::UDProcessor *ud_processor) const
	{
		delete ud_processor;
	}
	virtual bool appends_new_fields(void) const
	{
		return false;
	}
	
	public:

	MyUDEPProcessorCreatorCountTicksAfterZTick(void)
	{
		omd::EventProcessorDescription::ParameterDescription func_param("INCLUDE_HIDDEN_TICKS","false","");
		omd::EventProcessorDescription::ParameterDescription::Choices choices;
		choices.push_back("true");
		choices.push_back("false");
		func_param.set_choices(choices);
		this->add_parameter_description(func_param);
	}
};
class MyUDEPProcessorCreatorJoinTicksWithCollection: public omd::UDProcessorFactory::UDProcessorGenericCreator
{
	virtual omd::UDProcessorGeneric * create(omd::timeval_t const & start_datetime,omd::timeval_t const & end_datetime,omd::EventProcessor::Parameters const &func_params)  const
	{
		return new JoinTicksWithCollectionUDEP(func_params);
	}
	virtual void destroy(omd::UDProcessor *ud_processor) const
	{
		delete ud_processor;
	}
	virtual bool appends_new_fields(void) const
	{
		return false;
	}
	virtual void get_expected_tick_types(omd::StringCollection *tick_types) const
	{
//this is to express the fact that multiple sources are expected by this UDEP
		tick_types->push_back("TICKS");
		tick_types->push_back("COLL");
		return;
	}
	
	public:

	MyUDEPProcessorCreatorJoinTicksWithCollection(void)
	{
	}
};

class MyOBUDEPProcessorCreatorVwap : public omd::UDProcessorFactory::UDProcessorForOBAggrsCreator
{
public:
	MyOBUDEPProcessorCreatorVwap()
	{
		{
			omd::EventProcessorDescription::ParameterDescription func_param("IS_RUNNING_AGGR", "false", "");
			add_parameter_description(func_param);
		}
		{
			omd::EventProcessorDescription::ParameterDescription func_param("GROUP_BY", "", "");
			add_parameter_description(func_param);
		}
	}
	virtual omd::UDProcessorForOBAggrs *create(omd::timeval_t const & start_datetime,omd::timeval_t const & end_datetime,omd::EventProcessor::Parameters const &func_params)  const
	{
		return new MyOBUDEPProcessorVwap();
	}
	virtual void destroy(omd::UDProcessor *ud_processor) const
	{
		delete ud_processor;
	}
};

class MyOBUDEPProcessorCreatorSnapshot : public omd::UDProcessorFactory::UDProcessorForOBAggrsCreator
{
public:
	MyOBUDEPProcessorCreatorSnapshot()
	{
		{
				omd::EventProcessorDescription::ParameterDescription func_param("IS_RUNNING_AGGR", "false", "");
				add_parameter_description(func_param);
		}
		{
			omd::EventProcessorDescription::ParameterDescription func_param("GROUP_BY", "", "");
			add_parameter_description(func_param);
		}
		{
			omd::EventProcessorDescription::ParameterDescription func_param("SHOW_FULL_DETAIL", "false", "");
			add_parameter_description(func_param);
		}
	}
	virtual omd::UDProcessorForOBAggrs *create(omd::timeval_t const & start_datetime,omd::timeval_t const & end_datetime,omd::EventProcessor::Parameters const &func_params)  const
	{
		return new MyOBUDEPProcessorSnapshot();
	}
	virtual void destroy(omd::UDProcessor *ud_processor) const
	{
		delete ud_processor;
	}
	virtual bool detailed_book_needed() const
	{
		// if SHOW_FULL_DETAIL parameter is, specified the value from this function is ignored
		return false;
	}
};

extern "C" DLL_EXPORT void register_event_processors(omd::UDProcessorFactory *event_processor_factory)
{
	ONE_TICK_LIB_VERSION_CHECK_FOR_MODULE("udf examples");

	MyUDEPProcessorCreator1 my_udep_processor_creator1;
	event_processor_factory->add_event_processor_creator("UDEPPassthrough",my_udep_processor_creator1);

	MyUDEPProcessorCreator2 my_udep_processor_creator2;
	event_processor_factory->add_event_processor_creator("UDEPEachNthRow",my_udep_processor_creator2);

	MyUDEPProcessorCreator3 my_udep_processor_creator3;
	event_processor_factory->add_event_processor_creator("UDEPMyVwap",my_udep_processor_creator3);

	MyUDEPProcessorCreator4 my_udep_processor_creator4;
	event_processor_factory->add_event_processor_creator("UDEPOutput12",my_udep_processor_creator4);

	MyUDEPProcessorCreator5 my_udep_processor_creator5;
	event_processor_factory->add_event_processor_creator("UDEPTrdGTMidFilter",my_udep_processor_creator5);

	MyUDEPProcessorCreator6 my_udep_processor_creator6;
	event_processor_factory->add_event_processor_creator("OMD::TRD_AND_CLOSE_PRICE",my_udep_processor_creator6);

	MyUDEPProcessorCreator7 my_udep_processor_creator7;
	event_processor_factory->add_event_processor_creator("OMD::PRICE_MILTIPLIER",my_udep_processor_creator7);

	MyUDEPProcessorCreator8 my_udep_processor_creator8;
	event_processor_factory->add_event_processor_creator("OMD::SKIP_BAD_TICK",my_udep_processor_creator8);

	MyUDEPProcessorCreator9 my_udep_processor_creator9;
	event_processor_factory->add_event_processor_creator("OMD::DELAY",my_udep_processor_creator9);

	MyUDEPProcessorCreator10 my_udep_processor_creator10;
	event_processor_factory->add_event_processor_creator("OMD::SKIP_BAD_TICK_FILTER",my_udep_processor_creator10);

	MyUDEPProcessorCreator11 my_udep_processor_creator11;
	event_processor_factory->add_event_processor_creator("OMD::ConstInManyFields",my_udep_processor_creator11);

	MyUDEPProcessorCreatorChangeVarstringField my_udep_processor_creator_change_varstring_field;
	event_processor_factory->add_event_processor_creator("OMD::CHANGE_VARSTRING_FIELD",my_udep_processor_creator_change_varstring_field);

	MyUDEPProcessorCreatorDataSourceIfTickGenerator my_udep_processor_creator_data_source;
	event_processor_factory->add_event_processor_creator("OMD::DataSourceIfTickGenerator",my_udep_processor_creator_data_source);

	MyUDEPProcessorCreatorCounter my_udep_processor_creator_counter;
	event_processor_factory->add_event_processor_creator("OMD::Counter",my_udep_processor_creator_counter);

	MyUDEPProcessorCreatorCountTicksAfterZTick my_udep_processor_creator_count_ticks_after_z_tick;
	event_processor_factory->add_event_processor_creator("OMD::CountTicksAfterZTick",my_udep_processor_creator_count_ticks_after_z_tick);

	MyUDEPProcessorCreatorInjectStateKeys my_udep_processor_creator_inject_state_keys;
	event_processor_factory->add_event_processor_creator("OMD::INJECT_STATE_KEYS",my_udep_processor_creator_inject_state_keys);

	MyUDEPProcessorCreatorSharedInfoExample my_udep_processor_creator_shared_info_example;
	event_processor_factory->add_event_processor_creator("OMD::SHARED_INFO_EXAMPLE",my_udep_processor_creator_shared_info_example);

	MyUDEPProcessorCreatorJoinTicksWithCollection my_udep_processor_creator_join_ticks_with_collection;
	event_processor_factory->add_event_processor_creator("OMD::JoinTicksWithCollection",my_udep_processor_creator_join_ticks_with_collection);

	MyUDEPProcessorCreatorSleep my_udep_processor_creator_sleep;
	event_processor_factory->add_event_processor_creator("OMD::Sleep",my_udep_processor_creator_sleep);

	MyUDEPProcessorCreatorFrequentTDChanges my_udep_processor_creator_frequent_td_changes;
	event_processor_factory->add_event_processor_creator("OMD::FrequentTDChanges",my_udep_processor_creator_frequent_td_changes);

	MyUDEPProcessorCreatorTickChangesItsTD my_udep_processor_creator_tick_changes_its_td;
	event_processor_factory->add_event_processor_creator("OMD::TickChangesItsTD",my_udep_processor_creator_tick_changes_its_td);

	MyUDEPProcessorCreatorTimerEventHandling my_udep_processor_creator_timer_event_handling;
	event_processor_factory->add_event_processor_creator("OMD::TimerEventHandling",my_udep_processor_creator_timer_event_handling);

	MyOBUDEPProcessorCreatorVwap my_udep_processor_ob_vwap;
	event_processor_factory->add_event_processor_creator("OMD::OB_VWAP",my_udep_processor_ob_vwap);

	MyOBUDEPProcessorCreatorSnapshot my_udep_processor_ob_snapshot;
	event_processor_factory->add_event_processor_creator("OMD::OB_SNAPSHOT",my_udep_processor_ob_snapshot);
}

// This function calculates the sum of its parameters which are expected to be of 'long' type
class UdFunctionSum : public omd::UDFunction
{
public:
	UdFunctionSum() : result(0)
	{
	}
	virtual omd::UDFunctionParam::value_type_t return_value_type() const
	{
		return omd::UDFunctionParam::TYPE_LONG;
	}
	virtual void validate_params(omd::UDFunctionParam const *params, int param_count)
	{
		for (int i = 0; i < param_count; ++i)
		{
			if (params[i].return_value_type() != omd::UDFunctionParam::TYPE_LONG)
			{
				throw omd::Exception("In UD_SUM: all arguments must be of 'long' type");
			}
		}
	}
	virtual void compute(omd::UDFunctionParam const *params, int param_count, tick_state_t const *tick_state,omd::UDFunctionResult &result_obj)
	{
		this->result = 0;
		for (int i = 0; i < param_count; ++i)
		{
			this->result += params[i].get_long_result();
		}
		result_obj.set_result(this->result);
	}

private:
	omd::OT_int64 result;
};

// This function calculates the sum of its parameters which are expected to be of 'decimal' type
class UdFunctionDecimalSum : public omd::UDFunction
{
public:
	UdFunctionDecimalSum() : result(0)
	{
	}
	virtual omd::UDFunctionParam::value_type_t return_value_type() const
	{
		return omd::UDFunctionParam::TYPE_DECIMAL;
	}
	virtual void validate_params(omd::UDFunctionParam const *params, int param_count)
	{
		for (int i = 0; i < param_count; ++i)
		{
			if (params[i].return_value_type() != omd::UDFunctionParam::TYPE_DECIMAL)
			{
				throw omd::Exception("In UD_DECIMAL_SUM: all arguments must be of 'decimal' type");
			}
		}
	}
	virtual void compute(omd::UDFunctionParam const *params, int param_count, tick_state_t const *tick_state,omd::UDFunctionResult &result_obj)
	{
		this->result = 0;
		for (int i = 0; i < param_count; ++i)
		{
			omd::OT_decimal128 param_value;
			params[i].get_decimal_result(&param_value);
			this->result += param_value;
		}
		result_obj.set_result(this->result);
	}

private:
	omd::OT_decimal128 result;
};

// This function returns the current tick contents in "field1=value1|field2=value2|...|fieldn=valuen" form.
// Note that the result string size is limited to 64 characters
class UdFunctionTickContents : public omd::UDFunction
{
public:
	UdFunctionTickContents() : tick_descriptor("td", false)
	{
	}
	virtual omd::UDFunctionParam::value_type_t return_value_type() const
	{
		return omd::UDFunctionParam::TYPE_STRING;
	}
	virtual void validate_params(omd::UDFunctionParam const *params, int param_count)
	{
		if (param_count > 0)
		{
			throw omd::Exception("Function UD_TICK_CONTENTS does not expect input parameters");
		}
	}
	virtual void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor)
	{
		this->tick_descriptor = tick_descriptor;
	}
	virtual bool needs_tick_state_in_compute(void) const
	{
		return true;
	}
	virtual void compute(omd::UDFunctionParam const *params, int param_count, tick_state_t const *tick_state,omd::UDFunctionResult &result_obj)
	{
		const omd::Tick* tick = tick_state->tick;
		std::stringstream result_stream;
		const int num_fields = this->tick_descriptor.get_num_of_fields();
		for (int i = 0; i < num_fields; ++i)
		{
			if (i != 0)
			{
				result_stream << "|";
			}
			const omd::TickField tick_field = this->tick_descriptor.get_field(i);
			result_stream << tick_field.get_name() << "=";
			const omd::DataType::data_type_t data_type = tick_field.get_type();
			switch (data_type)
			{
			case omd::DataType::TYPE_INT8:
			case omd::DataType::TYPE_INT16:
			case omd::DataType::TYPE_INT32:
			case omd::DataType::TYPE_INT64:
			case omd::DataType::TYPE_UINT32:
				result_stream << tick->get_int(i);
				break;

			case omd::DataType::TYPE_STRING:
				{
					std::string value;
					tick->get_string(i, value);
					result_stream << value;
				}
				break;

			case omd::DataType::TYPE_FLOAT:
			case omd::DataType::TYPE_DOUBLE:
				result_stream << tick->get_double(i);
				break;

			default:
				result_stream << "<unsupported_type>";
			}
		}
		this->result = result_stream.str();
		result_obj.set_result(this->result.c_str(),this->result.size());
	}
	virtual int compute_expr_result_dependency_mask(void) const
	{
		return omd::UDFunctionParam::RESULT_DEPENDENCY_TICK;
	}

private:
	omd::TickDescriptor tick_descriptor;
	std::string result;
};

// Function creators
class UdFunctionSumCreator : public omd::UDFunctionCreator
{
public:
	virtual class omd::UDFunction *create(char const *function_name) const
	{
		return new UdFunctionSum;
	}
	virtual void destroy(omd::UDFunction *ud_function) const
	{
		delete ud_function;
	}
};

class UdFunctionDecimalSumCreator : public omd::UDFunctionCreator
{
public:
	virtual class omd::UDFunction *create(char const *function_name) const
	{
		return new UdFunctionDecimalSum;
	}
	virtual void destroy(omd::UDFunction *ud_function) const
	{
		delete ud_function;
	}
};

class UdFunctionTickContentsCreator : public omd::UDFunctionCreator
{
public:
	virtual class omd::UDFunction *create(char const *function_name) const
	{
		return new UdFunctionTickContents;
	}
	virtual void destroy(omd::UDFunction *ud_function) const
	{
		delete ud_function;
	}
};

extern "C" _OMD_USER_DLL_ENTRY_POINT void register_functions(omd::UDFunctionFactory *function_factory)
{
	function_factory->add_function_creator("UD_SUM", UdFunctionSumCreator());
	function_factory->add_function_creator("UD_DECIMAL_SUM", UdFunctionDecimalSumCreator());
	function_factory->add_function_creator("UD_TICK_CONTENTS", UdFunctionTickContentsCreator());
}
