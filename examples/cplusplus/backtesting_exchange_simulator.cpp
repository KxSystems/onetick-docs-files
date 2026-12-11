#include <string>
#include <cstring>
#include <stdio.h>
#include <deque>
#include <map>
#include <cstdlib>
#include <algorithm>
#include <fstream>
#include <cmath>

#include "client_lib/onetick.h"
#include "client_lib/OneTickLibVersionCheck.h"


#ifdef _WIN32
#define DLL_EXPORT __declspec(dllexport)
#else
#define DLL_EXPORT
#endif

enum OrderStatus {
	OrderStatusPending = 0,
	OrderStatusOpen = 1,
	OrderStatusWaiting = 2,
	OrderStatusRejected = 3,
	OrderStatusCanceled = 4,
	OrderStatusExecuted = 5,
	OrderStatusExpired = 6,
	OrderStatusPendingCancel = 7,
	OrderStatusPendingReplace = 8,
	OrderStatusPendingExpire = 9,
	OrderStatusPendingReject = 10,
	OrderStatusRiskRejected = 11,
	OrderStatusPendingRiskReject = 12,
	OrderStatusGlobalOrderStatusEND = 13
};

class ExchangeSimulator : public omd::ExchangeSimulator
{
	std::fstream m_log;
	omd::OT_string m_order_book_query;
	omd::RequestGroup::otq_parameters_t m_order_book_query_params;
	int m_strategy_instance_id;
	int m_last_sent_order_id;
	int m_order_type_field_index;
	int m_action_type_field_index;
	int m_signal_field_index;
	int m_security_field_index;
	int m_size_field_index;
	int m_price_field_index;
	int m_short_sale_flag_index;
	int m_refno_field_index;
	int m_client_ref1_field_index;
	int m_destination_field_index;
	bool m_tick_descriptors_registered;

	struct trade_upd_tick_t
	{
		omd::OT_int64 entered;
		omd::OT_double exec_price;
		omd::OT_int32 exec_size;
		omd::OT_int16 short_sale_flag;
		char side[1];
		char client_ref1[50];
		char refno[50];

		static void init_tick_descriptor(omd::TickDescriptorForStruct<trade_upd_tick_t>& tick_descriptor_out_arg)
		{
			TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor_out_arg, entered);
			TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor_out_arg, exec_price);
			TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor_out_arg, exec_size);
			TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor_out_arg, short_sale_flag);
			TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor_out_arg, side);
			TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor_out_arg, client_ref1);
			TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor_out_arg, refno);
		}
	};

	struct order_upd_tick_t
	{
		omd::OT_double price;
		omd::OT_int32 orig_size;
		omd::OT_int32 live_size;
		omd::OT_int32 exec_size;
		omd::OT_int32 reject_size;
		omd::OT_int16 order_type;
		omd::OT_int16 order_status;
		char side[1];
		char client_ref1[50];
		char refno[50];

		static void init_tick_descriptor(omd::TickDescriptorForStruct<order_upd_tick_t>& tick_descriptor_out_arg)
		{
			TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor_out_arg, price);
			TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor_out_arg, orig_size);
			TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor_out_arg, live_size);
			TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor_out_arg, exec_size);
			TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor_out_arg, reject_size);
			TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor_out_arg, order_type);
			TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor_out_arg, order_status);
			TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor_out_arg, side);
			TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor_out_arg, client_ref1);
			TICK_DESCRIPTOR_ADD_FIELD(tick_descriptor_out_arg, refno);
		}
	};

	typedef std::pair<omd::OT_string, trade_upd_tick_t> security_trade_upd_t;
	typedef std::deque<security_trade_upd_t> security_trade_upds_t;
	security_trade_upds_t security_trade_upds;

	typedef std::pair<omd::OT_string, order_upd_tick_t> security_order_upd_t;
	typedef std::deque<security_order_upd_t> security_order_upds_t;
	security_order_upds_t security_order_upds;

	struct order_data_t
	{
		omd::OT_string security;
		omd::OT_string client_ref1;
		omd::OT_string refno;
		omd::OT_string destination;
		omd::OT_int64 time_entered;
		omd::OT_double price;
		omd::OT_int32 size;
		omd::OT_int32 orig_size;
		omd::OT_int16 short_sale_flag;
		bool is_limit;
		bool is_buy;
	};

	typedef std::multimap<omd::timeval_t, order_data_t> order_datas_t;
	order_datas_t m_outstanding_orders;

	typedef std::map<omd::OT_string, order_datas_t::iterator> order_data_per_refno_t;
	order_data_per_refno_t m_order_data_per_refno;

	omd::OT_int64 m_half_life;
	typedef std::multimap<omd::OT_int64, int> impact_per_symbol_t;
	typedef std::map<std::string, impact_per_symbol_t> impact_t;
	impact_t m_buy_side_impact;
	impact_t m_sell_side_impact;

