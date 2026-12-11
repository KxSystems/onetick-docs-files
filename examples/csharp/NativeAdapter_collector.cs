using System;
using System.IO;
using System.Runtime.InteropServices;

using omd.onetick;

public class nativeadapter_collector
{
    OneTickLib lib;
    
    public nativeadapter_collector()
    {
        lib = new OneTickLib(null);
    }
    // Run example.
    //------------------------------------------------------------
    void runExample(ExampleUtil.CmdLine options)
    {
        // Getting collector parameters from command line.
        string context = options.getValue("context", "DEFAULT");
        string dbname = options.getValue("db_name");
        string location = options.getValue("location", "PRIMARY");
        string mount = options.getValue("mount", "mount1");

        // Getting symbol file path.
        string symbol_file_path = options.getValue("symbol_file");
            
        string[] lines = { "", "", "" };
            
        // Symbol file contains symbol names to subscribe to.
        // Cleaning up symbol file.
        System.IO.File.WriteAllLines(symbol_file_path, lines);
            
        // Initializing subscription monitoring parameter.
        bool collector_mode = true;
        int resubscription_interval_sec = 120;
        char delimiter = ',';
        bool enable_unsubscription = false;
        SubscriptionMonitoringParams monitoringParams = new SubscriptionMonitoringParams(symbol_file_path, collector_mode, resubscription_interval_sec, delimiter, enable_unsubscription);
        // This will result monitor to check modifications of symbol file every second.
        int seconds = 1;
        monitoringParams.set_symbol_file_check_interval_sec(seconds);

        // Initializing collector parameters.
        string collector_name = "NativeAdapter_collector";
        CollectorParams collectorParams = new CollectorParams(collector_name, context, dbname, location, mount);
        collectorParams.set_flush_interval_msec (1000);

        // Make and configure adapter.
        NativeAdapter adapter = new NativeAdapterExample();
        // Configuring adapter to run in the collector mode.
        adapter.configure_collector(collectorParams);
        // Enabling generation of auto heartbeats for adapter.
        adapter.enable_auto_heartbeat_generation();
            
        // Enabling subscription monitoring in the adapter.
        adapter.enable_subscription_monitoring(monitoringParams);
        
        // Starting the adapter. This will call NativeAdapterExample::run() method in a separate thread.
        adapter.start();
            
        // In this example we will start adapter and after that we will start adding new entries to symbol file.
        // The subscription monitor will calls 'add_symbol()' method of adapter class after symbol file modification.
		// Change num_symbols to control how many symbols are used to generate the raw data
        string symbol = "";
		int num_symbols = 1;
        for (int l=0; l < num_symbols; l++){
            symbol += "A";
            lines[l] = symbol + ",";

            // Writing symbols to symbol file.
            System.IO.File.WriteAllLines(symbol_file_path, lines);

            System.Threading.Thread.Sleep(4000);
        }
        // Stopping the adapter manually. This will result in 'adapter_stop_requested()' returning true.
        // And will wait for run() method to exit.
        adapter.stop();

        // We need to keep OneTickLib object in scope
        GC.KeepAlive(lib);
    }
    
    // Print out available command line arguments.
    //------------------------------------------------------------
    static void usage()
    {
        Console.WriteLine("Usage: otq_example.exe Options ...\n"
        + "  [-context <context name>] (Default: \"DEFAULT\")\n"
        + "  -db_name <db_name>\n"
        + "  [-location <location>] (Default: \"PRIMARY\")\n"
        + "  [-mount <mount name>] (mount1)\n"
        + "  -symbol_file\n"  
        + "  [-help]\n");
    }
    
        // Defines the entry point for the console application.
    //------------------------------------------------------------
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
                return 1;
            }
            else
            {
               var app = new nativeadapter_collector();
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
