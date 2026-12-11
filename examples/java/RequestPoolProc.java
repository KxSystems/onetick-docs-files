//################################################################
//
//      RequestPoolProc.java
//
// This example illustrates how to construct and evaluate
// individual requests using RequestPoolProcessor
//
// Command line arguments:
//    [-context]         - Context name. Databases namese are looked up in this context.
//    -otq_file          - The otq query for subsequent use
//	  -symbol_file		 - Query for each symbol will be running in the separate thread.
//    -start             - Start time of the query in form YYYYMMDDhhmmss.
//    -end               - End time of the query in form YYYYMMDDhhmmss.
//    [-timezone]        - Timezone of start and end time. Output times also will be shown in this timezone.
//    [-num_threads]     - number of threads which will process the requests of the pool.
//
//################################################################

import com.omd.jomd.*;

import java.io.*;
import java.util.*;

public class RequestPoolProc
{
	// Declaring OneTickLib public static to avoid its destruction during program execution.
	public static OneTickLib lib = null;

	private String context;
	private String symbolFile;
	private String otqQuery;
	private Date start;
	private Date end;
	private String timezone;
	private int num_worker_threads;

	// Defines the entry point for the console application.
	//------------------------------------------------------------
	public static void main(String argv[])throws java.io.IOException, java.lang.Exception
	{
		try
		{
			lib = new OneTickLib(null);
			RequestPoolProc example = new RequestPoolProc();
			ExampleUtil.CmdLine options = new ExampleUtil.CmdLine(argv);
			example.processOptions(options);
			example.runExample();
		}
		catch (ExampleUtil.OmdExampleException error)
		{
			if (error.getMessage() != null)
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

	// Process command line arguments.
	//------------------------------------------------------------
	void processOptions(ExampleUtil.CmdLine options) throws OneTickException,ExampleUtil.OmdExampleException
	{
		// Processing help option
		if (options.getParam("help", false) >= 0)
		{
			usage();
			throw new ExampleUtil.OmdExampleException();
		}
		num_worker_threads = Integer.parseInt(options.getValue("num_threads", "1"));
		symbolFile = options.getValue("symbol_file");
		otqQuery = options.getValue("otq_file");
		context = options.getValue("context", "DEFAULT");

		timezone = options.getValue("timezone", "GMT");
		String value = options.getValue("start");
		start = ExampleUtil.YYYMMDDhhmmss2Date(value, timezone);
		value = options.getValue("end");
		end = ExampleUtil.YYYMMDDhhmmss2Date(value, timezone);
	}


	// Running the examples which processed distinct requests in a request pool.
	void runExample()throws OneTickException,ExampleUtil.OmdExampleException, FileNotFoundException, IOException, InterruptedException
	{
		Connection conn = new Connection();
		conn.connect(context);

		TimeIntervalProperties ti = new TimeIntervalProperties();

		// As the example takes only one start end pair, then all the requests will have same start and end times.
		boolean query_latest_time_range_flag = true;
		RequestPoolProcessor req_pool_processor = new RequestPoolProcessor(num_worker_threads, query_latest_time_range_flag, ti, conn);

		OtqQuery otq_query = new OtqQuery(otqQuery);
		int query_handle = req_pool_processor.register_otq_query(otq_query);
		req_pool_processor.run();

		ArrayList<RequestPoolParameters> storage = new ArrayList<RequestPoolParameters>();
		BufferedReader in = new BufferedReader(new FileReader(symbolFile));
		String symbol;
		while ((symbol = in.readLine()) != null)
		{
			if (symbol.charAt(0) == '#')
				continue;

			// Creating requests for individual securities and adding them to the request pool processor.

			SymbolSpec symbol_spec = new SymbolSpec(symbol);
			RequestPoolParameters request_params = new RequestPoolParameters();
			request_params.set_symbol_spec(symbol_spec);
			request_params.set_start_time(start);
			request_params.set_end_time(end);

			storage.add(request_params);

			InfoCallback callback = new InfoCallback(timezone);
			req_pool_processor.add_request(query_handle, request_params, callback);
		}

		boolean process_outstanding_requests = true;
		req_pool_processor.stop(process_outstanding_requests);
	}

	// Print out available command line arguments.
	//------------------------------------------------------------
	void usage()
	{
		System.out.println("Usage: RequestPoolProc OPTION ...\n"
		+ "  [-context <context_name>]\n"
		+ "  -otq_file <YYYYMMDDhhmmss>\n"
		+ "  -symbol_file <symbol file>\n"
		+ "  -start <YYYYMMDDhhmmss>\n"
		+ "  -end <YYYYMMDDhhmmss\n"
		+ "  [-timezone <timezone_name>]\n"
		+ "  [-num_threads <num_worker_threads]\n"
		+ "  [-help]");
	}
}