public:
	ExchangeSimulator(const omd::OT_string& feedback_queue_db, int strategy_instance_id, omd::NameValuePairs const &name_value_pairs)
		: m_strategy_instance_id(strategy_instance_id)
		, m_last_sent_order_id(0)
		, m_order_type_field_index(-1)
		, m_action_type_field_index(-1)
		, m_signal_field_index(-1)
		, m_security_field_index(-1)
		, m_size_field_index(-1)
		, m_price_field_index(-1)
		, m_short_sale_flag_index(-1)
		, m_refno_field_index(-1)
		, m_client_ref1_field_index(-1)
		, m_destination_field_index(-1)
		, m_tick_descriptors_registered(false)
		, m_half_life(0)
	{
		std::string log_path;
		std::string security;
		int size = name_value_pairs.size();
		for(int i = 0; i < size; ++i)
		{
			const omd::NameValuePair& name_value_pair = name_value_pairs.get_name_value_pair(i);
			if(std::strcmp(name_value_pair.get_name(), "ORDER_BOOK_QUERY") == 0)
			{
				m_order_book_query = name_value_pair.get_value();
			}
			else if(std::strcmp(name_value_pair.get_name(), "ORDER_BOOK_QUERY_PARAMS") == 0)
			{
				omd::OtqQuery::parse_otq_parameters_string(name_value_pair.get_value(), &m_order_book_query_params);
			}
			else if(std::strcmp(name_value_pair.get_name(), "LOG_DIR") == 0)
			{
				log_path = name_value_pair.get_value();
			}
			else if(std::strcmp(name_value_pair.get_name(), "_SECURITY") == 0)
			{
				security = name_value_pair.get_value();
			}
			else if(std::strcmp(name_value_pair.get_name(), "HALF_LIFE") == 0)
			{
				m_half_life = std::strtol(name_value_pair.get_value(), 0, 0);
			}
		}
		if(log_path.empty() == false)
		{
			char strategy_instance_id[25];
			sprintf(strategy_instance_id, "%d", m_strategy_instance_id);
			log_path += "/";
			log_path += strategy_instance_id;
			log_path += "_";
			log_path += security;
			log_path += ".txt";
			m_log.open(log_path.c_str(), std::fstream::out | std::fstream::trunc);
		}
		if(m_order_book_query.empty() == true)
		{
			std::string msg=std::string("Non-empty values need to be specified for following exchange simulator parameters: ORDER_BOOK_QUERY.");
			throw omd::Exception(msg.c_str());
		}
	}

	void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor)
	{
		m_order_type_field_index = -1;
		m_action_type_field_index = -1;
		m_signal_field_index = -1;
		m_security_field_index = -1;
		m_size_field_index = -1;
		m_price_field_index = -1;
		m_short_sale_flag_index = -1;
		m_refno_field_index = -1;
		m_client_ref1_field_index = -1;
		m_destination_field_index = -1;
		int num_fields = tick_descriptor.get_num_of_fields();
		for(int i = 0; i < num_fields; ++i)
		{
			const omd::TickField& tick_field = tick_descriptor.get_field(i);
			if(std::strcmp(tick_field.get_name(), "SIGNAL") == 0)
			{
				m_signal_field_index = i;
			}
			else if(std::strcmp(tick_field.get_name(), "SYMBOL_NAME") == 0)
			{
				m_security_field_index = i;
			}
			else if(std::strcmp(tick_field.get_name(), "SIZE") == 0)
			{
				m_size_field_index = i;
			}
			else if(std::strcmp(tick_field.get_name(), "PRICE") == 0)
			{
				m_price_field_index = i;
			}
			else if(std::strcmp(tick_field.get_name(), "ORDER_TYPE") == 0)
			{
				m_order_type_field_index = i;
			}
			else if(std::strcmp(tick_field.get_name(), "ACTION_TYPE") == 0)
			{
				m_action_type_field_index = i;
			}
			else if(std::strcmp(tick_field.get_name(), "SHORT_SALE_FLAG") == 0)
			{
				m_short_sale_flag_index = i;
			}
			else if(std::strcmp(tick_field.get_name(), "REFNO") == 0)
			{
				m_refno_field_index = i;
			}
			else if(std::strcmp(tick_field.get_name(), "CLIENT_REF1") == 0)
			{
				m_client_ref1_field_index = i;
			}
			else if(std::strcmp(tick_field.get_name(), "DESTINATION") == 0)
			{
				m_destination_field_index = i;
			}
		}
		if(m_action_type_field_index == -1)
		{
			std::string msg=std::string("Exchange simulator: input tick doesn't have ACTION_TYPE field.");
			throw omd::Exception(msg.c_str());
		}
		 if(m_tick_descriptors_registered == false)
		 {
			 omd::TickDescriptorForStruct<trade_upd_tick_t> output_tick_descriptor_trade_upd("TRADE_UPD", false);
			 trade_upd_tick_t::init_tick_descriptor(output_tick_descriptor_trade_upd);
			 register_tick_descriptor(output_tick_descriptor_trade_upd);
			 omd::TickDescriptorForStruct<order_upd_tick_t> output_tick_descriptor_order_upd("ORDER_UPD", false);
			 order_upd_tick_t::init_tick_descriptor(output_tick_descriptor_order_upd);
			 register_tick_descriptor(output_tick_descriptor_order_upd);
			 m_tick_descriptors_registered = true;
		 }
	}

	void process_event(class omd::Tick const &input_tick, omd::timeval_t timestamp)
	{
		std::string action_type; 
		omd_Tick_get_string_by_index(input_tick, m_action_type_field_index, action_type);
		std::string destination;
		if(m_destination_field_index != -1)
		{
			omd_Tick_get_string_by_index(input_tick, m_destination_field_index, destination);
		}
		if(action_type != "Entry")
		{
			if(action_type == "Cancel")
			{
				if(m_refno_field_index == -1)
				{
					std::string msg=std::string("Exchange simulator: input tick with 'Cancel' action type must have 'REFNO' field.");
					throw omd::Exception(msg.c_str());
				}
				std::string refno; 
				omd_Tick_get_string_by_index(input_tick, m_refno_field_index, refno);
				cancel_order(timestamp, refno.c_str());
				return;
			}
			else if(action_type == "Replace")
			{
				if(m_refno_field_index == -1 || m_size_field_index == -1 || m_price_field_index == -1)
				{
					std::string msg=std::string("Exchange simulator: input tick with 'Replace' action type must have the following fields: 'REFNO', 'SIZE' and 'PRICE'.");
					throw omd::Exception(msg.c_str());
				}
				std::string refno; 
				omd_Tick_get_string_by_index(input_tick, m_refno_field_index, refno);
				std::string client_ref1;
				omd_Tick_get_string_by_index(input_tick, m_client_ref1_field_index, client_ref1);
				replace_order(refno.c_str(), client_ref1.c_str(), destination.c_str(), input_tick.get_double(m_price_field_index), input_tick.get_int(m_size_field_index));
				return;
			}
			std::string msg=std::string("Exchange simulator: invalid action type is specified: ") + action_type;
			throw omd::Exception(msg.c_str());
		}

		if(m_order_type_field_index == -1)
		{
			std::string msg=std::string("Exchange simulator: input tick with 'Limit' or 'Market' order type does not have ORDER_TYPE field.");
			throw omd::Exception(msg.c_str());
		}
		std::string order_type;
		omd_Tick_get_string_by_index(input_tick, m_order_type_field_index, order_type);
		bool is_limit = true;
		if(order_type.empty() == false && order_type != "Limit")
		{
			is_limit = false;
			if(order_type != "Market")
			{
				std::string msg=std::string("Exchange simulator: unsupported order type, supported order types are: Limit, Market.");
				throw omd::Exception(msg.c_str());
			}
		}
		if(m_signal_field_index == -1 || m_security_field_index == -1 || m_size_field_index == -1 || m_client_ref1_field_index == -1 || (is_limit == true && m_price_field_index == -1))
		{
			std::string msg=std::string("Exchange simulator: input tick with 'Limit' or 'Market' order type does not have mandatory fields, mandatory fields are: SIGNAL, SYMBOL_NAME, SIZE, ORDER_TYPE, ACTION_TYPE and PRICE(the last one for 'Limit' order type only).");
			throw omd::Exception(msg.c_str());
		}
		std::string signal;
		omd_Tick_get_string_by_index(input_tick, m_signal_field_index, signal);
		char side = signal[0];
		if (side != 'B' && side != 'S')
		{
			std::string msg=std::string("Exchange simulator: SIGNAL field value should be one of the following: 'B','S'.");
			throw omd::Exception(msg.c_str());
		}

		std::string security;
		omd_Tick_get_string_by_index(input_tick, m_security_field_index, security);

		order_data_t order_data;
		order_data.security = security.c_str();
		order_data.time_entered = timestamp.get_msec();
		order_data.price = (m_price_field_index != -1) ? input_tick.get_double(m_price_field_index) : 0.0;
		order_data.size = input_tick.get_int(m_size_field_index);
		order_data.orig_size = order_data.size;
		order_data.is_buy = (side == 'B');
		order_data.is_limit = is_limit;
		order_data.short_sale_flag = (m_short_sale_flag_index != -1) ? input_tick.get_int(m_short_sale_flag_index) : 0;
		order_data.destination = destination.c_str();

		std::string client_ref1;
		omd_Tick_get_string_by_index(input_tick, m_client_ref1_field_index, client_ref1);
		order_data.client_ref1 = client_ref1.c_str();

		open_order(timestamp, order_data);
	}

	virtual void process_simulated_event(omd::OT_string* security, class omd::Tick *output_tick, omd::timeval_t *timestamp, char const *tick_type)
	{
		if(std::strcmp(tick_type, "ORDER_UPD") == 0)
		{
			*security = security_order_upds.front().first;
			order_upd_tick_t& order_upd_tick = security_order_upds.front().second;
			output_tick->set_value("price", order_upd_tick.price);
			output_tick->set_value("orig_size", order_upd_tick.orig_size);
			output_tick->set_value("live_size", order_upd_tick.live_size);
			output_tick->set_value("exec_size", order_upd_tick.exec_size);
			output_tick->set_value("reject_size", order_upd_tick.reject_size);
			output_tick->set_value("order_type", order_upd_tick.order_type);
			output_tick->set_value("order_status", order_upd_tick.order_status);
			int num_written_bytes;
			output_tick->set_value("side", order_upd_tick.side, sizeof(order_upd_tick.side), &num_written_bytes);
			output_tick->set_value("client_ref1", order_upd_tick.client_ref1, sizeof(order_upd_tick.client_ref1), &num_written_bytes);
			output_tick->set_value("refno", order_upd_tick.refno, sizeof(order_upd_tick.refno), &num_written_bytes);
			security_order_upds.pop_front();
		}
		else
		{
			*security = security_trade_upds.front().first;
			trade_upd_tick_t& trade_upd_tick = security_trade_upds.front().second;
			output_tick->set_value("entered", trade_upd_tick.entered);
			output_tick->set_value("exec_price", trade_upd_tick.exec_price);
			output_tick->set_value("exec_size", trade_upd_tick.exec_size);
			output_tick->set_value("short_sale_flag", trade_upd_tick.short_sale_flag);
			int num_written_bytes;
			output_tick->set_value("side", trade_upd_tick.side, sizeof(trade_upd_tick.side), &num_written_bytes);
			output_tick->set_value("client_ref1", trade_upd_tick.client_ref1, sizeof(trade_upd_tick.client_ref1), &num_written_bytes);
			output_tick->set_value("refno", trade_upd_tick.refno, sizeof(trade_upd_tick.refno), &num_written_bytes);
			security_trade_upds.pop_front();
		}
	}

	virtual void process_timer_event(omd::timeval_t timestamp, bool *need_timer_events_flag)
	{
		*need_timer_events_flag = true;
		while(m_outstanding_orders.empty() == false && m_outstanding_orders.begin()->first <= timestamp)
		{
			process_outstanding_order(timestamp);
		}
	}

	void open_order(omd::timeval_t timestamp, order_data_t& order_data)
	{
		char order_id[25];
		sprintf(order_id,"%d",++m_last_sent_order_id);
		order_data.refno = order_id;
		order_upd_tick_t order_upd_tick;
		order_upd_tick.price = order_data.price;
		order_upd_tick.orig_size = order_data.size;
		order_upd_tick.exec_size = 0;
		order_upd_tick.live_size = order_data.size;
		order_upd_tick.reject_size = 0;
		order_upd_tick.order_type = (order_data.is_limit == false) ? 0 : 1;
		order_upd_tick.order_status = OrderStatusOpen;
		order_upd_tick.side[0] = (order_data.is_buy == true) ? 'B' : 'S';
		strncpy(order_upd_tick.client_ref1, order_data.client_ref1.c_str(), sizeof(order_upd_tick.client_ref1));
		strncpy(order_upd_tick.refno, order_data.refno.c_str(), sizeof(order_upd_tick.refno));
		security_order_upds.push_back(security_order_upds_t::value_type(order_data.security, order_upd_tick));
		registering_order(order_data);
		process_simulated_events(timestamp, "ORDER_UPD", 1);

		m_order_data_per_refno[order_id] = m_outstanding_orders.insert(order_datas_t::value_type(omd::timeval_t(), order_data));

		process_outstanding_order(timestamp);
	}

	void cancel_order(omd::timeval_t timestamp, const omd::OT_string& refno)
	{
		order_data_per_refno_t::iterator it = m_order_data_per_refno.find(refno);
		if(it == m_order_data_per_refno.end())
		{
			return;
		}

		order_data_t& order_data = it->second->second;
		canceling_order(order_data);
		order_upd_tick_t order_upd_tick;
		order_upd_tick.price = order_data.price;
		order_upd_tick.orig_size = order_data.orig_size;
		order_upd_tick.exec_size = order_data.orig_size - order_data.size;
		order_upd_tick.live_size = 0;
		order_upd_tick.reject_size = order_data.size;
		order_upd_tick.order_type = (order_data.is_limit == false) ? 0 : 1;
		order_upd_tick.order_status = OrderStatusCanceled;
		order_upd_tick.side[0] = (order_data.is_buy == true) ? 'B' : 'S';
		strncpy(order_upd_tick.client_ref1, order_data.client_ref1.c_str(), sizeof(order_upd_tick.client_ref1));
		strncpy(order_upd_tick.refno, order_data.refno.c_str(), sizeof(order_upd_tick.refno));
		security_order_upds.push_back(security_order_upds_t::value_type(order_data.security, order_upd_tick));
		m_outstanding_orders.erase(it->second);
		m_order_data_per_refno.erase(it);
		process_simulated_events(timestamp, "ORDER_UPD", 1);
	}

	void replace_order(const omd::OT_string& refno, const omd::OT_string& client_ref1, const omd::OT_string& destination, omd::OT_double price, omd::OT_int32 size)
	{
		order_data_per_refno_t::iterator it = m_order_data_per_refno.find(refno);
		if(it == m_order_data_per_refno.end())
		{
			return;
		}

		order_data_t& order_data = it->second->second;
		order_data.price = price;
		order_data.size = size;
		order_data.orig_size = size;
		order_data.destination = destination;
		order_data.client_ref1 = client_ref1;
		replacing_order(order_data);
	}

	void apply_impact(omd::timeval_t timestamp, const char* security, omd::OT_order_book& order_book, bool is_buy)
	{
		if(m_half_life == 0)
		{
			return;
		}
		impact_per_symbol_t& impact_per_symbol = (is_buy == true) ? m_buy_side_impact[security] : m_sell_side_impact[security];
		int impact_size = 0;
		for(impact_per_symbol_t::iterator it = impact_per_symbol.begin(); it != impact_per_symbol.end(); )
		{
			const double mult = std::log(2.0) * (-1);
			int impact = static_cast<int>(std::exp(mult * (timestamp.get_msec() - it->first) / m_half_life) * it->second);
			if(impact == 0)
			{
				impact_per_symbol.erase(it++);
			}
			else
			{
				++it;
			}
			impact_size += impact;
		}
		const int size = is_buy == true ? order_book.get_buy_levels_count() : order_book.get_sell_levels_count();
		for(int i = 0; impact_size > 0 && i < size; ++i)
		{
			omd::OT_order_book::book_level& book_level = (is_buy == true) ? order_book.get_sell_level(i) : order_book.get_buy_level(i);
			int partial_impact = (impact_size > book_level.size) ? book_level.size : impact_size;
			book_level.size -= partial_impact;
			impact_size -= partial_impact;
		}
	}

	void process_outstanding_order(omd::timeval_t timestamp)
	{
		order_datas_t::iterator outstanding_order_it = m_outstanding_orders.begin();
		order_data_t& outstanding_order = outstanding_order_it->second;
		omd::OT_order_book order_book;
		omd::timeval_t next_timestamp = timestamp;
		omd::OT_order_book_cache_manager::get_order_book(outstanding_order.security.c_str(), m_order_book_query.c_str(), m_order_book_query_params, 0, timestamp, outstanding_order.destination.c_str(), get_connection(), &order_book, &next_timestamp);
		apply_impact(timestamp, outstanding_order.security.c_str(), order_book, outstanding_order.is_buy);
		processing_order(outstanding_order, order_book);
		int num_levels = (outstanding_order.is_buy == true) ? order_book.get_sell_levels_count() : order_book.get_buy_levels_count();
		int size = outstanding_order.size;
		int num_events = 0;
		for(int i = 0; i < num_levels && size > 0; ++i)
		{
			omd::OT_order_book::book_level book_level = (outstanding_order.is_buy == true) ? order_book.get_sell_level(i) : order_book.get_buy_level(i);
			if(outstanding_order.is_limit == true && ((outstanding_order.is_buy == true) ? (outstanding_order.price < book_level.price) : (outstanding_order.price > book_level.price)))
			{
				break;
			}
			if(book_level.size == 0)
			{
				continue;
			}
			int partial_fill_size = (size > book_level.size) ? book_level.size : size;
			size -= partial_fill_size;
			order_upd_tick_t order_upd_tick;
			order_upd_tick.price = book_level.price;
			order_upd_tick.orig_size = outstanding_order.orig_size;
			order_upd_tick.live_size = size;
			order_upd_tick.exec_size = order_upd_tick.orig_size - order_upd_tick.live_size;
			order_upd_tick.reject_size = 0;
			order_upd_tick.order_type = (outstanding_order.is_limit == false) ? 0 : 1;
			order_upd_tick.order_status = order_upd_tick.live_size == 0 ? OrderStatusExecuted : OrderStatusOpen;
			order_upd_tick.side[0] = (outstanding_order.is_buy == true) ? 'B' : 'S';
			strncpy(order_upd_tick.client_ref1, outstanding_order.client_ref1.c_str(), sizeof(order_upd_tick.client_ref1));
			strncpy(order_upd_tick.refno, outstanding_order.refno.c_str(), sizeof(order_upd_tick.refno));
			security_order_upds.push_back(security_order_upds_t::value_type(outstanding_order.security, order_upd_tick));
			trade_upd_tick_t trade_upd_tick;
			trade_upd_tick.entered = outstanding_order.time_entered;
			trade_upd_tick.exec_price = book_level.price;
			trade_upd_tick.exec_size = partial_fill_size;
			trade_upd_tick.short_sale_flag = outstanding_order.short_sale_flag;
			trade_upd_tick.side[0] = order_upd_tick.side[0];
			strncpy(trade_upd_tick.client_ref1, outstanding_order.client_ref1.c_str(), sizeof(trade_upd_tick.client_ref1));
			strncpy(trade_upd_tick.refno, outstanding_order.refno.c_str(), sizeof(trade_upd_tick.refno));
			security_trade_upds.push_back(security_trade_upds_t::value_type(outstanding_order.security, trade_upd_tick));
			++num_events;
		}
		if(m_half_life != 0)
		{
			((outstanding_order.is_buy == true) ? m_buy_side_impact : m_sell_side_impact)[outstanding_order.security.c_str()].insert(impact_per_symbol_t::value_type(timestamp.get_msec(), outstanding_order.size - size));
		}
		if(size > 0)
		{
			next_timestamp = (std::min)(next_timestamp,omd::timeval_t(omd::OT_time_msec(timestamp.get_msec() + 1000)));
			outstanding_order.size = size;
			m_order_data_per_refno[outstanding_order.refno] = m_outstanding_orders.insert(order_datas_t::value_type(next_timestamp, outstanding_order));
			m_outstanding_orders.erase(outstanding_order_it);
			scheduling_processing(next_timestamp.get_msec());
			add_timer(next_timestamp);
		}
		else
		{
			m_order_data_per_refno.erase(outstanding_order.refno);
			m_outstanding_orders.erase(outstanding_order_it);
		}
		process_simulated_events(timestamp, "ORDER_UPD", num_events);
		process_simulated_events(timestamp, "TRADE_UPD", num_events);
	}

	void canceling_order(const order_data_t& order_data)
	{
		if(m_log.is_open() == false)
		{
			return;
		}
		m_log << order_data.time_entered << ": Canceling order " << order_data.refno.c_str() << std::endl;
	}
	void registering_order(const order_data_t& order_data)
	{
		if(m_log.is_open() == false)
		{
			return;
		}
		m_log << order_data.time_entered << ": Registering";
		do_common_writing_stuff(order_data);
	}
	void replacing_order(const order_data_t& order_data)
	{
		if(m_log.is_open() == false)
		{
			return;
		}
		m_log << order_data.time_entered << ": Replacing";
		do_common_writing_stuff(order_data);
		m_log << std::endl;
	}
	void processing_order(const order_data_t& order_data, const omd::OT_order_book& order_book)
	{
		if(m_log.is_open() == false)
		{
			return;
		}
		m_log << order_data.time_entered << ": Matching";
		do_common_writing_stuff(order_data);
		m_log << "against the following book:" << std::endl;
		int num_levels = (order_data.is_buy == true) ? order_book.get_sell_levels_count() : order_book.get_buy_levels_count();
		int num_events = 0;
		for(int i = 0; i < num_levels; ++i)
		{
			omd::OT_order_book::book_level book_level = (order_data.is_buy == true) ? order_book.get_sell_level(i) : order_book.get_buy_level(i);
			m_log << "size: "<< book_level.size << " price: " <<book_level.price << "\n";
		}
		m_log << std::endl;
	}
	void scheduling_processing(omd::OT_int64 next_timestamp)
	{
		if(m_log.is_open() == false)
		{
			return;
		}
		m_log << "Rescheduling order processing for " << next_timestamp << " ...\n" <<std::endl;
	}

