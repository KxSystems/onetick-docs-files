//################################################################
//
//        InfoCallback.h
// Declaration of class class InfoCallback
//
//################################################################

#pragma once
#pragma warning (disable:4251)

#include "client_lib/onetick.h"

#include <string>

//================================================================
//
// class InfoCallback 
// User defined callback that just prints out the input data.
//
//================================================================

class InfoCallback : public omd::EventProcessor::OutputCallback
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

    //------------------------------------------------------------
    // Construction, destruction, initialization.
    //------------------------------------------------------------

public:
    // Constructor
    //    tz - timestamps are shown in this timezone.
    //    n  - name.
    //------------------------------------------------------------
    InfoCallback(const std::string& tz) : timezone(tz){}
    InfoCallback(const std::string& tz, const std::string& n);

	~InfoCallback(){};

private:

    /// private copy constructor
	InfoCallback(const InfoCallback&);
    /// private assignment operator
	InfoCallback& operator = (const InfoCallback&);				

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

	// Report a named group of securities, i.e. portfolio 
    //------------------------------------------------------------
	void  process_symbol_group_name (char const *symbol_group_name);

	// Report a tick type of the security ticks which are processed 
    //------------------------------------------------------------
	void  process_tick_type (omd::tick_type_t const &tick_type);

	//	Process tick descriptor
    //------------------------------------------------------------
	void process_tick_descriptor(const omd::TickDescriptor & tick_descriptor);

	// Process tick.
    //------------------------------------------------------------
	void process_event(const omd::Tick& tick, const omd::timeval_t& time);

	// Process sorting order 
    //------------------------------------------------------------
	void  process_sorting_order (bool sorted_by_time_flag); 

	// Report data quality changes
    //------------------------------------------------------------
	void  process_data_quality_change (char const *symbol_name, omd::DataQualityType data_quality, struct omd::timeval_t const &time); 

    // Called after all the ticks were submitted
    //------------------------------------------------------------
    void done();

	// Error processing
    //------------------------------------------------------------
	void  process_error (int error_code, char const *error_msg) ;
};




