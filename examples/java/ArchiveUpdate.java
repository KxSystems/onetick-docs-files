//################################################################
//
//      ArchiveUpdate.java
//
// This example illustrates how to create and update archive.
//
// To run this example, we need to specify entry in the locator file for archive database. 
// For example, if our database name is "EXAMPLE", we need to add the following
// <DB> section in the locator file (client_data/config/locator.server)under the <DATABASES> tag: 
//                                                                           
// <DN ID="EXAMPLE" SYMBOLOGY="TICKER_DEMO" PRIMARY_KEY="TIMESTAMP">
//   <LOCATIONS>
//     <location access_method="file" location="C:/OMD/data/test" start_time="19900101000000" end_time="20101231240000" />
//   </LOCATIONS>
// </DB>
//
//  This example should be run 2 times:
//  1.	run_example ArchiveUpdate -db_name TEST -sort_dir c:\tmp -date 20090827
//  Database TEST is loaded for date 20090827 and contains 100 ticks of type TRD for symbol "AA".
//  2.	run_example ArchiveUpdate -db_name TEST -sort_dir c:\tmp -date 20090827 -update true
//  Every fifth tick will be updated.
//              
//################################################################

import com.omd.jomd.*;

import java.util.*;
import java.io.*;

public class ArchiveUpdate
{
	private String context;
    private String dbName;
	private String sortDir;
    private String yyyymmdd;
    private String hhmmss;
	private boolean update;

	static
	{
		// Initialize OneTick API
		OneTickLib lib = new OneTickLib(null);
	}

	// Run example.
	//------------------------------------------------------------
	void runExample()throws OneTickException,ExampleUtil.OmdExampleException,java.io.IOException
	{
		// Create tick descriptor
		boolean track_changes_flag = true;
		TickDescriptor tick_descriptor = new TickDescriptor("trd_struct", track_changes_flag);
		tick_descriptor.add_field("PRICE", DataType.data_type_t.TYPE_DOUBLE);
		tick_descriptor.add_field("SIZE", DataType.data_type_t.TYPE_INT32);
		tick_descriptor.add_string_field("COND_CODE", 8);

		String start = yyyymmdd + hhmmss;
		Date d = ExampleUtil.YYYMMDDhhmmss2Date(start, "GMT");
		Random generator = new Random();
		int date_int = Integer.parseInt(yyyymmdd);

		ArchiveLoaderTuningParams params = new ArchiveLoaderTuningParams();
		long msec = d.getTime();
		double price = 80.01;
		int size = 100;
		Date cur_d = new Date();

		// Generating ticks and loading data base

		if (!update)
		{
			ArchiveLoader archive_loader = new ArchiveLoader(date_int, context, dbName, params, false);
			archive_loader.do_not_add_omdseq();
			ArchiveTickDescriptorHandle tick_descriptor_handle = archive_loader.submit_tick_descriptor(tick_descriptor);

			DynamicTick tick = new DynamicTick(tick_descriptor_handle);

			tick.set_value("COND_CODE", "INSERTED");

			for (int i = 0; i < 100; i++)
			{
				tick.set_value("PRICE", price);
				tick.set_value("SIZE", size);
				cur_d.setTime(msec);
				archive_loader.submit_tick("AA-TRD", tick_descriptor_handle, cur_d, tick);
				size += generator.nextInt(50) - 25;
				price += generator.nextDouble() - 0.5;
				msec = msec + 1000;
			}
			archive_loader.all_ticks_submitted();
			archive_loader.delete();
		}

		// Generating ticks and updating database
		else
		{
			ArchiveLoader archive_loader = new ArchiveLoader(date_int, context, dbName, params, true);
			archive_loader.do_not_add_omdseq();
			ArchiveTickDescriptorHandle tick_descriptor_handle = archive_loader.submit_tick_descriptor(tick_descriptor);

			DynamicTick tick = new DynamicTick(tick_descriptor_handle);

			msec = d.getTime();
			tick.set_value("COND_CODE", "UPDATED");

			for (int i = 0; i < 100; i = i + 5)
			{
				tick.set_value("PRICE", price);
				tick.set_value("SIZE", size);
				cur_d.setTime(msec);
				archive_loader.submit_tick("AA-TRD", tick_descriptor_handle, cur_d, tick);
				size += generator.nextInt(10) - 5;
				price += generator.nextDouble() - 0.5;
				msec = msec + 5000;
			}
			archive_loader.all_ticks_submitted();
			archive_loader.delete();
		}
	}
	// Defines the entry point for the console application.
	//------------------------------------------------------------
	public static void main(String argv[])throws java.io.IOException, java.lang.Exception
	{
		try
		{	
			// Parsing command line
			ExampleUtil.CmdLine options = new ExampleUtil.CmdLine(argv);

			// Processing help option
			if (options.getParam("help", false) >= 0)
			{
				usage();
			}
			else
			{
				ArchiveUpdate example = new ArchiveUpdate();
                example.context = options.getValue("context", "DEFAULT");
				example.dbName = options.getValue("db_name");
				example.sortDir = options.getValue("sort_dir");
				example.yyyymmdd = options.getValue("date");
				example.hhmmss = options.getValue("start_time", "100000");
				String update = options.getValue("update", "false");
				example.update = update.equalsIgnoreCase("true");

				System.out.println("Options:"
				+ "\n  context    = " + example.context
				+ "\n  db_name    = " + example.dbName
				+ "\n  sort_dir   = " + example.sortDir
				+ "\n  date       = " + example.yyyymmdd
				+ "\n  start_time = " + example.hhmmss
				+ "\n  update <true/false> = " + update + "\n");

				example.runExample();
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

	// Print out available command line arguments.
	//------------------------------------------------------------
	static void usage()
	{
		System.out.println("Usage: ArchiveUpdate OPTIONS ...\n" 
		+ "  [-context <context name>] (Default: \"DEFAULT\")\n"
		+ "  -db_name <db_name>\n"
		+ "  -sort_dir <sorting dir>\n"
		+ "  -date <yyyymmdd>\n"
		+ "  [-start_time <hhmmss>] (Default: \"100000\")\n"
		+ "  [-update <true/false>] (Default: \"false\")\n"
		+ "  [-help]\n");
	}
}
