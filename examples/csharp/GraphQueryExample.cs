using System;
using System.Collections.Specialized;

using omd.onetick;

namespace omd.onetick.examples
{
    // =====================================================================
    //  This example illustrates how to construct and evaluate graph query.
    //  The same query as in the examples/otqs/graph_example.otq file 
    //  constructed and evaluated.
    // =====================================================================

    class GraphQueryExample
    {
		OneTickLib lib;
		
        GraphQueryExample()
		{
			// Initialize OneTick API
			lib = new OneTickLib(null);
		}
		
		void runExample(string context)
        {
			string tz = "EST5EDT";
            System.Console.WriteLine("Starting C#/.NET example graph_query_example.");
            System.Console.WriteLine("Construct and evaluate graph query\n");

            // Connect to context 
            Connection conn = new Connection();
            conn.connect(context);

            // Create user callback object
            InfoCallback cb = new InfoCallback(tz);

			// Create objects to evaluate chain query
			Graph graph = new Graph();
			RequestGroup group = new RequestGroup();

			// Create start and end time
			timeval_t start = timeval_t.create_time(2003, 12, 1, 9, 30, 0, 0, 0, tz);
			timeval_t end = timeval_t.create_time(2003, 12, 1, 16, 0, 0, 0, 0, tz);

			// Create symbols collection
			omd.onetick.StringCollection symbols = new omd.onetick.StringCollection();
			symbols.Add("DEMO_L1::AA");

			// Construct query

			EventProcessor eventproc = graph.add_root("ADD_FIELD", cb);
			eventproc.set_parameter("FIELD","Ticks");
			eventproc.set_parameter("VALUE","100");

			eventproc = eventproc.add_source("PASSTHROUGH");
			eventproc.set_parameter("FIELDS","Morning.FIRST.SIZE,Morning.LAST.SIZE,Morning.AVERAGE.SIZE,Evening.FIRST.SIZE,Evening.LAST.SIZE,Evening.AVERAGE.SIZE");

			eventproc = eventproc.add_source("JOIN_BY_TIME");
			eventproc.set_parameter("JOIN_TYPE","INNER");
			eventproc.set_parameter("SOURCE_ORDER","Morning,Evening");

			EventProcessor morning = eventproc.add_source("COMPUTE","Morning");
			morning.set_parameter("COMPUTE", "FIRST(INPUT_FIELD_NAME=SIZE,OUTPUT_FIELD_NAME=SIZE),LAST(INPUT_FIELD_NAME=SIZE,OUTPUT_FIELD_NAME=SIZE),AVERAGE(INPUT_FIELD_NAME=SIZE, OUTPUT_FIELD_NAME=SIZE)");
			morning.set_parameter("BUCKET_INTERVAL", "0");
			morning.set_parameter("BUCKET_INTERVAL_UNITS", "SECONDS");

			EventProcessor evening = eventproc.add_source("COMPUTE","Evening");
			evening.set_parameter("COMPUTE", "FIRST(INPUT_FIELD_NAME=SIZE, OUTPUT_FIELD_NAME=SIZE),LAST(INPUT_FIELD_NAME=SIZE,OUTPUT_FIELD_NAME=SIZE),AVERAGE(INPUT_FIELD_NAME=SIZE, OUTPUT_FIELD_NAME=SIZE)");
			evening.set_parameter("BUCKET_INTERVAL", "0");
			evening.set_parameter("BUCKET_INTERVAL_UNITS", "SECONDS");

			eventproc = morning.add_source("FIRST_TICK");
			eventproc.set_parameter("BUCKET_INTERVAL","0");
			eventproc.set_parameter("BUCKET_INTERVAL_UNITS","SECONDS");
			eventproc.set_parameter("NUM_TICKS","100");
			eventproc.bind_tick_type("TRD");

			eventproc = evening.add_source("LAST_TICK");
			eventproc.set_parameter("BUCKET_INTERVAL", "0");
			eventproc.set_parameter("BUCKET_INTERVAL_UNITS", "SECONDS");
			eventproc.set_parameter("NUM_TICKS", "100");
			eventproc.bind_tick_type("TRD");

			// Evaluate query
			group.add_requests(symbols, graph, start, end, 0);
			group.process_requests(conn);

			// Disconnect
			conn.disconnect();

			// We need to keep OneTickLib object in scope
			GC.KeepAlive(lib);
		}
	
		static int Main(string[] args)
		{
			try
			{
				var app = new GraphQueryExample();
                app.runExample(args.Length > 0 ? args[0] : "DEFAULT");
                return 0;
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
