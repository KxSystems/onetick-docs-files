/**
 * Writes a thousand of fake ticks into a native raw file. Tick timestamps are set within an hour before the execution time.
 */

import com.omd.jomd.*;
import java.util.*;

enum PrlIndices
{
    PRICE, SIZE, BUY_SELL_FLAG, TICK_STATUS, DELETED_TIME, RECORD_TYPE, CONTRIBUTOR
};

public class TickDumpWriterExamplePrl
{
    private static String global_dbname=null;
    private static String global_mount_name="mount1";
    private static String global_location="PRIMARY";
    private static String global_context_name="DEFAULT";

    public static void main(String argv[])
    {
        try
        {
            OneTickLib lib = new OneTickLib(null);
            parseOptions(argv);
            mainFunc(global_context_name,global_dbname,global_mount_name,global_location);
        }
        catch (Exception exception)
        {
            System.err.println("Exception was thrown: "+exception+ "\n");
            System.exit(-1);
            
        }
        System.exit(0);
    }
    static void parseOptions(String argv[])
    {
        for (int i=0; i < argv.length;++i)
        {
            if (argv[i].equals("-db_name")==true || argv[i].equals("-dbname")==true)    
            {
                ++i;
                if (i >= argv.length)
                {
                    usage();
                    throw new RuntimeException("Invalid parameters: -db_name/-dbname was not specified");
                }
                global_dbname=argv[i];
            }
            else if (argv[i].equals("-mount")==true)   
            {
                ++i;
                if (i >= argv.length)
                {
                    usage();
                    throw new RuntimeException("Invalid parameters: -mount was not specified");
                }
                global_mount_name=argv[i];
            }
            else if (argv[i].equals("-location")==true) 
            {
                ++i;
                if (i >= argv.length)
                {
                    usage();
                    throw new RuntimeException("Invalid parameters: -location was not specified");
                }
                global_location=argv[i];
            }
            else if (argv[i].equals("-context")==true)  
            {
                ++i;
                if (i >= argv.length)
                {
                    usage();
                    throw new RuntimeException("Invalid parameters: -context was not specified");
                }
                global_context_name=argv[i];
            }
        }
        if (global_dbname==null)
        {
            usage();
            throw new RuntimeException("Invalid parameters: -db_name/-dbname was not specified");
        }
        if (global_mount_name==null)
        {
            usage();
            throw new RuntimeException("Invalid parameters: -mount was not specified");
        }

    }

    static void usage()
    {
        System.err.println("usage: TickDumpWriterExample -db_name/-dbname <database name> -mount <mount_name> -location <location> -context <context_name> \n");
    }

