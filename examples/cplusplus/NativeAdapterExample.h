#include "client_lib/onetick.h"
#include "client_lib/OneTickUtil.h"

#include <string>

// This example demonstrates the general use cases of NativeAdapter base class.
// The classes derived from NativeAdapter class should call the base class members
//  to record normalized data.
// Consult C++ API documentation for description of specific functions.
// Specifically, client code should handle synchronization issues 
//  that arise from asynchronous execution of run() function
//  and calls of add_symbol()/remove_symbol() functions.
class NativeAdapterExample : public omd::NativeAdapter
{
	class PerSymbolData
	{
	public:
		PerSymbolData(std::string symbolName, omd::OT_int64 closure_id):tick_cache(NULL),closure_id(0),last_open(100),last_close(1000.0) {
			// The closure_id is being cached to be used when submitting the tick to the underlying engine.
			this->closure_id = closure_id;
			this->id = symbolName;
			
			// Creating a symbol for "DAY" tick type.
			this->symbol = symbolName + "-DAY";
		}
		
	public:
		omd::DynamicTick* tick_cache;
		omd::OT_int64 closure_id;

		// Data fields which are being used to update the values of successive ticks.
		long long last_open;
		double last_close;
		std::string id;
		std::string symbol;
	};

	class lock
	{
		omd::OneTickUtil::Mutex &m_;
	public:
		lock(omd::OneTickUtil::Mutex &m):m_(m){
			m_.lock();
		}
		~lock() {
			m_.unlock();
		}
	};

	typedef std::map<std::string,PerSymbolData> PerSymbolDataMap;

	typedef std::pair<std::string, omd::OT_int64> SymbolClosurePair_t;
	typedef std::list<SymbolClosurePair_t> SymbolClosureList_t;
	typedef std::list<std::string> SymbolList_t;

private:
	PerSymbolDataMap subscribed_symbols;

	SymbolClosureList_t symbols_to_subscribe;
	SymbolList_t symbols_to_unsubscribe;
	omd::OneTickUtil::Mutex addSymbolMutex;
	omd::OneTickUtil::Mutex removeSymbolMutex;
	
public:
	NativeAdapterExample();
	virtual bool supports_multiple_instances() const;
	virtual bool supports_subscription_closure() const;
	virtual void add_symbol(const char * symbol, const char * subscription_token, omd::OT_int64 closure_id);
	virtual void remove_symbol(const char * symbol, const char * subscription_token);
	
	virtual void run();
	virtual void destroy();
};
