import com.omd.jomd.*;
import java.util.Date;
import java.io.*;

public class NativeAdapter_collector
{
	// Must be a static to ensure it's not garbage collected.
	public static OneTickLib lib = new OneTickLib(null);

	public static String context;// 		= new String ("DEFAULT");
	public static String dbname;//	 		= new String ("TEST");
	public static String location;//		= new String ("PRIMARY");
	public static String mount;//			= new String ("mount1");
	public static String symbol_file_path;

	// In this example we will run NativeAdapter in collector mode.
	// Subscription monitoring feature will be used to monitor symbol file.
	// It will automatically trigger calls to 'add_symbol()' and 'remove_symbol()' methods of adapter class when new entries are
	//  added to symbol file or old ones are deleted from it.
	// CollectorParams class will be used to pass parameters to adapter.
	public static void main(String argv[]) throws java.io.IOException, java.lang.Exception
	{
		try
		{
			ExampleUtil.CmdLine options = new ExampleUtil.CmdLine(argv);
			
			// Getting collector parameters from command line.
			context = options.getValue("context", "DEFAULT");
			dbname = options.getValue("dbname", "TEST");
			location = options.getValue("location", "PRIMARY");
			mount = options.getValue("mount", "mount1");

			// Getting symbol file path.
			symbol_file_path = options.getValue("symbol_file");
			
			String collector_name = "NativeAdapter_collector";

			// Symbol file contains symbol names to subscribe to.
			// Cleaning up symbol file.
			FileWriter writer = new FileWriter(symbol_file_path);
			writer.write("");
			writer.flush();
			writer.close();
			writer = null;

			// Initializing subscription monitoring parameter.
			boolean collector_mode = true;
			int resubscription_interval_sec = 120;
			char delimiter = ',';
			boolean enable_unsubscription = false;

			SubscriptionMonitoringParams monitoringParams = new SubscriptionMonitoringParams(symbol_file_path, collector_mode, resubscription_interval_sec, delimiter, enable_unsubscription);

			// This will result monitor to check modifications of symbol file every second.
			int seconds = 1;
			monitoringParams.set_symbol_file_check_interval_sec(seconds);

			// Make and configure adapter.
			NativeAdapter adapter = new NativeAdapterExample();
			
			// Enabling subscription monitoring in the adapter.
			adapter.enable_subscription_monitoring(monitoringParams);

			// Initializing collector parameters.
			CollectorParams collectorParams = new CollectorParams(collector_name, context, dbname, location, mount);
			collectorParams.set_flush_interval_msec (1000);

			// Configuring adapter to run in the collector mode.
			// This automatically creates the corresponding Dump Writers with specified set of parameters.
			adapter.configure_collector(collectorParams);

			// Enabling generation of auto heartbeats for adapter.
			adapter.enable_auto_heartbeat_generation();
			
			// Starting the adapter. This will call NativeAdapterExample::run() method in a separate thread.
			adapter.start();
			
			// In this example we will start adapter and after that we will start adding new entries to symbol file.
			// The subscription monitor will calls 'add_symbol()' method of adapter class after symbol file modification.
			String symbol = "";
			for (int l=0; l < 2; l++){
				symbol += "A";
//				adapter.add_symbol(symbol, "", l);

				// Writing symbols to symbol file.
				writer = new FileWriter(symbol_file_path, true);
				writer.write(symbol + ",\n");
				writer.flush();
				writer.close();
				writer = null;
				
				Thread.sleep(4000);
			}

			// Stopping the adapter manually. This will result in 'adapter_stop_requested()' returning true.
			// And will wait for run() method to exit.
			adapter.stop();
		}
		catch (Exception error)
		{
			System.out.println("Exception was thrown: " + error.getMessage());
		}
	}
}