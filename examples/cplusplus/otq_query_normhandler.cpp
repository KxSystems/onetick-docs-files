//###############################################################################
//
// 	                 otq_query_cep_subscriber.h
//  Declaration of class FullyNormalizingSubscriber and FullyNormalizingCallback.
//
//###############################################################################

/******************************************************************************
 * To run this example, we need to specify DB section in the locator file.    *
 * For example, if our database name is "TEST", we need to add the following  *
 * <FEED> section in the locator file (client_data/config/locator.server),    *
 * under the <DB> tag:                                                        *
 *                                                                            *
 * <DB ID="TEST" SYMBOLOGY="TEST">                                            *
 * ...                                                                        *
 *     <FEED type="otq_query">                                                *
 *          <options otq_file="d:/feed.otq">                                  *
 *     </FEED>                                                                *
 * ...                                                                        *
 * </DB>                                                                      *
 *                                                                            *
 * Then run an otq file which will running query some TEST::symbol_name       *
 * symbol.                                                                    *
 * Tick type of series set to the name of the query (chain or SQL query) or   *
 * the name of sink nodes (graph query).                                      *
 ******************************************************************************/

#include "FullyNormalizingSubscriber.h"
#include "client_lib/OneTickLibVersionCheck.h"
#include <iostream>

#ifdef WIN32

#include <windows.h>
#include <sys/timeb.h>

/// defining the windows equivalents for unix functions
int gettimeofday(struct timeval *tp, void *junk )
{
struct _timeb timer;
	_ftime(&timer);	
	tp->tv_usec=timer.millitm*1000;
	tp->tv_sec=timer.time;
	return(0);
}
void sleep(unsigned milliseconds)
{
	Sleep((DWORD)(milliseconds));
}

#else

#include <sys/time.h>
#include <unistd.h>

#include <cstring>
#endif

FullyNormalizingCallback::
FullyNormalizingCallback(FullyNormalizingSubscriber* s, SharedData* d)
	: m_subscriber(s)
    , m_shared_data(d)  
	//, m_is_symbol_subscribed(false)
	, m_feed_name_index(-1)
{
}
void FullyNormalizingCallback::
process_callback_label(char const *callback_label)
{
	//omd::Logger::logf(omd::Logger::INFO_MSG, "FullyNormalizingCallback::process_callback_label: callback_label: %s", callback_label);   

	std::string label(callback_label);
	int pos=label.find('(');
	if (pos>-1)
	{
		std::string msg="A chain query or a sink node in graph query is not properly named. Cannot create tick type : "+label;
		throw std::runtime_error(msg.c_str());
	}
	m_tick_type.assign("-");
	m_tick_type.append(callback_label);

	//omd::Logger::logf(omd::Logger::INFO_MSG, "FullyNormalizingCallback::process_callback_label: m_tick_type: %s", m_tick_type.c_str());   
}

void FullyNormalizingCallback::
process_symbol_name(char const *symbol_name)
{
	//omd::Logger::logf( omd::Logger::INFO_MSG, "FullyNormalizingCallback::process_symbol_name: symbol_name [%s]", symbol_name);   

	const char* symbol_name_ptr = strstr(symbol_name, "::");
	if (symbol_name_ptr == NULL)
		m_symbol_name = symbol_name;
	else
		m_symbol_name = symbol_name_ptr + 2;

	if (! m_symbol_name.empty()) m_symbol_name.append(m_tick_type);

	//omd::Logger::logf( omd::Logger::INFO_MSG, "FullyNormalizingCallback::process_symbol_name: m_symbol_name [%s]", m_symbol_name.c_str());   
}

void FullyNormalizingCallback::
process_symbol_group_name (char const *symbol_group_name)
{
	//omd::Logger::logf( omd::Logger::INFO_MSG, "FullyNormalizingCallback::process_symbol_group_name: symbol_group_name [%s]", symbol_group_name);

	const char* symbol_group_name_ptr = strstr(symbol_group_name, "::");
	if (symbol_group_name_ptr == NULL)
		m_symbol_group_name = symbol_group_name;
	else
		m_symbol_group_name = symbol_group_name_ptr + 2;

//	if (! m_symbol_group_name.empty())
//		m_symbol_group_name.append(m_tick_type);

	//omd::Logger::logf( omd::Logger::INFO_MSG, "FullyNormalizingCallback::process_symbol_group_name: m_symbol_group_name [%s]", m_symbol_group_name.c_str());
}

