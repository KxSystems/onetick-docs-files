
//################################################################
//
//      OtqQueryExample.cs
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
//    -start             - Start time of the query in form YYYYMMDDhhmmss.
//    -end               - End time of the query in form YYYYMMDDhhmmss.
//    -timezone          - Timezone of start and end time. Output times also will be shown in this timezone.
//    -apply_times_daily - If 'true', invoke the query multiple times, once for each day. 
//    -running_query     - If 'true', specified that the query is running. 
//    -param             - Space separated list of name/value pairs for otq variables. 
//
//################################################################
using System;
using System.IO;
using System.Threading;
using System.Globalization;
using omd.onetick;

namespace omd.onetick.examples
{
class OtqQueryExample
{
    OneTickLib lib;

    OtqQueryExample()
    {
        lib = new OneTickLib(null);
    }

    // Construct,modify and evaluate the query from the existing OTQ file.
    //------------------------------------------------------------
    void runExample(ExampleUtil.CmdLine options)
    {
        Console.WriteLine("Options:");

        // Connect to context as logged in user. "DEFAULT" context is used if not set in command line. 
        String context = options.getValue("context", "DEFAULT");
        Console.WriteLine("context = " + context);
        Connection conn = new Connection();
        conn.connect(context);

        // Receive option timezone from command line
        String timezone = options.getValue("timezone", "GMT");
        Console.WriteLine("timezone = " + timezone);

        // Create user callback object
        InfoCallback cb = new InfoCallback(timezone);

        // Create object to evaluate query from OTQ file
        String value = options.getValue("otq_file");
        Console.WriteLine("otq_file = " + value);
        OtqQuery otq_query = new OtqQuery(value);

        // Processing symbols
        StringCollection symbols = new StringCollection();

        // From command line
        int n_val = options.getParam("symbol", false);
        if(n_val>0)
        {
            Console.Write("symbol = ");
            for(int i=0; i<n_val; ++i)
            {
                value = options.getValue("symbol", i);
                symbols.Add(value);
                Console.Write(value + " ");
            }
            Console.WriteLine();
        }

        // From symbol file
        value = options.getValue("symbol_file", "");
        if(!string.IsNullOrEmpty(value))
        {
            Console.WriteLine("symbol_file = " + value);
            StreamReader inbuf = new StreamReader(value);
            String symbol;
            while ((symbol = inbuf.ReadLine()) != null)
            {
                if(!symbol.StartsWith("#"))
                {
                    symbols.Add(symbol);
                }
            }
            inbuf.Close();
        }

        if(symbols.Count != 0)
        {
            otq_query.set_symbols(symbols);
        }

        // Processing symbol date
        value = options.getValue("symbol_date", "");
        if(!string.IsNullOrEmpty(value))
        {
            Console.WriteLine("symbol_date = " + value);
            otq_query.set_symbol_date(int.Parse(value));
        }

        // Processing start and end time
        value = options.getValue("start", "");
        if (!string.IsNullOrEmpty(value))
        {
            Console.WriteLine("start = " + value);
            DateTime d = ExampleUtil.YYYMMDDhhmmss2Date(value, timezone);
            otq_query.set_start_time(d);
        }
        value = options.getValue("end", "");
        if (!string.IsNullOrEmpty(value))
        {
            Console.WriteLine("end = " + value);
            DateTime d = ExampleUtil.YYYMMDDhhmmss2Date(value, timezone);
            otq_query.set_end_time(d);
        }

        // Processing "apply_times_daily" option
        value = options.getValue("apply_times_daily", "");
        if (!string.IsNullOrEmpty(value))
        {
            if( value.ToLowerInvariant() == "true")
            {
                Console.WriteLine("apply_times_daily = true");
                otq_query.set_apply_times_daily_flag(true, timezone);
            }
            else if (value.ToLowerInvariant() == "false")
            {
                Console.WriteLine("apply_times_daily = false");
                otq_query.set_apply_times_daily_flag(false, timezone);
            }
            else
            {
                throw new ExampleUtil.OmdExampleException("Invalid value " + value + " for option apply_times_daily");
            }
        }

        // Processing "running query" option
        value = options.getValue("running_query", "");
        if (!string.IsNullOrEmpty(value))
        {
            RunningQueryProperties running_query_properties = new RunningQueryProperties();
            if( value.ToLowerInvariant() == "true")
            {
                Console.WriteLine("running_query = true");
                otq_query.set_running_query_properties(true,running_query_properties);
            }
            else if (value.ToLowerInvariant() == "false")
            {
                Console.WriteLine("running_query = false");
                otq_query.set_running_query_properties(false, running_query_properties);
            }
            else
            {
                throw new ExampleUtil.OmdExampleException("Invalid value " + value + " for option running_query");
            }
        }

        // Processing query parameters
        n_val = options.getParam("param", false);
        if(n_val>0)
        {
            otq_parameters_t my_params = new otq_parameters_t();
            for (int i = 0; i < n_val; ++i)
            {
                value = options.getValue("param", i);
                String[] param = value.Split(new char[] {'='});
                if (param.Length == 2)
                {
                    my_params.set(param[0], param[1]);
                    Console.WriteLine("param: " + param[0] + my_params.get(param[0]));
                }
                else
                {
                    throw new ExampleUtil.OmdExampleException("Invalid value " + value + " for option param");
                }
            }
            otq_query.set_otq_parameters(my_params);
            Console.WriteLine();
        }

        // Evaluate query
        RequestGroup.process_otq_file(otq_query, cb, conn);
 
        // We need to keep OneTickLib object in scope
        GC.KeepAlive(lib);
    }

    // Print out available command line arguments.
    //------------------------------------------------------------
    static void usage()
    {
        Console.WriteLine("Usage: otq_example.exe Options ...\n" 
        + "  -otq_file <otq_file_name>\n"
        + "  [-context <context_name>]\n"
        + "  [-symbol_file <symbol file>]\n"
        + "  [-symbol   <symbol1 symbol2 ...>]\n"
        + "  [-symbol_date <YYYYMMDD>]\n"
        + "  [-param <name1=value1 name2=value2 ...>]\n"
        + "  [-start <YYYYMMDDhhmmss>]\n"
        + "  [-end <YYYYMMDDhhmmss\n"
        + "  [-timezone <timezone_name>]\n"
        + "  [-apply_times_daily <true/false>]\n"
        + "  [-running_query <true/false>]\n"
        + "  [-help]\n"
        + "All optional parameters are taken from OTQ file if not set\n");
    }
    static int Main(string[] args)
    {
        try
        {
            // Parsing command line
            ExampleUtil.CmdLine options = new ExampleUtil.CmdLine(args);

            // Processing help option
            if (options.getParam("help", false) >= 0)
            {
                usage();
            }
            else
            {
                var app = new OtqQueryExample();
                app.runExample(options);
                return 0;
            }
        }
        catch (ExampleUtil.OmdExampleException error)
        {
            Console.WriteLine("ExampleUtil.OmdExampleException was thrown: " + error.Message);
        }
        catch (OneTickException error)
        {
            Console.WriteLine("OneTickException was thrown: " + error.Message);
        }
        catch (Exception error)
        {
            Console.WriteLine("Exception was thrown: " + error.Message);
        }
        return 1;
    }
}
}