    static void mainFunc(String context_name,String dbname,String mount_name,String location)
    {
        Logger.log(Logger.severity_t.INFO_MSG, "Starting tick dump writer for books...");

        // Create TickDumpWriter object
        TickDumpWriter tick_dump_writer = new TickDumpWriter(context_name,dbname,location,mount_name);

        // Set the frequency of automatic flushing to 1 sec.
        // By default, automatic flushing is disabled. Calling method flush() explicitely is prefered,
        // because automatic flushing introduces synchronization, and is therefore more CPU-intensive. 
        //tick_dump_writer.set_auto_flush_interval(1000);

    	boolean track_changes_flag=false; // we will not send corrections to PRL ticks
        TickDescriptor tick_descriptor= new TickDescriptor("prl_struct",track_changes_flag);

        tick_descriptor.add_field("PRICE",DataType.data_type_t.TYPE_DOUBLE);
        tick_descriptor.add_field("SIZE",DataType.data_type_t.TYPE_INT32);
        tick_descriptor.add_field("BUY_SELL_FLAG",DataType.data_type_t.TYPE_INT8);
        tick_descriptor.add_field("TICK_STATUS",DataType.data_type_t.TYPE_INT8);
        tick_descriptor.add_field("DELETED_TIME",DataType.data_type_t.TYPE_TIME_MSEC64);
        tick_descriptor.add_string_field("RECORD_TYPE",1);
        tick_descriptor.add_string_field("CONTRIBUTOR",8);

        StringCollection state_key_field_names = new StringCollection();
        state_key_field_names.add("PRICE");
        state_key_field_names.add("CONTRIBUTOR");
	    tick_descriptor.set_state_key_fields(state_key_field_names,2);

        TickDumpWriterTickDescriptorHandle tick_descriptor_handle=tick_dump_writer.submit_tick_descriptor(tick_descriptor);

        // setting initial values for prl ticks
        int num_ticks = 3600 * 3;
        Date cur_time = new Date(System.currentTimeMillis()- num_ticks * 1000);
        double buy_price = 90.0;
        int buy_size = 100;
        double sell_price = 100.0;
        int sell_size = 200;
        int buy_sell_flag = 0;
        int tick_status = 0;
        long deleted_time = 0;
        String record_type = "Z";
        String contributor = ""; 

        DynamicTick prl_tick = new DynamicTick(tick_descriptor_handle);

        //set field values for Z tick
        prl_tick.set_value(PrlIndices.PRICE.ordinal(), 0);
        prl_tick.set_value(PrlIndices.SIZE.ordinal(), 0);
        prl_tick.set_value(PrlIndices.BUY_SELL_FLAG.ordinal(), 0);
        prl_tick.set_value(PrlIndices.TICK_STATUS.ordinal(), 0);
        prl_tick.set_value(PrlIndices.DELETED_TIME.ordinal(), 0);
        prl_tick.set_value(PrlIndices.RECORD_TYPE.ordinal(), record_type);
        prl_tick.set_value(PrlIndices.CONTRIBUTOR.ordinal(), contributor);
        tick_dump_writer.submit_tick("IBM.N-PRL", tick_descriptor_handle, cur_time, prl_tick);

        record_type = "R";
        contributor = "AAAAAA";
        prl_tick.set_value(PrlIndices.RECORD_TYPE.ordinal(), record_type);
        prl_tick.set_value(PrlIndices.CONTRIBUTOR.ordinal(), contributor);

        for (int i = 0; i < num_ticks; ++i)
        {
            cur_time.setTime(cur_time.getTime() + 1000); //add one second
            if (i % 2 == 0)
            {
                prl_tick.set_value(PrlIndices.PRICE.ordinal(), buy_price);
                prl_tick.set_value(PrlIndices.SIZE.ordinal(), buy_size);
                prl_tick.set_value(PrlIndices.BUY_SELL_FLAG.ordinal(), 0);
                prl_tick.set_value(PrlIndices.CONTRIBUTOR.ordinal(), contributor);
                tick_dump_writer.submit_tick("IBM.N-PRL", tick_descriptor_handle, cur_time, prl_tick);

                buy_price += 0.01;
                if (buy_price > 92.0)
                {
                    buy_price = 90.00;
                }
                buy_size += 10;
                if (buy_size == 400)
                {
                    buy_size = 100;
                }
                if (contributor.charAt(0) == 'A')
                {
                    contributor = "BBBBBB";
                }
                else
                {
                    contributor = "AAAAAA";
                }
            }
            else
            {
                prl_tick.set_value(PrlIndices.PRICE.ordinal(), sell_price);
                prl_tick.set_value(PrlIndices.SIZE.ordinal(), sell_size);
                prl_tick.set_value(PrlIndices.BUY_SELL_FLAG.ordinal(), 1);
                prl_tick.set_value(PrlIndices.CONTRIBUTOR.ordinal(), contributor);
                tick_dump_writer.submit_tick("IBM.N-PRL", tick_descriptor_handle, cur_time, prl_tick);

                sell_price -= 0.01;
                if (sell_price < 97.0)
                {
                    sell_price = 100.00;
                }
                sell_size += 10;
                if (sell_size == 1000)
                {
                    sell_size = 100;
                }
            }
        }

        tick_dump_writer.flush();
        tick_dump_writer.delete();  // ATTENTION: in asynchronous mode it's important to call delete() to actually flush ticks to disk
        Logger.log(Logger.severity_t.INFO_MSG, "Exiting tick dump writer...");
    }
}