void FullyNormalizingCallback::
process_tick_descriptor(omd::TickDescriptor const &tick_descriptor)
{
	m_field_count=tick_descriptor.get_num_of_fields();
	/// If the symbol name is empty i.e. process_symbol_name is not called so far the symbol name
	/// should be obtained from the tick's FEED_SYMBOL field
	/*
	if (m_symbol_name.empty())
	{
		for (size_t i=0; i < m_field_count; ++i)
		{
			std::string name = tick_descriptor.get_field(i).get_name();
			if (name == "FEED_SYMBOL")
			{
				/// Remembers the index of FEED_SYMBOL field to retrieve the symbol name
				m_feed_name_index = i;
				break;
			}
		}
		if (m_feed_name_index == -1)
			throw std::runtime_error("The time series should either have a symbol name or the 'FEED_SYMBOL' field");
	}*/

	/// Constructing the dynamic tick descriptor
	omd::TickDescriptorDynamic tick_descriptor_dynamic("", false);
	for (size_t i=0; i<m_field_count; ++i)
	{
		omd::TickField f = tick_descriptor.get_field(i);
		
		if (f.get_type() == omd::DataType::TYPE_STRING)
			tick_descriptor_dynamic.add_string_field(f.get_name(), f.get_size());
		else
			tick_descriptor_dynamic.add_field(f.get_name(), f.get_type());
	}

	/// Submits the dynamic tick to subscriber and remembers the handle to submit ticks latter
	m_tick_descriptor_handle = m_subscriber->submit_tick_descriptor(tick_descriptor_dynamic);
	//omd::Logger::logf( omd::Logger::INFO_MSG, "FullyNormalizingCallback::process_tick_descriptor %d", m_field_count );   
}

void FullyNormalizingCallback::
process_event(omd::Tick const &tick,omd::timeval_t const &time)
{
	omd::DynamicTick* dTick = m_subscriber->get_dynamic_tick(m_tick_descriptor_handle);
	for (size_t i=0;i<m_field_count;++i)
	{
		switch(tick.get_type(i))
		{
			case omd::DataType::TYPE_DOUBLE:	dTick->set_value(i,tick.get_double(i)); break;
			case omd::DataType::TYPE_FLOAT:		dTick->set_value(i,tick.get_double(i)); break;
			case omd::DataType::TYPE_INT8:		dTick->set_value(i,tick.get_int(i)); break;       
			case omd::DataType::TYPE_INT16:		dTick->set_value(i,tick.get_int(i)); break;              
			case omd::DataType::TYPE_UINT32:	dTick->set_value(i,tick.get_int64(i)); break;              
			case omd::DataType::TYPE_INT32:		dTick->set_value(i,tick.get_int(i)); break;              
			case omd::DataType::TYPE_INT64:		dTick->set_value(i,tick.get_int64(i)); break;                     
			case omd::DataType::TYPE_TIME32:	dTick->set_value(i,tick.get_int(i)); break;                     
			case omd::DataType::TYPE_TIME_MSEC64:	dTick->set_value(i,tick.get_int64(i)); break;                         
			case omd::DataType::TYPE_TIME_NSEC64:	dTick->set_nsectime(i,tick.get_nsectime(i)); break;                         
			case omd::DataType::TYPE_MSEC_DAY_OFFSET:	dTick->set_value(i,tick.get_int64(i)); break;                     
			case omd::DataType::TYPE_STRING:  
			//add support for TYPE_STRING_VARLEN
			{
				static int len=0;
				static char buffer[256];
				tick.get_bytes(i,buffer,256,&len);
				dTick->set_value(i,buffer,len,&len); 
			}
			break;
		}
	}

	if (m_symbol_name.empty())
	{
		m_symbol_name = m_symbol_group_name;
		//omd_Tick_get_string_by_index(tick,m_feed_name_index, m_symbol_name);
		//m_is_symbol_subscribed = m_subscriber->is_symbol_subscribed(m_symbol_name);
		//if (m_symbol_name.empty())
		//	throw std::runtime_error("The value of 'FEED_SYMBOL' field should be non empty");
		m_symbol_name += m_tick_type;
	}

	timeval t;
	gettimeofday(&t, NULL);
	omd::timeval_t ot(t.tv_sec, t.tv_usec);
	m_subscriber->submit_tick(m_symbol_name.c_str(), m_tick_descriptor_handle, ot, *dTick);
	//omd::Logger::logf( omd::Logger::INFO_MSG, "FullyNormalizingCallback::process_event %s", m_symbol_name.c_str());   
	delete dTick;
}

