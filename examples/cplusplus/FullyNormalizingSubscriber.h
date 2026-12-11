//###############################################################################
//
// 	                 FullyNormalizingSubscriber.h
//  Declaration of class FullyNormalizingSubscriber and FullyNormalizingCallback.
//
//###############################################################################

#include <string>
#include <set>

#include "client_lib/onetick.h"

class FullyNormalizingSubscriber;

/// The otq processor callback: submits the ticks to the FullyNormalizingSubscriber
class FullyNormalizingCallback : public omd::EventProcessor::OutputCallback
{
public:
    struct SharedData
    {
        SharedData(): last_heartbeat_time(0,0)
        {}

        ~SharedData() 
        {}

        omd::timeval_t last_heartbeat_time;
    };

	void process_symbol_name(char const *symbol_name);
	void process_callback_label(char const *callback_label);
	void process_symbol_group_name (char const *symbol_group_name);
	void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor);
	void process_event(omd::Tick const &tick,omd::timeval_t const &time);
	void done (void){}
	void process_error(int error_code,char const *error_msg){}
        virtual OutputCallback *replicate(void) const;
        virtual void destroy(void);

	void process_timer_event(struct omd::timeval_t const & time,bool *need_timer_events_flag);
	FullyNormalizingCallback(FullyNormalizingSubscriber* s, SharedData* d);

private:
	int m_feed_name_index;
	size_t m_field_count;
	std::string m_symbol_name;
	std::string m_symbol_group_name;
	std::string m_tick_type;
	omd::FullyNormalizingSubscriberBase::TickDescriptorHandle m_tick_descriptor_handle;
	FullyNormalizingSubscriber* m_subscriber;
    SharedData *m_shared_data;
};

/// Fully normalizing subscriber class
class FullyNormalizingSubscriber : public omd::FullyNormalizingSubscriberBase
{
	/// Allows the FullyNormalizingCallback to process_current_actions() which usually is Subscriber private stuff
	friend class FullyNormalizingCallback;
public:
	FullyNormalizingSubscriber(const char* otq_file_name, const char* context);
	//bool is_symbol_subscribed(const std::string& symbol_name);

protected:
	virtual void add_symbol_wrapped(const char* symbol);
	virtual void remove_symbol_wrapped(const char* symbol);
	virtual void* run_in_thread();

private:
	std::string m_otq_file_name;
	std::string m_context;
	size_t m_symbols_subscribed;
	std::string m_subscription_id;

//	typedef std::set<std::string> symbol_names_t;
//	std::set<std::string> m_symbol_names;
/*
	enum Action { SUBSCRIBE = 1, UNSUBSCRIBE = 0};

	typedef std::pair<std::string, Action> SymbolAction;
	typedef std::vector<SymbolAction> SymbolActionList;
	SymbolActionList m_current_actions;
*/
//	void process_current_actions();
};
