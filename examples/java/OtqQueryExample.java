//################################################################
//
//      OtqQuery.java
//
// This example illustrates how to construct, modify and evaluate
// the query from the existing OTQ file.
//
// Command line arguments:
//    -otq_file          - Name of one tick query file.
//    -context           - Context name. Database name is looked up in this context.
//    -symbol_file       - Name of file that contain list of symbols to query. Individual symbols can be commented out by #.
//    -symbol            - Space separated list of symbols to query.
//    -symbol_date       - Date when queried securities had the specified names in form YYYYMMDD.
//    -start             - Start time of the query in form YYYYMMDDhhmmss or NOW.
//    -end               - End time of the query in form YYYYMMDDhhmmss.
//    -timezone          - Timezone of start and end time. Output times also will be shown in this timezone.
//    -apply_times_daily - If 'true', invoke the query multiple times, once for each day.
//    -running_query     - If 'true', specified that the query is running (CEP) query.
//    -receive_stitch_event - If 'true', set option for server to send data quality event indicating stitch
//                          between historical and realtime ticks in case of CEP query.
//    -param             - Space separated list of name/value pairs for otq variables.
//
//################################################################


import com.omd.jomd.*;

import java.util.*;
import java.io.*;

public class OtqQueryExample
{

	// Defines the entry point for the console application.
	//------------------------------------------------------------
	public static void main(String argv[])throws java.io.IOException, java.lang.Exception
	{
		try
		{
		    // Initialize OneTick API
			OneTickLib lib = new OneTickLib(null);

			// Parsing command line
			ExampleUtil.CmdLine options = new ExampleUtil.CmdLine(argv);

			// Processing help option
			if (options.getParam("help", false) >= 0)
			{
				usage();
			}
			else
			{
				otqExample(options);
			}
		}
		catch (ExampleUtil.OmdExampleException error)
		{
			System.out.println("ExampleUtil.OmdExampleException was thrown: " + error.getMessage());
		}
		catch (OneTickException error)
		{
			System.out.println("OneTickException was thrown: " + error.getMessage());
		}
		catch (Exception error)
		{
			System.out.println("Exception was thrown: " + error.getMessage());
		}
	}