void FullyNormalizingCallback::
process_timer_event(struct omd::timeval_t const & time,bool *need_timer_events_flag)
{
    *need_timer_events_flag=true;

    if (time.tv_sec > m_shared_data->last_heartbeat_time.tv_sec || 
            (time.tv_sec > m_shared_data->last_heartbeat_time.tv_sec && time.tv_usec > m_shared_data->last_heartbeat_time.tv_usec))
    {
        m_subscriber->submit_heartbeat(time);
        //omd::Logger::logf( omd::Logger::INFO_MSG, "FullyNormalizingCallback::process_timer_event");
        m_shared_data->last_heartbeat_time = time;
    }
}

omd::EventProcessor::OutputCallback* FullyNormalizingCallback::
replicate(void) const
{
	return new FullyNormalizingCallback(this->m_subscriber, this->m_shared_data);
}
void FullyNormalizingCallback::
destroy(void)
{
	delete this;
}

FullyNormalizingSubscriber::
FullyNormalizingSubscriber(const char* otq_file_name, const char* context)
	: m_otq_file_name(otq_file_name)
	, m_context(context)
	, m_symbols_subscribed(0)
{
}
/*
bool FullyNormalizingSubscriber::
is_symbol_subscribed(const std::string& symbol_name)
{
	process_current_actions();
	symbol_names_t::const_iterator i = m_symbol_names.find(symbol_name);
	return (i != m_symbol_names.end());
}
*/
void FullyNormalizingSubscriber::
add_symbol_wrapped(const char* symbol)
{
//	m_current_actions.push_back(SymbolAction(symbol, SUBSCRIBE));

	omd::Logger::logf( omd::Logger::INFO_MSG, "FullyNormalizingSubscriber::add_symbol_wrapped: %s: %d", symbol, m_symbols_subscribed);   

	++m_symbols_subscribed;
}

void FullyNormalizingSubscriber::
remove_symbol_wrapped(const char* symbol)
{
//	m_current_actions.push_back(SymbolAction(symbol, UNSUBSCRIBE));

	--m_symbols_subscribed;

	omd::Logger::logf( omd::Logger::INFO_MSG, "FullyNormalizingSubscriber::remove_symbol_wrapped: %s: %d", symbol, m_symbols_subscribed);   

	if(! m_symbols_subscribed ) {
		omd::Logger::logf( omd::Logger::INFO_MSG, "FullyNormalizingSubscriber::remove_symbol_wrapped: cancel query");

		omd::Connection conn;
		conn.connect(m_context.c_str());
		bool is_cancel;
		omd::RequestGroup::cancel_running_query(conn, m_subscription_id.c_str(), &is_cancel);
                if (!is_cancel)
                        omd::Logger::logf(omd::Logger::INFO_MSG, "FullyNormalizingSubscriber::remove_symbol_wrapped: Subscription ID %s not found", m_subscription_id.c_str());
                else
                        omd::Logger::logf(omd::Logger::INFO_MSG, "FullyNormalizingSubscriber::remove_symbol_wrapped: Request Subscription ID %s cancelled", m_subscription_id.c_str());


	}
}

