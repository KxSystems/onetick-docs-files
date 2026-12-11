#include <exception>
#include <stdexcept>
#include <string>
#include <vector>
#include <cstring>

#include "client_lib/onetick.h"
#include "client_lib/OneTickLibVersionCheck.h"
#include "raw_message_parser.h"

#ifdef _WIN32
#define DLL_EXPORT __declspec(dllexport)

#else
#define DLL_EXPORT __attribute__((visibility("default")))

#endif //_WIN32

class  RawMessageConverter : public omd::OneTickRawMessageConverter
{
public:

	RawMessageConverter()
		: trd_tick_descriptor_has_submitted(false),
		qte_tick_descriptor_has_submitted(false),
		trd_tick_ptr(nullptr)
	{}

	virtual void process_msg(const char* raw_buffer_str, int buffer_str_size, const char* original_symbol_name, int symbol_name_size, const omd::timeval_t& time) override
	{

		switch (detect_tick_type(raw_buffer_str, buffer_str_size))
		{
		case TRD:
			parse_trd(raw_buffer_str, buffer_str_size, this->trd_tick_struct);
			this->process_trd_tick(original_symbol_name, symbol_name_size, time);
			break;
		case QTE:
			parse_qte(raw_buffer_str, buffer_str_size, this->qte_tick_struct);
			this->process_qte_tick(original_symbol_name, symbol_name_size, time);
			break;
		default:
			throw std::runtime_error("not implemented tick type");
		}
	}

	~RawMessageConverter() override
	{
		omd::DynamicTick::destroy(this->trd_tick_ptr);
	}

private:

	//An example of how to implement a dynamic tick descriptorand a dynamic tick, and how to submit the tick.
	void process_trd_tick(const char* original_symbol_name, int symbol_name_size, const omd::timeval_t& time)
	{
		if (false == this->trd_tick_descriptor_has_submitted)
		{
			omd::TickDescriptorDynamic new_td("RT_MSG_CONVERTER", false);
			const bool dont_compress_flag = true;

			double trade_price;
			float  trade_size;
			unsigned int   trade_side;
			omd::OT_uint64 trade_id;
			char   trade_exchange[8];
			std::string trade_condition;

			new_td.add_field("trade_price", omd::DataType::TYPE_DOUBLE, dont_compress_flag);
			new_td.add_field("trade_size", omd::DataType::TYPE_FLOAT, dont_compress_flag);
			new_td.add_field("trade_side", omd::DataType::TYPE_UINT32, dont_compress_flag);
			new_td.add_field("trade_id", omd::DataType::TYPE_UINT64, dont_compress_flag);
			new_td.add_string_field("trade_exchange", sizeof(this->trd_tick_struct.trade_exchange), dont_compress_flag);
			new_td.add_varstring_field("trade_condition");

			this->trd_tick_descriptor_handle = this->submit_tick_descriptor(new_td);
			this->trd_tick_ptr = omd::DynamicTick::create(this->trd_tick_descriptor_handle);
			this->trd_tick_descriptor_has_submitted = true;
		}

		int num_written_bytes;

		this->trd_tick_ptr->set_value(0, this->trd_tick_struct.trade_price);
		this->trd_tick_ptr->set_value(1, this->trd_tick_struct.trade_size);
		this->trd_tick_ptr->set_value(2, this->trd_tick_struct.trade_side);
		this->trd_tick_ptr->set_value(3, this->trd_tick_struct.trade_id);
		this->trd_tick_ptr->set_value(4, this->trd_tick_struct.trade_exchange, std::strlen(this->trd_tick_struct.trade_exchange), &num_written_bytes);
		this->trd_tick_ptr->set_value(5, this->trd_tick_struct.trade_condition.c_str(), this->trd_tick_struct.trade_condition.size(), &num_written_bytes);

		char symbol_buf[128];

		const char* suffix = "-TRD";
		if (symbol_name_size > sizeof(symbol_buf))
		{
			throw std::runtime_error("symbol_name string is too large");
		}

		std::memcpy(symbol_buf, original_symbol_name, symbol_name_size);
		std::memcpy(symbol_buf + symbol_name_size, suffix, 5); // '-''T''R''D''\0'

		submit_tick(symbol_buf, this->trd_tick_descriptor_handle, time, *this->trd_tick_ptr);

		// This call is made here for demonstration purposes only, to illustrate
		// how a data quality change can be reported.
		// In real implementations, submit_data_quality_change() should be invoked
		// only when it is required.
		submit_data_quality_change(symbol_buf, time, omd::DataQualityType::QUALITY_PATCHED);
	}

	//An example of how to implement TickDescriptorForStructand tick_struct, and how to submit the tick.
	void process_qte_tick(const char* original_symbol_name, int symbol_name_size, const omd::timeval_t& time)
	{
		if (false == this->qte_tick_descriptor_has_submitted)
		{
			omd::TickDescriptorForStruct<qte_tick_struct_t> tick_descriptor("RT_MSG_CONVERTER", false);

			TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor, bid_price)
			TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor, bid_size)
			TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor, ask_price)
			TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor, ask_size)
			TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor, bid_exchange)
			TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor, ask_exchange)
			TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor, quote_condition)

			this->qte_tick_descriptor_handle = submit_tick_descriptor(tick_descriptor);
			this->qte_tick_descriptor_has_submitted = true;
		}

		char symbol_buf[128];

		const char* suffix = "-QTE";

		std::memcpy(symbol_buf, original_symbol_name, symbol_name_size);
		std::memcpy(symbol_buf + symbol_name_size, suffix, 5); // '-''Q''T''E''\0'

		submit_tick(symbol_buf, this->qte_tick_descriptor_handle, time, &this->qte_tick_struct);
	}

	bool trd_tick_descriptor_has_submitted;
	bool qte_tick_descriptor_has_submitted;
	TickDescriptorHandle trd_tick_descriptor_handle;
	TickDescriptorHandle qte_tick_descriptor_handle;
	omd::DynamicTick* trd_tick_ptr;
	trd_tick_struct_t trd_tick_struct;
	qte_tick_struct_t qte_tick_struct;
};

// ***************** Creators **************************************************
extern "C" DLL_EXPORT omd::OneTickRawMessageConverter * register_raw_msg_to_tick_converter()
{
	return new RawMessageConverter();
}

extern "C" DLL_EXPORT void remove_raw_msg_to_tick_converter(omd::OneTickRawMessageConverter * converter_instance)
{
	delete converter_instance;
}