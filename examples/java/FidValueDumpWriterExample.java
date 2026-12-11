//################################################################
//
//      FidValueDumpWriterExample.java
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

import com.omd.jomd.*;

import java.util.*;
import java.io.*;

public class FidValueDumpWriterExample
{
    private String context;
    private String dbName;
    private String location;
    private String mountName;

    final String symbol_IBM = "IBM";
    final String symbol_A = "A";

    class FidValue
    {
        int fid;
        String value;

        FidValue(int f, String v)
        {
            fid = f;
            value = v;
        }
    }

    static
    {
        // Initialize OneTick API
        OneTickLib lib = new OneTickLib(null);
    }

    // Run example.
    //------------------------------------------------------------
    void runExample()throws OneTickException,ExampleUtil.OmdExampleException,java.io.IOException
    {
        FidValueDumpWriter dump_writer = new FidValueDumpWriter(context, dbName, location, mountName);
        dump_writer.dump_ticks_synchronously();
        dump_writer.compress_output();
        dump_writer.record_all_values_as_strings();
        dump_writer.do_not_add_omdseq();

        long t_end = new Date().getTime();
        long t_start = t_end - 3600000;
        Date ot = new Date(t_start);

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
        dump_writer.begin_record(FidValueDumpWriter.record_type_t.RECORD_IMAGE, ot, symbol_IBM);
        for (int i = 0; i < fids_IBM.length; i++)
            dump_writer.add_value(fids_IBM[i].fid, fids_IBM[i].value);
        dump_writer.add_value(4, 558); /// Add value is overloaded function
        dump_writer.end_record();
        /// After the image the status of security should be reported. Usually the status is 'OK'.
        dump_writer.report_security_status(ot, symbol_IBM, security_status_t.SECURITY_STATUS_OK_OMD, "");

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

        dump_writer.begin_record(FidValueDumpWriter.record_type_t.RECORD_IMAGE, ot, symbol_A);
        for (int i = 0; i < fids_A.length; i++)
            dump_writer.add_value(fids_A[i].fid, fids_A[i].value);
        dump_writer.add_value(4, 558); /// Add value is overloaded function
        dump_writer.end_record();
        /// After the image the status of security should be reported. Usually the status is 'OK'.
        dump_writer.report_security_status(ot, symbol_A, security_status_t.SECURITY_STATUS_OK_OMD, "");

        ot = new Date(t_start);
        while (ot.getTime() < t_end)
        {
            /// 5 update ticks. Updates can carry a subset of a the fields.
            for (int i = 0; i < 5; i++)
            {
                ot = getNextTime(ot);
                dump_writer.begin_record(FidValueDumpWriter.record_type_t.RECORD_UPDATE, ot, symbol_IBM);
                for (int j = 0; j < i + 2; j++)
                    dump_writer.add_value(fids_IBM[j].fid, fids_IBM[j].value);
                dump_writer.end_record();

                ot = getNextTime(ot);
                dump_writer.begin_record(FidValueDumpWriter.record_type_t.RECORD_UPDATE, ot, symbol_A);
                for (int j = 0; j < i + 2; j++)
                    dump_writer.add_value(fids_A[j].fid, fids_A[j].value);
                dump_writer.end_record();
            }
        }
        /// When the memory loader reads the collected files in real time, this will need to be called fast
        /// enough to make sure the collected files are updated on the disk but not so fast that it affects 
        /// the performance of the collector. Every half second or so should be fine.
        dump_writer.flush();

        dump_writer.delete();  // ATTENTION: in asynchronous mode it's important to call delete() to actually flush ticks to disk
    }

    // Generates next timestamp.
    //------------------------------------------------------------
    Date getNextTime(Date t)
    {
        Random rnd = new Random();
        return new Date(t.getTime() + rnd.nextInt(10)*1000);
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
                FidValueDumpWriterExample example = new FidValueDumpWriterExample();
                example.context = options.getValue("context", "DEFAULT");
                example.dbName = options.getValue("db");
                example.location = options.getValue("location", "PRIMARY");
                example.mountName = options.getValue("mount", "mount1");
                                
                System.out.println("Options:"
                + "\n  context    = " + example.context
                + "\n  db         = " + example.dbName
                + "\n  location   = " + example.location
                + "\n  mount      = " + example.mountName + "\n");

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
        System.out.println("Usage: FidValueDumpWriter OPTIONS ...\n" 
        + "  [-context <context name>] (Default: \"DEFAULT\")\n"
        + "  -db <db>\n"
        + "  [-location <location>] (Default: \"PRIMARY\")\n"
        + "  [-mount_name <mount name>] (mount1)\n"
        + "  [-help]\n");
    }
}