void* FullyNormalizingSubscriber::
run_in_thread()
{
	omd::Logger::logf( omd::Logger::INFO_MSG, "FullyNormalizingSubscriber::run_in_thread: started ");   

	while (!stop_requested())
	{
		if (m_symbols_subscribed) {

            omd::Logger::logf( omd::Logger::INFO_MSG, "FullyNormalizingSubscriber::run_in_thread: m_symbols_subscribed %d", m_symbols_subscribed);   

            omd::OtqQuery otq_query(m_otq_file_name.c_str());
            omd::Connection conn;
            conn.connect(m_context.c_str());

            omd::RequestGroup::TimeIntervalProperties::RunningQueryProperties running_query_properties;
            bool show_heartbeats_flag=true;
            running_query_properties.set_propagate_heartbeats_flag(show_heartbeats_flag);
            bool running_query_flag=true;
            otq_query.set_running_query_properties(running_query_flag,running_query_properties);

			omd::RequestGroup::TimeIntervalProperties const &new_time_interval_properties=otq_query.get_time_interval_properties();
			omd::RequestGroup::TimeIntervalProperties::RunningQueryProperties const &new_running_query_properties=new_time_interval_properties.get_running_query_properties();
			m_subscription_id=new_running_query_properties.get_subscription_id();

	

            FullyNormalizingCallback::SharedData shared_data;
            FullyNormalizingCallback fully_normalizing_callback(this, &shared_data);

			omd::Logger::logf( omd::Logger::INFO_MSG, "FullyNormalizingSubscriber::run_in_thread: starting CEP query subscription id:%s", m_subscription_id.c_str());   
			omd::RequestGroup::process_otq_file(otq_query, fully_normalizing_callback, conn);
			omd::Logger::logf( omd::Logger::INFO_MSG, "FullyNormalizingSubscriber::run_in_thread: after CEP query");   
		}

		// waiting subscription
		sleep(1);
	}

	omd::Logger::logf( omd::Logger::INFO_MSG, "FullyNormalizingSubscriber::run_in_thread: returning ");   
	return NULL;
}
/*
void FullyNormalizingSubscriber::
process_current_actions()
{
	// locks the internal mutex in this scope so that no add_symbol_wrapped or
	// remove_symbol_wrapped will be called while accessing m_symbol_names.
	MutexLocker l(this);
	for(int i = 0; i < m_current_actions.size(); ++i)
	{
		if (m_current_actions[i].second == SUBSCRIBE)
			m_symbol_names.insert(m_current_actions[i].first);
		else
			m_symbol_names.erase(m_current_actions[i].first);
	}
	m_current_actions.clear();
}
*/
extern "C" _OMD_USER_DLL_ENTRY_POINT FeedNormSubscriberBase*
create(const omd::CEPSubscriberCreationParams& params, std::string* error)
{
	try
	{
		ONE_TICK_LIB_VERSION_CHECK_FOR_MODULE(__FILE__);
		/// here the feed options specified in locator file can be accessed and passed to Subscriber or MsgHandlerCallback
		const char* otq_file_name = params.get_feed_option("otq_file");
		if (otq_file_name == NULL)
		{
			*error = "Missing option 'otq_file' in locator file in FEED section for database: ";
			*error += params.get_dbname();
			return NULL;
		}

		bool use_queue = true;
		const char* yes_c = params.get_feed_option("use_queue");
		if (yes_c != NULL)
		{
			std::string yes = yes_c;
			use_queue = (yes == "yes" || yes == "YES");
		}

		FullyNormalizingSubscriber* subscriber = new FullyNormalizingSubscriber(otq_file_name, params.get_context());

		/// the FeedNormSubscriberBase obtains the ownership of subscriber and will care on it's deletion
		return omd::FullyNormalizingCEPSubscriberCreator::get_norm_subscriber(params, subscriber, use_queue);
	}
	catch(const std::exception& ex)
	{
		*error = ex.what();
	}
	catch ( ... )
	{
		*error = "Unhandled exception occured in FeedNormSubscriberBase creator function";
	}
	return NULL;
}

