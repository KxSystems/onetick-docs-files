//################################################################
//
//        ExampleUtil.h
//  Declaration of class ExampleUtil.
//
//################################################################

#pragma once
#pragma warning (disable:4251)

#include "client_lib/onetick.h"

#include <string.h>
#include <string>
#include <vector>
#include <map>

//================================================================
//
// class ExampleUtil 
// Contains classes and functions to use in omd examples
//		
//================================================================

class ExampleUtil
{
public:
    //================================================================
    //
    // class CmdLine 
    // Simple command line parser.
    //
    // This class parses command line given in form app.exe [option]...[option],
    // where option is -opt_name [arg1]...[arg2].
    //		
    //================================================================

    class CmdLine : std::map<std::string, std::vector<std::string> > 
    {
    public:

        //------------------------------------------------------------
        // Construction, destruction, initialization.
        //------------------------------------------------------------

        // Parse command line and construct object.
        //------------------------------------------------------------
        CmdLine(int argc, const char* argv[]);

	    ~CmdLine(){};

        //------------------------------------------------------------
        // Member functions
        //------------------------------------------------------------

        // Get information about parameter.
	    // Throw object of class CmdLine::Exception if mandatory parameter is missing.
	    //    param_name    - Name of parameter without '-'.
	    //    is_mandatory  - Set to true for mandatory parameter.
	    //    return
	    //        - -1 parameter is missing (for optional parameters) 
	    //		  -  0 parameter is a switch
	    //		  - >0 number of values associated with given parameter
        //------------------------------------------------------------
	    int getParam(std::string param_name, bool is_mandatory) const;

	    // Retrieve the first value of parameter.
	    // Throw object of class CmdLine::Exception if parameter or value is missing.
	    //     param_name - Name of parameter without '-'.
	    //     return     - The first value of parameter. 
        //------------------------------------------------------------
	    std::string getValue(std::string param_name) const;

	    // Retrieve the first value of parameter.
	    //    param_name - Name of parameter without '-'.
	    //    def        - This value will be returned if parameter or value is missing. 
	    //    return     - The first value of parameter. 
        //------------------------------------------------------------
	    std::string getValue(std::string param_name, std::string def) const;

	    // Retrieve the n-th value of parameter.
	    // Throw object of class CmdLine::Exception if parameter or value is missing.
	    //    param_name - Name of parameter without '-'.
	    //    n          - Index in array of associated values started from 0. 
	    //    return     - The n-th value of parameter.
        //------------------------------------------------------------
	    std::string getValue(std::string param_name, int n) const;

	    // Retrieve the n-th value of parameter.
	    // Throw object of class CmdLine::Exception if parameter or value is missing.
	    //    param_name - Name of parameter without '-'.
	    //    n          - Index in array of associated values started from 0. 
	    //    def        - This value will be returned if parameter or value is missing. 
	    //    return     - The n-th value of parameter.
        //------------------------------------------------------------
	    std::string getValue(std::string param_name, int n, std::string def) const;

	    // Output object to the stream
        //------------------------------------------------------------
        void print(std::ostream&) const;
    };

    //================================================================
    //
    // class Exception 
    // Exception thrown by OMD examples.
    //
    //================================================================

    class Exception : public std::runtime_error
    {
        //------------------------------------------------------------
        // Construction, destruction, initialization.
        //------------------------------------------------------------

    public:
        ///Construct object and pass parameter to the base class
        //------------------------------------------------------------
	    Exception(const std::string& msg) : std::runtime_error(msg){};
    };

    //------------------------------------------------------------
    // Static methods.
    //------------------------------------------------------------

    /// Return string representation of DataType::data_type_t enumerator
    //------------------------------------------------------------
    static std::string dataType2String(omd::DataType::data_type_t type);

    /// Return string representation of DataQualityType enumerator
    //------------------------------------------------------------
    static std::string dataQualityType2String(omd::DataQualityType type);

    /// Converts string represantation of time in form YYYYMMDDhhmmss to GMT seconds
    //    tstr - string represantation of time in form YYYYMMDDhhmmss
    //    tz   - timezone
    //------------------------------------------------------------
    static omd::OT_int64 string2Secs(const std::string& tstr, const char* tz);

    /// Converts gmt seconds and milliseconds to the string represantation of time in form YYYYMMDDhhmmss.msec
    //    sec   - seconds
    //    msec  - milliseconds
    //    tz    - timezone
    //------------------------------------------------------------
    static std::string secs2String(omd::OT_int64 sec, omd::OT_int64 msec, const char* tz);
};

//================================================================
//
// class TickGenerator.
// Abstract base class for tick generators used in loader examples.
//		
//================================================================

class FieldGenerator
{
public:
	/// Increases field to the given value, sets to min value when reaches max value
	//    field   - pointer to the field
	//    min     - min value
	//    max     - max value
	//    step    - value to increase
    //------------------------------------------------------------
    template <class T>
	static void generateNumericField(T& field, T min, T max, T step)
	{
		if (field < min)
		{
			field = min;
			return;
		}
		field += step;
		if (field>max)
		{
			field = min;
		}
	}

	static void rotateStringField(char* field, int len, char val1, char val2)
	{
		if (field == 0)
		{
			return;
		}
		if (*field == val1)
		{
			memset(field, val2, len);
			return;
		}
		memset(field, val1, len);
	}
};

