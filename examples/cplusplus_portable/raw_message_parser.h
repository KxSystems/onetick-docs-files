#ifndef raw_message_parser_h_defined
#define raw_message_parser_h_defined

#include <cstring>
#include <exception>
#include <stdexcept>
#include <string>
#include <sstream>

struct trd_tick_struct_t
{
	double trade_price;
	float  trade_size;
	unsigned int   trade_side;
	omd::OT_uint64 trade_id;
	char   trade_exchange[8];
	std::string trade_condition;    //varstring field
};

struct qte_tick_struct_t
{
	double bid_price;
	float  bid_size;
	double ask_price;
	float  ask_size;
	char   bid_exchange[8];
	char   ask_exchange[8];
	char   quote_condition[10];
};

enum tick_type_enum
{
	TRD = 0,
	QTE
};

static tick_type_enum detect_tick_type(const char* buf, int size)
{
	if (size < 4)
		throw std::runtime_error("buffer too small");

	if (std::strncmp(buf, "TRD,", 4) == 0)
		return TRD;

	if (std::strncmp(buf, "QTE,", 4) == 0)
		return QTE;

	throw std::runtime_error("unknown tick type");
}

void parse_trd(const char* start, int size, trd_tick_struct_t& trd_tick_struct)
{
	const char* end = start + size;
	char* endp = nullptr;
	start = start + 4; // skip "TRD,"

	// trade_price
	trd_tick_struct.trade_price = std::strtod(start, &endp);
	start = endp + 1; // skip ','

	// trade_size
	trd_tick_struct.trade_size = std::strtof(start, &endp);
	start = endp + 1;

	// trade_side (0 or 1)
	trd_tick_struct.trade_side = static_cast<unsigned int>(std::strtoul(start, &endp, 10));
	start = endp + 1;

	// trade_id
	trd_tick_struct.trade_id = std::strtoull(start, &endp, 10);
	start = endp + 1;

	// trade_exchange
	const char* comma = std::strchr(start, ',');
	size_t len = comma - start;

	if (len > sizeof(trd_tick_struct.trade_exchange))
	{
		std::ostringstream oss;
		oss << "trade_exchange length must not exceed" << sizeof(trd_tick_struct.trade_exchange) << " characters";
		throw std::runtime_error(oss.str());
	}

	std::memcpy(trd_tick_struct.trade_exchange, start, len);
	if (len < sizeof(trd_tick_struct.trade_exchange))
	{
		trd_tick_struct.trade_exchange[len] = '\0';
	}
	start = comma + 1;

	// trade_condition (last field)
	trd_tick_struct.trade_condition.assign(start, end - start);
}

void parse_qte(const char* start, int size, qte_tick_struct_t& qte_tick_struct)
{
	const char* end = start + size;
	char* endp = nullptr;
	start = start + 4; // skip "QTE,"

	// bid_price
	qte_tick_struct.bid_price = std::strtod(start, &endp);
	start = endp + 1; // skip ','

	// bid_size
	qte_tick_struct.bid_size = std::strtof(start, &endp);
	start = endp + 1;

	// ask_price
	qte_tick_struct.ask_price = std::strtod(start, &endp);
	start = endp + 1;

	// ask_size
	qte_tick_struct.ask_size = std::strtof(start, &endp);
	start = endp + 1;

	// bid_exchange
	const char* comma = std::strchr(start, ',');
	const size_t bid_exchange_len = comma - start;

	if (bid_exchange_len > sizeof(qte_tick_struct.bid_exchange))
	{
		std::ostringstream oss;
		oss << "bid_exchange length must not exceed" << sizeof(qte_tick_struct.bid_exchange) << " characters";
		throw std::runtime_error(oss.str());
	}

	std::memcpy(qte_tick_struct.bid_exchange, start, bid_exchange_len);
	if (bid_exchange_len < sizeof(qte_tick_struct.bid_exchange))
	{
		qte_tick_struct.bid_exchange[bid_exchange_len] = '\0';
	}
	start = comma + 1;

	// ask_exchange
	comma = std::strchr(start, ',');
	const size_t ask_exchange_len = comma - start;

	if (ask_exchange_len > sizeof(qte_tick_struct.ask_exchange))
	{
		std::ostringstream oss;
		oss << "ask_exchange length must not exceed" << sizeof(qte_tick_struct.ask_exchange) << " characters";
		throw std::runtime_error(oss.str());
	}

	std::memcpy(qte_tick_struct.ask_exchange, start, ask_exchange_len);
	if (ask_exchange_len < sizeof(qte_tick_struct.ask_exchange))
	{
		qte_tick_struct.ask_exchange[ask_exchange_len] = '\0';
	}
	start = comma + 1;

	// quote_condition (last field)
	const size_t quote_condition_len = end - start;

	if (quote_condition_len > sizeof(qte_tick_struct.quote_condition))
	{
		std::ostringstream oss;
		oss << "quote_condition length must not exceed" << sizeof(qte_tick_struct.quote_condition) << " characters";
		throw std::runtime_error(oss.str());
	}

	std::memcpy(qte_tick_struct.quote_condition, start, quote_condition_len);
	if (quote_condition_len < sizeof(qte_tick_struct.quote_condition))
	{
		qte_tick_struct.quote_condition[quote_condition_len] = '\0';
	}
}

#endif