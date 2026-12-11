//################################################################
//
//      FidValueDumpWriterExample.сs
//
// This example illustrates how to implement real-time data collector.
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
class FidValueDumpWriterExample
{
    struct FidValue
    {
        public int fid;
        public String value;

        public FidValue(int f, String v)
        {
            fid = f;
            value = v;
        }
    }
    
    OneTickLib lib;
    
    FidValueDumpWriterExample()
    {
        lib = new OneTickLib(null);
    }

    // Run example.
    //------------------------------------------------------------
    void runExample(ExampleUtil.CmdLine options)
    {
        Console.WriteLine("Options:");
        String context = options.getValue("context", "DEFAULT");
        Console.WriteLine("context = " + context);
        String db_name = options.getValue("db_name");
        Console.WriteLine("db_name = " + db_name);
        String location = options.getValue("location", "PRIMARY");
        Console.WriteLine("location = " + location);
        String mount = options.getValue("mount", "mount1");
        Console.WriteLine("mount = " + mount);

        Logger.log(Logger.severity_t.INFO_MSG, "Starting rt collector...");
		
		// creating the collector object
        using FidValueDumpWriter dump_writer = new FidValueDumpWriter(context, db_name, location, mount);
        dump_writer.enable_auto_heartbeat_generation();
        dump_writer.set_auto_flush_interval(500);

        string symbol_IBM = "IBM";
        string symbol_A = "A";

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

        // Creating an 'image' tick, containing the snapshot values for all fields for IBM.
        FidValue[] fids_IBM = new FidValue[] {
            new FidValue(5, symbol_IBM),
            new FidValue(8, "107.96"),
            new FidValue(9, "200"),
            new FidValue(16, "1202923321.497"),
            new FidValue(18, "1202923321.497"),
            new FidValue(22, "2342848"),
            new FidValue(55, "122201484"),
            new FidValue(361, "1.43"),
            new FidValue(361, "1"),
            new FidValue(854, "t"),
            new FidValue(2500, "0"),
            new FidValue(3171, "1")
         };

        dump_writer.begin_record(FidValueDumpWriter.record_type_t.RECORD_IMAGE, timestamp, symbol_IBM);
        for (int i = 0; i < fids_IBM.Length; i++)
            dump_writer.add_value(fids_IBM[i].fid, fids_IBM[i].value);
        dump_writer.add_value(4, 558); /// Add value is overloaded function
        dump_writer.end_record();
        /// After the image the status of security should be reported. Usually the status is 'OK'.
        dump_writer.report_security_status(timestamp, symbol_IBM, security_status_t.SECURITY_STATUS_OK_OMD, "");

        // Creating an 'image' tick, containing the snapshot values for all fields for A.
        FidValue[] fids_A = new FidValue[] {
            new FidValue(5, symbol_A),
            new FidValue(8, "89.96"),
            new FidValue(9, "150"),
            new FidValue(16, "1202923321.497"),
            new FidValue(18, "1202923321.497"),
            new FidValue(22, "2342848"),
            new FidValue(55, "122201484"),
            new FidValue(361, "1.43"),
            new FidValue(361, "1"),
            new FidValue(854, "t"),
            new FidValue(2500, "0"),
            new FidValue(3171, "1")
         };

        dump_writer.begin_record(FidValueDumpWriter.record_type_t.RECORD_IMAGE, timestamp, symbol_A);
        for (int i = 0; i < fids_A.Length; i++) 
            dump_writer.add_value(fids_A[i].fid, fids_A[i].value);
        dump_writer.add_value(4, 558); /// Add value is overloaded function
        dump_writer.end_record();
        /// After the image the status of security should be reported. Usually the status is 'OK'.
        dump_writer.report_security_status(timestamp, symbol_A, security_status_t.SECURITY_STATUS_OK_OMD, "");

        // Generation 5 update ticks per symbol with 100 msec interval
        // Updates can carry a subset of a the fields.
        for (int i = 0; i < 5; i++)
        {
            timestamp.set_msec(timestamp.get_msec()+100);
            dump_writer.begin_record(FidValueDumpWriter.record_type_t.RECORD_UPDATE, timestamp, symbol_IBM);
            for (int j = i; j < i + 2; j++)
                dump_writer.add_value(fids_IBM[j].fid, fids_IBM[j].value);
            dump_writer.end_record();

            timestamp.set_msec(timestamp.get_msec()+100);
            dump_writer.begin_record(FidValueDumpWriter.record_type_t.RECORD_UPDATE, timestamp, symbol_A);
            for (int j = i; j < i + 2; j++)
                dump_writer.add_value(fids_A[j].fid, fids_A[j].value);
            dump_writer.end_record();
        }
        // We need to keep OneTickLib object in scope
        GC.KeepAlive(lib);
    }
    // Print out available command line arguments.
    //------------------------------------------------------------
    static void usage()
    {
        Console.WriteLine("Usage: FidValueDumpWriterExample.exe Options ...\n"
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
               var app = new FidValueDumpWriterExample();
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
