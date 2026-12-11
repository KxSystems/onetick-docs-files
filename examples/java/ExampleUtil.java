//################################################################
//
//        ExampleUtil.java
//        Class ExampleUtil
//
//################################################################

import com.omd.jomd.*;
import java.util.*;
import java.io.*;
import java.text.*;

//================================================================
//
// class ExampleUtil
// Set of classes and functions to use in omd examples
//
//================================================================

class ExampleUtil
{
	//================================================================
	//
	// class CmdLine
	// Simple command line parser.
	//
	// This class parses command line given in form app [option]...[option],
	// where option is -opt_name [arg1]...[arg2].
	//
	//================================================================

	static class CmdLine
	{
		//------------------------------------------------------------
		// Member data
		//------------------------------------------------------------
		private Hashtable options;

		//------------------------------------------------------------
		// Construction, destruction, initialization.
		//------------------------------------------------------------

		// Parse command line and construct object.
		//------------------------------------------------------------
		CmdLine(String argv[])
		{
			options = new Hashtable();

			String param = new String();
			for (int i = 0; i < argv.length; ++i)
			{
				if (argv[i].charAt(0) == '-')
				{
					param = argv[i].substring(1);
					if (!options.containsKey(param))
					{
						options.put(param, new Vector());
					}
				}
				else
				{
					if (param.length() == 0)
					{
						continue;
					}
					Vector v = (Vector)options.get(param);
					v.add(argv[i]);
				}
			}
		}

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
		int getParam(String param_name, boolean is_mandatory)throws OmdExampleException
		{
			if(options.containsKey(param_name))
			{
				Vector v = (Vector)options.get(param_name);
				return v.size();
			}
			else
			{
				if(is_mandatory)
				{
					throw new OmdExampleException("Mandatory parameter " + param_name + " is missing");
				}
				else
				{
					return -1;
				}
			}
		}

		// Retrieve the first value of parameter.
		// Throw object of class CmdLine::Exception if parameter or value is missing.
		//     param_name - Name of parameter without '-'.
		//     return     - The first value of parameter.
		//------------------------------------------------------------
		String getValue(String param_name)throws OmdExampleException
		{
			return getValue(param_name, 0);
		}

		// Retrieve the first value of parameter.
		//    param_name - Name of parameter without '-'.
		//    def        - This value will be returned if parameter or value is missing.
		//    return     - The first value of parameter.
		//------------------------------------------------------------
		String getValue(String param_name, String def)
		{
			return getValue(param_name, 0, def);
		}

		// Retrieve the n-th value of parameter.
		// Throw object of class CmdLine::Exception if parameter or value is missing.
		//    param_name - Name of parameter without '-'.
		//    n          - Index in array of associated values started from 0.
		//    return     - The n-th value of parameter.
		//------------------------------------------------------------
		String getValue(String param_name, int n)throws OmdExampleException
		{
			if (options.containsKey(param_name))
			{
				Vector v = (Vector)options.get(param_name);
				if (n >= 0 && (n < v.size()))
				{
					return (String)v.get(n);
				}
				else
				{
					throw new OmdExampleException("Value for parameter " + param_name + " is missing");
				}
			}
			else
			{
				throw new OmdExampleException("Mandatory parameter " + param_name + " is missing");
			}
		}

		// Retrieve the n-th value of parameter.
		// Throw object of class CmdLine::Exception if parameter or value is missing.
		//    param_name - Name of parameter without '-'.
		//    n          - Index in array of associated values started from 0.
		//    def        - This value will be returned if parameter or value is missing.
		//    return     - The n-th value of parameter.
		//------------------------------------------------------------
		String getValue(String param_name, int n, String def)
		{
			if (options.containsKey(param_name))
			{
				Vector v = (Vector)options.get(param_name);
				if (n >= 0 && (n < v.size()))
				{
					return (String)v.get(n);
				}
				else
				{
					return def;
				}
			}
			else
			{
				return def;
			}
		}

		// Output object to the standart output
		//------------------------------------------------------------
		void print()
		{
			Enumeration e1 = options.keys();
			while (e1.hasMoreElements())
			{
				String key = (String)e1.nextElement();
				Vector v = (Vector)options.get(key);
				System.out.print(key + " : ");
				Enumeration e2 = v.elements();
				while (e2.hasMoreElements())
				{
					System.out.print(e2.nextElement().toString() + " ");
				}
				System.out.println();
			}
		}
	};

    //================================================================
    //
    // class Exception
    // Exception thrown by OMD examples.
    //
    //================================================================

    static class OmdExampleException extends Exception
    {
        //------------------------------------------------------------
        // Construction, destruction, initialization.
        //------------------------------------------------------------

        ///Construct object and pass parameter to the base class
        //------------------------------------------------------------
		OmdExampleException(String msg)
		{
			super(msg);
		}

		OmdExampleException()
		{
			super();
		}
	}

	//------------------------------------------------------------
    // Static methods.
    //------------------------------------------------------------

    /// Return string representation of data_type_t enumerator
    //------------------------------------------------------------
    static String dataType2String(DataType.data_type_t type)
	{
		return type.toString();
	}

    /// Return string representation of DataQualityType enumerator
    //------------------------------------------------------------
    static String dataQualityType2String(DataQualityType type)
	{
		return type.toString();
	}

    // Convert time in form YYYYMMHHhhmmss to Date
	//    time	   - time
	//    tz       - timezone
    //------------------------------------------------------------
    static Date YYYMMDDhhmmss2Date(String time, String tz)throws OmdExampleException
	{
		if(time.equalsIgnoreCase("NOW"))
			return OmdConstants.OMD_NOW;
		SimpleDateFormat sdf;
		if (time.contains("."))
		{
			sdf = new SimpleDateFormat("yyyyMMddHHmmss.SSS");
		}
		else
		{
			sdf = new SimpleDateFormat("yyyyMMddHHmmss");
		}
		sdf.setTimeZone(TimeZone.getTimeZone(tz));
		ParsePosition pos = new ParsePosition(0);
		Date d = sdf.parse(time, pos);
		if (d == null)
		{
			throw new OmdExampleException("Invalid time specification. Time is expected to be presented as YYYYMMDDhhmmss[.SSS]");
		}
		return d;
	}

	// Convert Date to MM/HH/YYYY hh:mm:ss.msec
	//    time	   - time
	//    tz       - timezone
	//------------------------------------------------------------
	static String Date2String(Date time, String tz)
	{
		SimpleDateFormat sdf = new SimpleDateFormat("MM/dd/yyyy HH:mm:ss.SSS");
		sdf.setTimeZone(TimeZone.getTimeZone(tz));
		return sdf.format(time);
	}

	// Convert JavaTimeval to MM/HH/YYYY hh:mm:ss.msec
	//    time	   - time
	//    tz       - timezone
	//------------------------------------------------------------
	static String Date2String(JavaTimeval time, String tz)
	{
		Calendar calendar = Calendar.getInstance();
		calendar.setTimeInMillis(JavaTimeval.timeval_to_datetime_msec(time));
		SimpleDateFormat sdf = new SimpleDateFormat("MM/dd/yyyy HH:mm:ss.SSS");
		sdf.setTimeZone(TimeZone.getTimeZone(tz));
		DecimalFormat df = new DecimalFormat("000000");
		return sdf.format(calendar.getTime()) + df.format(JavaTimeval.timeval_to_datetime_nsec(time) % 1000000);
	}
}