//################################################################
//
//      ArchiveLoaderExample.cs
//
// This example illustrates how to implement archive loader
// using classes Tick and DynamicTick
// DynamicTick is used for ticks with varstring fields. 
//
//################################################################

using System;
using System.IO;

using omd.onetick;

namespace omd.onetick.examples
{
class ArchiveLoaderExample
{
    OneTickLib lib;
    ArchiveLoaderExample()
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
        String datadate_str = options.getValue("datadate");
        Console.WriteLine("datadate = " + datadate_str);

        Logger.log(Logger.severity_t.INFO_MSG, "Starting archive loader...");

        // creating the loader object
        ArchiveLoader loader = new ArchiveLoader(System.Int32.Parse(datadate_str), context, db_name, new ArchiveLoaderTuningParams(), false);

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
        ArchiveTickDescriptorHandle handle_trd = loader.submit_tick_descriptor(tick_descriptor_trd);
        Tick trd_tick = new Tick(handle_trd);
        ArchiveTickDescriptorHandle handle_qte = loader.submit_tick_descriptor(tick_descriptor_qte);
        Tick qte_tick = new Tick(handle_qte);
        ArchiveTickDescriptorHandle handle_msg = loader.submit_tick_descriptor(tick_descriptor_msg);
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

        // The first tick will have timestamp 2PM GMT of the given date
        TimeParser tp = new TimeParser("%Y%m%d%H%M%S", "GMT");
        datadate_str +="140000";
        timeval_t ts = tp.parse_time(datadate_str); 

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
            loader.submit_tick("SYM-TRD", handle_trd, ts, trd_tick);
            ts.set_msec(ts.get_msec() + 100);

            //set field values in qte_tick and submit a tick
            qte_tick.set_value(qte_ask_price_index, qte_ask_price);
            qte_tick.set_value(qte_bid_price_index, qte_bid_price);
            qte_tick.set_value(qte_ask_size_index, qte_ask_size);
            qte_tick.set_value(qte_bid_size_index, qte_bid_size);
            loader.submit_tick("SYM-QTE", handle_qte, ts, qte_tick);
            ts.set_msec(ts.get_msec() + 100);

            //set field values in msg_tick and submit a tick
            msg_tick.set_value(msg_seq_num_index, seq_num);
            msg_tick.set_value(msg_index, msg);
            loader.submit_tick("SYM-MSG", handle_msg, ts, msg_tick);
            ts.set_msec(ts.get_msec() + 100);
        }

        // submit trade correction
        seq_num = 1;
        trd_price = 89.999;
        trd_tick.set_value(trd_price_index, trd_price);
        trd_tick.set_value(trd_seq_num_index, seq_num);
        loader.submit_correction("SYM-TRD", handle_trd, ts, trd_tick, CorrectionType.correction_type_t.CORRECT);
        
        loader.all_ticks_submitted();

        // We need to keep OneTickLib object in scope
        GC.KeepAlive(lib);
    }

    // Print out available command line arguments.
    //------------------------------------------------------------
    static void usage()
    {
        Console.WriteLine("Usage: ArchiveLoaderExample.exe Options ...\n"
        + "  [-context <context name>] (Default: \"DEFAULT\")\n"
        + "  -db_name <db_name>\n"
        + "  -datadate <YYYYMMDD>\n"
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
                var app = new ArchiveLoaderExample();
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
