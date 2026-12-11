//################################################################
//
//        PageInfoCallback.h
//
//################################################################

#pragma once
#pragma warning (disable:4251)

#include "client_lib/onetick.h"

#include <string>
#include <map>

//================================================================
//
// class PageInfoCallback 
//
//================================================================

class PageInfoCallback : public omd::EventProcessor::OutputCallback
{
    //------------------------------------------------------------
    // Member data.
    //------------------------------------------------------------

    // Object name
    std::string name;

    // Label
    std::string label;

    /// Name of current symbol 
	std::string symbol;

    /// Timezone
	std::string timezone;

    /// Row field name prefix
	std::string row_field_name_prefix;

    typedef std::map<int, int> row_indices_t;
    row_indices_t row_indices;
    
    std::string page_separator;

    bool debug;

    //------------------------------------------------------------
    // Construction, destruction, initialization.
    //------------------------------------------------------------

public:
    PageInfoCallback(const std::string& name_param, const std::string& tz, const std::string& row_field_name_prefix_param, const std::string& page_separator_param, bool debug_param);

	~PageInfoCallback(){};

private:

    /// private copy constructor
	PageInfoCallback(const PageInfoCallback&);
    /// private assignment operator
	PageInfoCallback& operator = (const PageInfoCallback&);				

    //------------------------------------------------------------
    // Overriden methods.
    //------------------------------------------------------------

    /// Create a new instance of a callback object
    //------------------------------------------------------------
	omd::EventProcessor::OutputCallback* replicate() const;

	// Destroy an instance of a callback 
    //------------------------------------------------------------
	void destroy();

	// Assign label to this callback object  
    //------------------------------------------------------------
	void  process_callback_label (char const *label) ;

	// Report name of security which ticks are processed 
    //------------------------------------------------------------
    void process_symbol_name(char const* symbol_name);

	//	Process tick descriptor
    //------------------------------------------------------------
	void process_tick_descriptor(const omd::TickDescriptor & tick_descriptor);

	// Process tick.
    //------------------------------------------------------------
	void process_event(const omd::Tick& tick, const omd::timeval_t& time);

    // Called after all the ticks were submitted
    //------------------------------------------------------------
    void done();

	// Error processing
    //------------------------------------------------------------
	void  process_error (int error_code, char const *error_msg) ;
};




