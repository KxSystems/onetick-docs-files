//################################################################
//
//        ExampleUtil.cs
//        Class ExampleUtil
//
//################################################################

using System;
using System.IO;
using omd.onetick;
using System.Collections;
using System.Collections.Generic;
using System.Globalization;

//================================================================
//
// class ExampleUtil 
// Set of classes and functions to use in omd examples
//
//================================================================

public class ExampleUtil
{
	//================================================================
	//
	// class CmdLine 
	// Simple command line parser.
	//
	// This class parses command line given in form app.exe [option]...[option],
	// where option is -opt_name [arg1]...[arg2].
	//		
	//================================================================

	public class CmdLine
	{
		//------------------------------------------------------------
		// Member data
		//------------------------------------------------------------
		private Dictionary<string, List<string>> options;
        public Dictionary<string, List<string>> Options
        {
            get { return options; }
        }

		//------------------------------------------------------------
		// Construction, destruction, initialization.
		//------------------------------------------------------------

		// Parse command line and construct object.
		//------------------------------------------------------------
		public CmdLine(String [] argv)
		{
			options = new Dictionary<string, List<string>> ();

            String param = string.Empty;
			foreach (string arg  in argv)
			{
				if (arg.StartsWith("-"))
				{
					param = arg.Substring(1);
					if (!options.ContainsKey(param))
						options[param] =  new List<string>();
				}
				else
				{
					if (!string.IsNullOrEmpty(param))
    					options[param].Add(arg);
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
		public int getParam(String param_name, bool is_mandatory)
		{
			if(options.ContainsKey(param_name))
			{
				List<string> v = options[param_name];
				return v.Count;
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
		public String getValue(String param_name)
		{
			return getValue(param_name, 0);
		}

		// Retrieve the first value of parameter.
		//    param_name - Name of parameter without '-'.
		//    def        - This value will be returned if parameter or value is missing. 
		//    return     - The first value of parameter. 
		//------------------------------------------------------------
		public String getValue(String param_name, String def)
		{
			return getValue(param_name, 0, def);
		}

		// Retrieve the n-th value of parameter.
		// Throw object of class CmdLine::Exception if parameter or value is missing.
		//    param_name - Name of parameter without '-'.
		//    n          - Index in array of associated values started from 0. 
		//    return     - The n-th value of parameter.
		//------------------------------------------------------------
		public String getValue(String param_name, int n)
		{
			if (options.ContainsKey(param_name))
			{
				List<string> v = options[param_name];
				if (n >= 0 && (n < v.Count))
				{
					return v[n];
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
		public String getValue(String param_name, int n, String def)
		{
			if (options.ContainsKey(param_name))
			{
				List<string> v = options[param_name];
				if (n >= 0 && (n < v.Count))
				{
					return v[n];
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
		public void print()
		{
			foreach (string key in options.Keys)
			{
				List<string> v = options[key];
				Console.Write(key + " : ");
				foreach (string val in v)
				{
					Console.Write(val + " ");
				}
				Console.WriteLine();
			}
		}
	};

    //================================================================
    //
    // class Exception 
    // Exception thrown by OMD examples.
    //
    //================================================================

    public class OmdExampleException : Exception
    {
        //------------------------------------------------------------
        // Construction, destruction, initialization.
        //------------------------------------------------------------

        ///Construct object and pass parameter to the base class
        //------------------------------------------------------------
		public OmdExampleException(String msg):base(msg)
		{
		}

		public OmdExampleException():base()
		{
		}

	}

	//------------------------------------------------------------
    // Static methods.
    //------------------------------------------------------------

    /// Return string representation of data_type_t enumerator
    //------------------------------------------------------------
    public static String dataType2String(DataType.data_type_t type)
	{
        return Enum.GetName(typeof(DataType.data_type_t), type);
	}

    /// Return string representation of DataQualityType enumerator
    //------------------------------------------------------------
    public static String dataQualityType2String(DataQualityType type)
	{
        return Enum.GetName(typeof(DataQualityType), type);
	}

    // Convert time in form YYYYMMHHhhmmss to Date
	//    time	   - time
	//    tz       - timezone
    //------------------------------------------------------------
    public static DateTime YYYMMDDhhmmss2Date(String time, String tz)
	{
        long time64 = Convert.ToInt64(time);
        long timestamp = csomd_native.YYYYMMDDhhmmss_to_gmt_seconds(time64, tz);
        System.DateTime dateTime = new System.DateTime(1970, 1, 1, 0, 0, 0, 0);
        dateTime = dateTime.AddSeconds(timestamp);
		return dateTime;
	}

	// Convert Date to MM/HH/YYYY hh:mm:ss.msec
	//    time	   - time
	//    tz       - timezone
	//------------------------------------------------------------
	public static String Date2String(DateTime time, String tz)
	{
        TimeSpan span = time - new DateTime(1970, 1, 1, 0, 0, 0, 0, DateTimeKind.Utc);
        long timestamp = Convert.ToInt64(span.TotalSeconds);
        String msec = String.Format("{0:fff}", time);
        long res = csomd_native.gmt_seconds_to_YYYYMMDDhhmmss(timestamp, tz);
        String str_res = Convert.ToString(res);
        return str_res + '.' + msec;
	}
}
