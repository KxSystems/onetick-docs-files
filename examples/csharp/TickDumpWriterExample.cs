//################################################################
//
//      TickDumpWriterExample.cs
//
// This example illustrates how to implement native data collector
// using classes Tick and DynamicTick
// DynamicTick is used for ticks with varstring fields. 
//
// To run this example, we need to specify RAW_DATA tag in the locator file.
// For example, if our database name is "EXAMPLE", we need to add the following
// <RAW_DATA> section in the locator file (client_data/config/locator.server)under the <DB> tag:
//
// <DB ID="EXAMPLE" SYMBOLOGY="EXAMPLE">
// ...
//   <RAW_DATA>
//     <RAW_DB ID="PRIMARY" prefix="VEND.">
//       <LOCATIONS>
//         <location mount="mount1" location="MY_PATH" start_time="20010101000000" end_time="20200101000000" />
//       </LOCATIONS>
//     </RAW_DB>
//   </RAW_DATA>
// ...
// </DB>
//
// The files created will have names VEND.mount1.YYYYMMDDhhmmss.
// The trailing timestamp is the creation time.
// 'VEND' identifies the vendor.
// Mount name identifies an instance of the collector.
//
//################################################################

using System;
using System.IO;

using omd.onetick;

namespace omd.onetick.examples
{
class TickDumpWriterExample
{
    OneTickLib lib;
    TickDumpWriterExample()
    {
        lib = new OneTickLib(null);
    }

 
    // Run example.
    //------------------------------------------------------------
    void runExample(ExampleUtil.CmdLine options)
    {
        Console.WriteLine("Options:");
        string context = options.getValue("context", "DEFAULT");
        Console.WriteLine("context = " + context);
        string db_name = options.getValue("db_name");
        Console.WriteLine("db_name = " + db_name);
        string location = options.getValue("location", "PRIMARY");
        Console.WriteLine("location = " + location);
        string mount = options.getValue("mount", "mount1");
        Console.WriteLine("mount = " + mount);

        Logger.log(Logger.severity_t.INFO_MSG, "Starting native collector...");

        // creating the collector object
        using TickDumpWriter tick_dump_writer = new TickDumpWriter(context, db_name, location, mount);
        tick_dump_writer.do_not_add_omdseq();
        // recommended to enable in real collectors 
        //tick_dump_writer.enable_auto_heartbeat_generation();
        tick_dump_writer.set_auto_flush_interval(500);
        
        // creating tick descriptors
        int current_index = 0;
        bool track_changes_flag = true;
        TickDescriptor tick_descriptor_trd = new TickDescriptor("trd_struct", track_changes_flag);
        tick_descriptor_trd.add_field("PRICE", DataType.data_type_t.TYPE_DOUBLE);
        int trd_price_index = current_index++;
        tick_descriptor_trd.add_field("SIZE", DataType.data_type_t.TYPE_INT32);
        int trd_size_index = current_index++;
        tick_descriptor_trd.add_string_field("COND_CODE", 8);
        int trd_cond_code_index = current_index++;
        tick_descriptor_trd.add_field("SEQ_NUM", DataType.data_type_t.TYPE_UINT32, true);
        int trd_seq_num_index = current_index;

        current_index = 0;
        track_changes_flag = false;
        TickDescriptor tick_descriptor_qte = new TickDescriptor("quote_struct", track_changes_flag);
        tick_descriptor_qte.add_field("ASK_PRICE", DataType.data_type_t.TYPE_DOUBLE);
        int qte_ask_price_index = current_index++;
        tick_descriptor_qte.add_field("ASK_SIZE", DataType.data_type_t.TYPE_INT32);
        int qte_ask_size_index = current_index++;
        tick_descriptor_qte.add_field("BID_PRICE", DataType.data_type_t.TYPE_DOUBLE);
        int qte_bid_price_index = current_index++;
        tick_descriptor_qte.add_field("BID_SIZE", DataType.data_type_t.TYPE_INT32);
        int qte_bid_size_index = current_index;

        current_index = 0;
        TickDescriptor tick_descriptor_msg = new TickDescriptor("msg_struct", track_changes_flag);
        tick_descriptor_msg.add_field("SEQ_NUM", DataType.data_type_t.TYPE_UINT32, true);
        int msg_seq_num_index = current_index++;
        tick_descriptor_msg.add_varstring_field("MESSAGE");
        int msg_index = current_index;

        // register tick descriptors and creating ticks.
        // ticks will be reused to ensure better performance
        TickDumpWriterTickDescriptorHandle handle_trd = tick_dump_writer.submit_tick_descriptor(tick_descriptor_trd);
        Tick trd_tick = new Tick(handle_trd);
        TickDumpWriterTickDescriptorHandle handle_qte = tick_dump_writer.submit_tick_descriptor(tick_descriptor_qte);
        Tick qte_tick = new Tick(handle_qte);
        TickDumpWriterTickDescriptorHandle handle_msg = tick_dump_writer.submit_tick_descriptor(tick_descriptor_msg);
        // DynamicTick is used because this tick has varstring
        DynamicTick msg_tick = new DynamicTick(handle_msg);

        // This example generates ticks and writes them into raw file in the native format.

        // setting initial values for fields 
        int seq_num = 0;

        double trd_price = 90.00;
        int trd_size = 100;
        string trd_cond_code = "AAAAAAAA";

        double qte_bid_price = 89.90;
        int qte_bid_size = 1000;
        double qte_ask_price = 90.05;
        int qte_ask_size = 100;

        string msg = "Message";

        // 100 group of 3 ticks will generated
        int num_ticks = 100;

		// Get optional datadate
		string datadate = options.getValue("datadate", null);
		var timestamp = timeval_t.get_current_time();
 
		if (!string.IsNullOrEmpty(datadate))
		{
			// If datadate provided, override date part and fix the time to 12:00PM
			// The first tick will have this timestamp.
			if (!DateTime.TryParseExact(
				datadate,
				"yyyyMMdd",
				System.Globalization.CultureInfo.InvariantCulture,
				System.Globalization.DateTimeStyles.None,
				out DateTime parsedDate))
			{
				throw new Exception("Invalid datadate format. Use YYYYMMDD.");
			}

			int year  = int.Parse(datadate.Substring(0, 4));
			int month = int.Parse(datadate.Substring(4, 2));
			int day   = int.Parse(datadate.Substring(6, 2));

			DateTime newDateTime = new DateTime(
				year,
				month,
				day,
				12, // Hours
				0, // Minutes
				0, // Seconds
				0 // Millis
			);

			// Convert to Unix epoch milliseconds (UTC-based)
			long epochMillis = new DateTimeOffset(newDateTime).ToUnixTimeMilliseconds();
			timestamp.set_msec(epochMillis);
		}
		else
		{
			// Default behavior: set the first tick timestamp to 1 hour before now
			timestamp.set_msec(timestamp.get_msec() - 3600 * 1000);
		}

        for (int i = 0; i < num_ticks; ++i)
        {
            trd_price += 0.01;
            if (trd_price > 92.0)
            {
                trd_price = 90.00;
            }

            qte_bid_price += 0.01;
            if (qte_bid_price >= trd_price)
            {
                qte_bid_price = 89.90;
            }

            qte_ask_price += 0.01;
            if (qte_ask_price > 92.50)
            {
                qte_ask_price = trd_price + 0.05;
            }

            trd_size += 10;
            if (trd_size == 400)
            {
                trd_size = 100;
            }

            qte_bid_size += 10;
            if (qte_bid_size >= 3000)
            {
                qte_bid_size = 100;
            }

            qte_ask_size += 10;
            if (qte_ask_size >= 3000)
            {
                qte_ask_size = 100;
            }

            if (trd_cond_code[0] == 'A')
            {
                trd_cond_code = "BBBBBBBB";
            }
            else
            {
                trd_cond_code = "AAAAAAAA";
            }
            msg = msg + seq_num;
            if (msg.Length>128)
            {
                msg = "Message";
            }
            ++seq_num;

            //set field values in trd_tick and submiot a tick
            trd_tick.set_value(trd_price_index, trd_price);
            trd_tick.set_value(trd_size_index, trd_size);
            trd_tick.set_value(trd_cond_code_index, trd_cond_code);
            trd_tick.set_value(trd_seq_num_index, seq_num);
            tick_dump_writer.submit_tick("SYM-TRD", handle_trd, timestamp, trd_tick);
            timestamp.set_msec(timestamp.get_msec() + 100);

            //set field values in qte_tick and submit a tick
            qte_tick.set_value(qte_ask_price_index, qte_ask_price);
            qte_tick.set_value(qte_bid_price_index, qte_bid_price);
            qte_tick.set_value(qte_ask_size_index, qte_ask_size);
            qte_tick.set_value(qte_bid_size_index, qte_bid_size);
            tick_dump_writer.submit_tick("SYM-QTE", handle_qte, timestamp, qte_tick);
            timestamp.set_msec(timestamp.get_msec() + 100);

            //set field values in msg_tick and submit a tick
            msg_tick.set_value(msg_seq_num_index, seq_num);
            msg_tick.set_value(msg_index, msg);
            tick_dump_writer.submit_tick("SYM-MSG", handle_msg, timestamp, msg_tick);
            timestamp.set_msec(timestamp.get_msec() + 100);
        }

        // submit trade correction
        seq_num = 1;
        trd_price = 89.95;
        trd_tick.set_value(trd_price_index, trd_price);
        trd_tick.set_value(trd_seq_num_index, seq_num);
        tick_dump_writer.submit_correction("SYM-TRD", handle_trd, timestamp, trd_tick, CorrectionType.correction_type_t.CORRECT);

        // We need to keep OneTickLib object in scope
        GC.KeepAlive(lib);
    }

    // Print out available command line arguments.
    //------------------------------------------------------------
    static void usage()
    {
        Console.WriteLine("Usage: TickDumpWriterExample.exe Options ...\n"
        + "  [-context <context name>] (Default: \"DEFAULT\")\n"
        + "  -db_name <db_name>\n"
        + "  [-location <location>] (Default: \"PRIMARY\")\n"
        + "  [-mount <mount name>] (mount1)\n"
		+ "  [-datadate <YYYYMMDD>]\n"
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
                var app = new TickDumpWriterExample();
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