private:
	void do_common_writing_stuff(const order_data_t& order_data)
	{
		m_log << " order " << order_data.refno.c_str();
		m_log << ": client_ref1 - " << order_data.client_ref1.c_str();
		m_log << ", security - " << order_data.security.c_str();
		m_log << ", type - " << (order_data.is_limit == true ? "Limit" : "Market");
		m_log << ", side - " << (order_data.is_buy == true ? "BUY" : "SELL");
		m_log << ", size - " << order_data.size;
		m_log << ", original size - " << order_data.orig_size;
		m_log << ", price - " << order_data.price;
		m_log << ", destination - " << order_data.destination.c_str();
		m_log << ", short sale - " << (order_data.short_sale_flag == true ? "true" : "false") << std::endl;
	}
};

extern "C" DLL_EXPORT omd::ExchangeSimulator* get_simulator(char const *order_data_db, int instance_id, omd::NameValuePairs const &name_value_pairs)
{
	ONE_TICK_LIB_VERSION_CHECK_FOR_MODULE("backtesting_exchange_simulator");
	return new ExchangeSimulator(order_data_db, instance_id, name_value_pairs);
}

extern "C" DLL_EXPORT void delete_simulator(omd::ExchangeSimulator* exchange_simulator)
{
	delete exchange_simulator;
}