	// Construct,modify and evaluate the query from the existing OTQ file.
	//------------------------------------------------------------
	static void otqExample(ExampleUtil.CmdLine options)throws OneTickException,ExampleUtil.OmdExampleException,java.io.IOException,java.io.FileNotFoundException
	{
		System.out.println("Options:");

		// Connect to context as logged in user. "DEFAULT" context is used if not set in command line.
		String context = options.getValue("context", "DEFAULT");
		System.out.println("context = " + context);
		Connection conn = new Connection();
		conn.connect(context);

	    // Receive option timezone from command line
	    String timezone = options.getValue("timezone", "GMT");
		System.out.println("timezone = " + timezone);

		// Create user callback object
        InfoCallback cb = new InfoCallback(timezone);

		// Use class InfoCallbackTimeval for nanosecond precision
        //InfoCallbackTimeval cb = new InfoCallbackTimeval(timezone);

	    // Create object to evaluate query from OTQ file
		String value = options.getValue("otq_file");
		System.out.println("otq_file = " + value);
		OtqQuery otq_query = new OtqQuery(value);

	    // Processing symbols
	   StringCollection symbols = new StringCollection();

	    // From command line
		int n_val = options.getParam("symbol", false);
		if(n_val>0)
		{
			System.out.print("symbol = ");
			for(int i=0; i<n_val; ++i)
			{
				value = options.getValue("symbol", i);
				symbols.add(value);
				System.out.print(value + " ");
			}
			System.out.println();
		}

		// From symbol file
		value = options.getValue("symbol_file", "");
		if(value.length() != 0)
		{
			System.out.println("symbol_file = " + value);
			BufferedReader in = new BufferedReader(new FileReader(value));
	        String symbol;
			while ((symbol = in.readLine()) != null)
			{
                if(symbol.charAt(0) != '#')
                {
                    symbols.add(symbol);
                }
			}
			in.close();
	    }

	    if(!symbols.isEmpty())
		{
			otq_query.set_symbols(symbols);
		}

		// Processing symbol date
		value = options.getValue("symbol_date", "");
		if(value.length() != 0)
		{
			System.out.println("symbol_date = " + value);
			otq_query.set_symbol_date(Integer.parseInt(value));
		}

		// Processing start and end time
		value = options.getValue("start", "");
		if(value.length() != 0)
		{
			System.out.println("start = " + value);
			Date d = ExampleUtil.YYYMMDDhhmmss2Date(value, timezone);
	        otq_query.set_start_time(d);
		}
		value = options.getValue("end", "");
		if(value.length() != 0)
		{
			System.out.println("end = " + value);
			Date d = ExampleUtil.YYYMMDDhhmmss2Date(value, timezone);
	        otq_query.set_end_time(d);
		}

		// Processing "apply_times_daily" option
		value = options.getValue("apply_times_daily", "");
		if(value.length() != 0)
		{
			if( value.equalsIgnoreCase("true"))
			{
				System.out.println("apply_times_daily = true");
				otq_query.set_apply_times_daily_flag(true, timezone);
	        }
			else if (value.equalsIgnoreCase("false"))
			{
				System.out.println("apply_times_daily = false");
				otq_query.set_apply_times_daily_flag(false, timezone);
			}
			else
			{
				throw new ExampleUtil.OmdExampleException("Invalid value " + value + " for option apply_times_daily");
			}
		}

		// Processing "receive stitch event" option
		boolean receive_stitch_event_flag = false;
		value = options.getValue("receive_stitch_event", "");
		if (value.length() != 0)
		{
			if (value.equalsIgnoreCase("true"))
			{
				System.out.println("receive_stitch_event = true");
				receive_stitch_event_flag = true;
			}
			else if (value.equalsIgnoreCase("false"))
			{
				System.out.println("receive_stitch_event = false");
				receive_stitch_event_flag = false;
			}
			else
			{
				throw new ExampleUtil.OmdExampleException("Invalid value " + value + " for option receive_stitch_event");
			}
		}

		// Processing "running query" option
		value = options.getValue("running_query", "");
		if(value.length() != 0)
		{
			RunningQueryProperties running_query_properties = new RunningQueryProperties();
			if (receive_stitch_event_flag)
			{
				running_query_properties.set_send_stitch_event_flag(true);
			}
			if( value.equalsIgnoreCase("true"))
			{
				System.out.println("running_query = true");
				otq_query.set_running_query_properties(true,running_query_properties);
			}
			else if (value.equalsIgnoreCase("false"))
			{
				System.out.println("running_query = false");
				otq_query.set_running_query_properties(false, running_query_properties);
			}
			else
			{
				throw new ExampleUtil.OmdExampleException("Invalid value " + value + " for option running_query");
			}
		}

		// Processing query parameters
		n_val = options.getParam("param", false);
		if (n_val > 0)
		{
			System.out.print("param =");
			otq_parameters_t params = new otq_parameters_t();
			for (int i = 0; i < n_val; ++i)
			{
				value = options.getValue("param", i);
				String[] param = value.split("=");
				if (param.length == 2)
				{
					params.set(param[0], param[1]);
					System.out.print(" " + param[0] + "=" + param[1]);
				}
				else
				{
					throw new ExampleUtil.OmdExampleException("Invalid value " + value + " for option param");
				}
			}
			otq_query.set_otq_parameters(params);
			System.out.println();
		}

		// Evaluate query
		System.out.println();
		RequestGroup.process_otq_file(otq_query, cb, conn);

		//prevent memory leak. See javaapi.html for details
		cb.delete();
	}

	// Print out available command line arguments.
	//------------------------------------------------------------
	static void usage()
	{
		System.out.println("Usage: OtqQueryExample OPTION ...\n"
		+ "  -otq_file <otq_file_name>\n"
		+ "  [-context <context_name>]\n"
		+ "  [-symbol_file <symbol file>]\n"
		+ "  [-symbol	<symbol1 symbol2 ...>]\n"
		+ "  [-symbol_date <YYYYMMDD>]\n"
		+ "  [-param <name1=value1 name2=value2 ...>]\n"
		+ "  [-start <YYYYMMDDhhmmss or NOW>]\n"
		+ "  [-end <YYYYMMDDhhmmss\n"
		+ "  [-timezone <timezone_name>]\n"
		+ "  [-apply_times_daily <true/false>]\n"
		+ "  [-running_query <true/false>]\n"
		+ "  [-receive_stitch_event <true/false>]\n"
		+ "  [-help]\n"
		+ "All optional parameters are taken from OTQ file if not set\n");
	}
}
