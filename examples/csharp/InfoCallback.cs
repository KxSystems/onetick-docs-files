
//================================================================
//
// class InfoCallback 
// User defined callback that just prints out the input data.
//
//================================================================

using System;
using System.IO;
using omd.onetick;


public class InfoCallback : CSharpOutputCallback
{
    //------------------------------------------------------------
    // Member data
    //------------------------------------------------------------

    // Name of current symbol
    private String symbol;

    // Callback label
    private String label;

    /// Timezone
    private String timezone;

    //------------------------------------------------------------
    // Construction, destruction, initialization.
    //------------------------------------------------------------

    // Constructor
    //    tz - Timestamps are shown in this timezone. 
    //------------------------------------------------------------
    public InfoCallback(String tz)
    {
        timezone = tz;
    }

    //public InfoCallback() { }

    //------------------------------------------------------------
    // Overriden methods.
    //------------------------------------------------------------

    // Create a new instance of a callback object
    //------------------------------------------------------------

    public override CSharpOutputCallback replicate()
    {
        InfoCallback cb = new InfoCallback(timezone);
        cb.symbol = symbol;
        cb.label = label;
        return cb;
    }

    // Called to report the the label assigned to this callback object  

    // Assign label to this callback object
    //------------------------------------------------------------
    public override void process_callback_label(String callback_label)
    {
        Console.WriteLine(" Processing callback label " + callback_label);
        label = callback_label;
    }

    // Report name of security which ticks are processed 
    //------------------------------------------------------------
    public override void process_symbol_name(String symbol_name)
    {
        Console.WriteLine(" Processing symbol name " + symbol_name);
        symbol = symbol_name;
    }

    // Report a named group of securities, i.e. portfolio 
    //------------------------------------------------------------
    public override void process_symbol_group_name(String symbol_group_name)
    {
        Console.WriteLine(" Processing symbol group name " + symbol_group_name);
    }

    // Report a tick type of the security ticks which are processed 
    //------------------------------------------------------------
    public override void process_tick_type(tick_type_t tick_type)
    {
        Console.WriteLine(" Processing tick_type " + tick_type.get_tick_type_spec());
    }

    //	Process tick descriptor
    //------------------------------------------------------------
    public override void process_tick_descriptor(TickDescriptor tick_descriptor)
    {
        Console.WriteLine(" Processing tick descriptor");
        for (int i = 0; i < tick_descriptor.get_num_of_fields(); ++i)
        {
            TickField field = tick_descriptor.get_field(i);
            Console.WriteLine("   " + field.get_name() + " type: " + field.get_type() + " size: " + field.get_size());
        }
    }

    // Process tick.
    //------------------------------------------------------------
    public override void process_event(Tick tick, DateTime time)
    {
        Console.WriteLine(" Processing tick: " + ExampleUtil.Date2String(time, timezone) + " " + label + " " + symbol);
        for (int i = 0; i < tick.get_num_of_fields(); ++i)
        {
            DataType.data_type_t type = tick.get_type(i);
            if ((type == DataType.data_type_t.TYPE_INT8)   ||
                (type == DataType.data_type_t.TYPE_INT16)  ||
                (type == DataType.data_type_t.TYPE_INT32)  ||
                (type == DataType.data_type_t.TYPE_UINT32) ||
                (type == DataType.data_type_t.TYPE_TIME32))
            {
                Console.Write(tick.get_int(i));
                Console.Write(" ");
            }
            else if (type == DataType.data_type_t.TYPE_INT64)
            {
                Console.Write(tick.get_int64(i));
                Console.Write(" ");
            }
            else if (type == DataType.data_type_t.TYPE_STRING)
            {
                Console.Write(tick.get_string(i) + " ");
            }
            else if ((type == DataType.data_type_t.TYPE_FLOAT) || (type == DataType.data_type_t.TYPE_DOUBLE))
            {
                Console.Write("{0:f5}", tick.get_double(i));
                Console.Write(" ");
            }
            else if (type == DataType.data_type_t.TYPE_TIME_MSEC64 || type == DataType.data_type_t.TYPE_TIME_NSEC64)
            {
                long msec = tick.get_int64(i);
                long res = csomd_native.gmt_seconds_to_YYYYMMDDhhmmss(msec / 1000, timezone);
                String str_res = Convert.ToString(res);
                String msec_str = Convert.ToString(msec % 1000);
                Console.Write(str_res + '.' + msec_str + " ");
            }
            else
            {
                Console.Write(tick.field_as_string(i) + " ");
            }
        }
        Console.WriteLine();
    }

    // Process sorting order 
    //------------------------------------------------------------
    public override void process_sorting_order(bool sorted_by_time_flag)
    {
        Console.Write(" Processing sorting order: sorted_by_time flag is ");
        if (!sorted_by_time_flag)
            Console.Write("not ");
        Console.WriteLine("set");
    }

    // Report data quality changes
    //------------------------------------------------------------
    public override void process_data_quality_change(String symbol_name, DataQualityType data_quality, DateTime time)
    {
        Console.Write(" Processing data_quality_change: symbol: " + symbol_name + " data quality type: ");
        Console.Write(data_quality);
        Console.WriteLine(" time: " + ExampleUtil.Date2String(time, timezone));
    }

    // Called after all the ticks were submitted
    //------------------------------------------------------------
    public override void done()
    {
        Console.WriteLine("Done " + symbol);
    }

    // Error processing
    //------------------------------------------------------------
    public override void process_error(int error_code, String error_msg)
    {
        Console.WriteLine("Processing error: " + error_msg);
    }
}
