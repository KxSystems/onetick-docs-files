#include "client_lib/onetick.h"
#include "client_lib/OneTickUtil.h"
#include "RTAdapterExample.h"

#include <string>

RTAdapterExample::RTAdapterExample() {
	// This will trigger automatic submission of heartbeat messages  every second.
	this->enable_auto_heartbeat_generation();
}

bool RTAdapterExample::supports_multiple_instances() const {
	return true;
}
	
bool RTAdapterExample::supports_subscription_closure() const {
	return true;
}
	
void RTAdapterExample::add_symbol(const char * symbol, const char * subscription_token, omd::OT_int64 closure_id) {
	// Synchronizes modifications and read operations to symbols_to_subscribe.
	lock scopeLock(addSymbolMutex);

	// Here we usually would need to subscribe for new symbols.
	// It is recommended not to subscribe and wait for the response in callback method
	//  rather to cache subscription requests and process them later from run() function.
	this->symbols_to_subscribe.push_back(SymbolClosurePair_t(symbol,closure_id));
}
	
void RTAdapterExample::remove_symbol(const char * symbol, const char * subscription_token) {
	// Synchronizes modifications and read operations to symbols_to_unsubscribe.
	lock scopeLock(removeSymbolMutex);


	// Here we usually would need to unsubscribe from subscribed symbols.
	// It is recommended not to process unsubscription and wait for the response in callback method
	//  rather to cache the requests and process them later from run() function.
	this->symbols_to_unsubscribe.push_front(symbol);
}

void RTAdapterExample::run() {
	// This is the feed handled method which will be started in a separate thread
	//  when 'start()' method of the adapter is invoked.
	// Note that in case of CEP, the start() will be invoked from the OneTick library.

	try {
		while (adapter_exit_requested() == false)
		{
			// Subscribing to new symbols
			{
				// Synchronizes modifications and read operations to symbols_to_subscribe.
				lock scopeLock(addSymbolMutex);

				SymbolClosureList_t::iterator it = this->symbols_to_subscribe.begin();
				for(; it!=this->symbols_to_subscribe.end(); ++it) {
					//In this example, instead of subscribing to symbols we will store subscribed symbols
					//in subscribed_symbols and later we will submit ticks for these symbols.
					SymbolClosurePair_t symbol_data = *it;
					std::string symbol = symbol_data.first;
					omd::OT_int64 closure_id = symbol_data.second;
					this->subscribed_symbols.insert( PerSymbolDataMap::value_type ( symbol, PerSymbolData(symbol, closure_id) ) );
				}
				this->symbols_to_subscribe.clear();
			}

			// Unsubscribing from old symbols
			{
				// Synchronizes modifications and read operations to symbols_to_unsubscribe.
				lock scopeLock(removeSymbolMutex);

				SymbolList_t::iterator it = this->symbols_to_unsubscribe.begin();
				for(; it != this->symbols_to_unsubscribe.end(); ++it) {
					// In this example, instead of unsubscribing from symbols we will remove symbols
					// from subscribed_symbols so that we don't submit ticks for these symbols later.
					std::string symbol = *it;

					PerSymbolData cached_entry = this->subscribed_symbols.find(symbol)->second;
					this->subscribed_symbols.erase(symbol);

					// The adapter shall take case of the lifetime of DynamicTicks returned by create_dynamic_tick() method.
					// destroy_dynamic_tick() should be called for those.
					if(cached_entry.tick_cache != NULL) {
						this->destroy_fidval_msg(cached_entry.tick_cache);
					}
				}
				this->symbols_to_unsubscribe.clear();
			}

			// Submit ticks.
			// Generally client application will get ticks from FEED and submit them to OneTick.
			// In this example we will generate ticks for symbols from subscribed_symbols and submit them.
			{
				omd::timeval_t cur_time;
				
				PerSymbolDataMap::iterator symbols_copy_iter = this->subscribed_symbols.begin();
				int count = 0;
				
				for (;
					symbols_copy_iter != this->subscribed_symbols.end();
					++symbols_copy_iter, ++count )
				{
					PerSymbolData& symbol_data = symbols_copy_iter->second;

					// For submitting ticks we will need FidValueMsg object.
					// A single FidValueMsg can be shared per all symbols and all tick types or
					//  each symbol can have separate FidValueMsg object associated.

					// In this example, we make one per symbol.
					// Since creating FidValueMsg is an expensive operation it is advised to cache them.
					// When FidValueMsg object is no longer needed (upon unsubscription etc.) destroy_fidval_msg() should be called.
					if(symbol_data.tick_cache == NULL)
					{
						symbol_data.tick_cache = this->create_fidval_msg();
						
						// For every new symbol we need to submit RECORD_IMAGE message before submitting any data message.
						cur_time = omd::OneTickUtil::get_current_time();
						symbol_data.tick_cache->begin_record(omd::FidValueDumpWriter::RECORD_IMAGE, cur_time, symbol_data.symbol.c_str(), symbol_data.symbol.length());
						symbol_data.tick_cache->end_record();
						this->submit_message(*(symbol_data.tick_cache), symbol_data.closure_id);
					}

					cur_time = omd::OneTickUtil::get_current_time();

					// Setting some values for tick message
					// FidValueMsg::begin_record() resets message's internal cache.
					symbol_data.tick_cache->begin_record(omd::FidValueDumpWriter::RECORD_UPDATE, cur_time, symbol_data.symbol.c_str(), symbol_data.symbol.length());	
					symbol_data.tick_cache->add_value(10, symbol_data.last_open);
					symbol_data.tick_cache->add_value(11, symbol_data.last_close);
					symbol_data.tick_cache->add_value(12, symbol_data.id.c_str(), symbol_data.id.length());
					symbol_data.tick_cache->end_record();

					symbol_data.last_open += 1;
					symbol_data.last_close += 0.1;

					// Submit tick message to the internal engine.
					this->submit_message(*(symbol_data.tick_cache), symbol_data.closure_id);
				}
			}

			// Sleep 200 ms between loops
			omd::OneTickUtil::sleep_msec(200);
		}
	}catch(omd::Exception& ex)
	{
		// The fatal errors shall be processed by the following method.
		// Note, that 'process_fatal_error()' can be used also from 3rd pary callbacks, in which case
		//  'adapter_exit_requested()' will return true!
		this->process_fatal_error(ex.what());
	}
	catch(std::exception& ex)
	{
		// The fatal errors shall be processed by the following method.
		// Note, that 'process_fatal_error()' can be used also from 3rd pary callbacks, in which case
		//  'adapter_exit_requested()' will return true!
		this->process_fatal_error(ex.what());
	}
}

void RTAdapterExample::destroy() {
	// To ensure that the adapter is being destroyed in the same dll/so, the isntance shall be destroyed by this call.
	delete this;
}
