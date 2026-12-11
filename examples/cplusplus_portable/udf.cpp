#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "client_lib/onetick.h"
#include "client_lib/OneTickLibVersionCheck.h"
#include <math.h>
#include <float.h>

#ifdef _WIN32
#define DLL_EXPORT __declspec(dllexport)
#define strcasecmp(s1,s2) _stricmp(s1,s2)
#else
#define DLL_EXPORT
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
			}
			else
			{
				process_event_processor_parameter(it->get_name(),it->get_value());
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
//this UDEP outputs value 12.0 in the end of each aggregation bucket intreval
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
		output_tick->set_value("RESULT",12);
		
		output_tick->set_value("RESULT1",12.0);
		output_tick->set_value("RESULT2",12.0);
		output_tick->set_value("RESULT3",12.0);
	}
	virtual void reset(void)
	{
	}

	virtual void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor,int source_index)
	{
	}
	public:
	ConstInManyFieldsAggrUDEP(omd::EventProcessor::Parameters const &func_params)
	{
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
	virtual void process_symbol_parameters(omd::SymbolSpec::Parameters const &symbol_params,int source_index)
	{
		omd::SymbolSpec::Parameters::const_iterator it=symbol_params.begin();
		omd::SymbolSpec::Parameters::const_iterator end_it=symbol_params.end();
		for (;it!=end_it;++it)
		{
			if (it->first=="CLOSE")
			{
				this->closing_price=atof(it->second.c_str());		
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
			throw std::runtime_error("Error in OMD::TRD_AND_CLOSE_PRICE: symbol parameters did not contain parameter CLOSE");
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
			throw std::runtime_error("Error in OMD::TRD_AND_CLOSE_PRICE: attribute PRICE was not found in tick descriptor");
		}
		if (this->trd_index < 0)
		{
			throw std::runtime_error("Error in OMD::TRD_AND_CLOSE_PRICE: none of the sources has type TRD");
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
			else
			{
				process_event_processor_parameter(it->get_name(),it->get_value());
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
			else
			{
				process_event_processor_parameter(it->get_name(),it->get_value());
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
			throw std::runtime_error("Error in OMD::PRICE_MULTIPLIER :PRICE attribute not found in input ticks");
		}	
		change_output_tick_descriptor(tick_descriptor);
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
			else
			{
				process_event_processor_parameter(it->get_name(),it->get_value());
			}
		}
		if (this->price_field_name.size()==0)
		{
			throw std::runtime_error("Error in OMD::SKIP_BAD_TICK: parameter FIELD was not specified");
		}
		if (this->jump_threshold == 0)
		{
			throw std::runtime_error("Error in OMD::SKIP_BAD_TICK: parameter JUMP_THRESHOLD was not specified");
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
			throw std::runtime_error("Error in OMD::SKIP_BAD_TICK: attribute specified by parameter FIELD not found in input ticks");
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
					throw std::runtime_error("Error in OMD::SKIP_BAD_TICK_FILTER: parameter DISCARD_ON_MATCH is set to TRUE. Propagation of mismatched ticks is not currently supported by this UDEP");
				}
			}
			else
			{
				process_event_processor_parameter(it->get_name(),it->get_value());
			}
		}
		if (this->price_field_name.size()==0)
		{
			throw std::runtime_error("Error in OMD::SKIP_BAD_TICK_FILTER: parameter FIELD was not specified");
		}
		if (this->jump_threshold == 0)
		{
			throw std::runtime_error("Error in OMD::SKIP_BAD_TICK_FILTER: parameter JUMP_THRESHOLD was not specified");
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
			throw std::runtime_error("Error in OMD::SKIP_BAD_TICK_FILTER: attribute specified by parameter FIELD not found in input ticks");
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

class QteSinceLastTrd : public omd::UDProcessorGeneric
{
//this UDEP will count number of QUOTE ticks since last TRADE tick as a state variable
	private:
	int state_vars_obtained_flag;
	omd::UDStateVariable num_qte_ticks;
	omd::UDStateVariable num_qte_ticks_since_last_trd;
	int tick_type_field_index;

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
		std::string tick_type;
		omd_Tick_get_string_by_index(input_tick,this->tick_type_field_index,tick_type);
		if (strcmp(tick_type.c_str(),"QTE")==0)
		{
			int current_value=this->num_qte_ticks.get_int();
			++current_value;
			this->num_qte_ticks.set_value(current_value);
			this->num_qte_ticks_since_last_trd.set_value(current_value);
		}
		else if (strcmp(tick_type.c_str(),"TRD")==0)
		{
			this->num_qte_ticks.set_value(0);
		}
		else
		{
			throw std::runtime_error("Error in OMD::QTE_SINCE_LAST_TRD: invalid tick type: must be either TRD or QTE.");
		}

		return true;
	}
	virtual void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor,int source_index)
	{
		if (this->state_vars_obtained_flag==false)
		{
			omd::UDStateVariableTable state_variable_table=get_state_variable_table();
			this->num_qte_ticks=state_variable_table.get_variable("NUM_QTE_TICKS");
			this->num_qte_ticks_since_last_trd=state_variable_table.get_variable("NUM_QTE_TICKS_SINCE_LAST_TRD");
			if (this->num_qte_ticks.get_type()!=omd::DataType::TYPE_INT32 || this->num_qte_ticks_since_last_trd.get_type()!=omd::DataType::TYPE_INT32)
			{
				throw std::runtime_error("Error in OMD::QTE_SINCE_LAST_TRD: invalid types for state variables NUM_QTE_TICKS and NUM_QTE_TICKS_SINCE_LAST_TRD: both must have integer type.");
			}
			this->state_vars_obtained_flag=true;
		}

		int num_fields=tick_descriptor.get_num_of_fields();
		for (int i=0;i<num_fields;++i)
		{
			omd::TickField field=tick_descriptor.get_field(i);
			if (strcmp(field.get_name(),"TICK_TYPE")==0)
			{
				this->tick_type_field_index=i;
			}
		}
		if (this->tick_type_field_index==-1)
		{
			throw std::runtime_error("Error in OMD::QTE_SINCE_LAST_TRD: no TICK_TYPE field in tick descriptor.");
		}
	}

	public:
	QteSinceLastTrd(void):state_vars_obtained_flag(false),tick_type_field_index(-1)
	{
	}
	~QteSinceLastTrd(void)
	{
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
		return new ConstInManyFieldsAggrUDEP(func_params);
	}
	virtual void destroy(omd::UDProcessor *ud_processor) const
	{
		delete ud_processor;
	}
	
	public:
};
class MyUDEPProcessorCreator12 : public omd::UDProcessorFactory::UDProcessorGenericCreator
{
	virtual omd::UDProcessorGeneric *create(omd::timeval_t const & start_datetime,omd::timeval_t const & end_datetime,omd::EventProcessor::Parameters const &func_params)  const
	{
		return new QteSinceLastTrd();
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
		add_parameter_description(func_param);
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
	ONE_TICK_LIB_VERSION_CHECK_FOR_MODULE(__FILE__);	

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
	
	MyUDEPProcessorCreatorDataSourceIfTickGenerator my_udep_processor_creator_data_source;
	event_processor_factory->add_event_processor_creator("OMD::DataSourceIfTickGenerator",my_udep_processor_creator_data_source);

	MyUDEPProcessorCreatorCounter my_udep_processor_creator_counter;
	event_processor_factory->add_event_processor_creator("OMD::Counter",my_udep_processor_creator_counter);


	MyUDEPProcessorCreator12 my_udep_processor_creator12;
	event_processor_factory->add_event_processor_creator("OMD::QTE_SINCE_LAST_TRD",my_udep_processor_creator12);
	MyOBUDEPProcessorCreatorVwap my_udep_processor_ob_vwap;
	event_processor_factory->add_event_processor_creator("OMD::OB_VWAP",my_udep_processor_ob_vwap);

	MyOBUDEPProcessorCreatorSnapshot my_udep_processor_ob_snapshot;
	event_processor_factory->add_event_processor_creator("OMD::OB_SNAPSHOT",my_udep_processor_ob_snapshot);
}
