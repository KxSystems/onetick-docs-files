using System;
using System.Collections.Specialized;

using omd.onetick;

namespace omd.onetick.examples
{
    // =====================================================================
    //  This example illustrates how to construct and evaluate chain query.
    //  The same query as in the examples/otqs/chain_example.otq file 
    //  constructed and evaluated.
    // =====================================================================

    class ChainQueryExample
    {
        OneTickLib lib;

        ChainQueryExample()
        {
            lib = new OneTickLib(null);
        }

		void runExample(string context)
        {
            // Connect to context 
            Connection conn = new Connection();
            conn.connect(context);

             // Create object to evaluate chain query
            var chain_group = new ChainQueryGroup();

            // Construct chain query
            var queries = new StringCollection();
            queries.Add(
                "COMPUTE(COMPUTE='FIRST_TIME,LAST_TIME',BUCKET_INTERVAL=100,BUCKET_INTERVAL_UNITS=TICKS)," +
                "ADD_FIELD(FIELD=LENGTH_IN_SECS,VALUE=LAST_TIME.VALUE-FIRST_TIME.VALUE)," +
                "ADD_FIELD(FIELD=LENGTH_IN_TICKS,VALUE=100)," +
                "PASSTHROUGH(FIELDS='LENGTH_IN_TICKS,LENGTH_IN_SECS',GO_BACK_TO_FIRST_TICK=0)");
            chain_group.set_chain_queries(queries);

            // Set aliases (query names)
            var qnames = new StringCollection();
            qnames.Add("aggrs");
            chain_group.set_chain_query_aliases(qnames);

            // set start and end time
            chain_group.set_start_time(timeval_t.create_time(2003, 12, 1, 10, 0, 0, 0, 0, "America/New_York"));
            chain_group.set_end_time(timeval_t.create_time(2003, 12, 1, 12, 0, 0, 0, 0, "America/New_York"));

            // set symbols
            var symbols = new StringCollection();
            //symbols.Add("DEMO_L1::A");
            symbols.Add("DEMO_L1::AA");
            chain_group.set_symbol_names(symbols);

            // Create user callback object
            InfoCallback cb = new InfoCallback("America/New_York");

            // Evaluate query
            RequestGroup.process_chain_queries(chain_group, cb, conn);

            // Disconnect
            conn.disconnect();
            
            // We need to keep OneTickLib object in scope
            GC.KeepAlive(lib);
        }

        static int Main(string[] args)
        {
            try
            {
				var app = new ChainQueryExample();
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
