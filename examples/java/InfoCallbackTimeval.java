
//================================================================
//
// class InfoCallbackTimeval
// User defined callback that just prints out the input data.
//
//================================================================

import com.omd.jomd.*;
import java.util.*;
import java.io.*;

//import ExampleUtil.*;

class InfoCallbackTimeval extends JavaOutputCallback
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
	public InfoCallbackTimeval(String tz)
	{
		timezone = tz;
	}

	//------------------------------------------------------------
	// Overriden methods.
	//------------------------------------------------------------

	// Create a new instance of a callback object
	//------------------------------------------------------------
	public JavaOutputCallback replicate()
	{
		InfoCallbackTimeval obj = new InfoCallbackTimeval(timezone);
		obj.symbol = symbol;
		obj.label = label;
		return obj;
	}

	// Assign label to this callback object
    //------------------------------------------------------------
	public void process_callback_label(String callback_label)
	{
		System.out.println(" Processing callback label " + callback_label);
		label = callback_label;
	}

	// Report name of security which ticks are processed
    //------------------------------------------------------------
	public void process_symbol_name(String symbol_name)
	{
		System.out.println(" Processing symbol name " + symbol_name);
		symbol = symbol_name;
	}

	// Report a named group of securities, i.e. portfolio
    //------------------------------------------------------------
	public void process_symbol_group_name(String symbol_group_name)
	{
		System.out.println(" Processing symbol group name " + symbol_group_name);
	}

	// Report a tick type of the security ticks which are processed
    //------------------------------------------------------------
	public void process_tick_type(tick_type_t tick_type)
	{
		System.out.println(" Processing tick_type " + tick_type.get_tick_type_spec());
	}

	//	Process tick descriptor
    //------------------------------------------------------------
	public void process_tick_descriptor(TickDescriptor tick_descriptor)
	{
		System.out.println(" Processing tick descriptor");
		for (int i = 0; i < tick_descriptor.get_num_of_fields(); ++i)
		{
			TickField field = tick_descriptor.get_field(i);
			System.out.println("   " + field.get_name() + " type: " + field.get_type() + " size: " + field.get_size());
		}
	}

	// Process tick.
    //------------------------------------------------------------
	public void process_event(Tick tick, JavaTimeval time)
	{
		System.out.println(" Processing tick: " + ExampleUtil.Date2String(time, timezone) + " " + label + " " + symbol);
		for (int i = 0; i < tick.get_num_of_fields(); ++i)
		{
			DataType.data_type_t type = tick.get_type(i);
			if( (type == DataType.data_type_t.TYPE_INT8) ||
				(type == DataType.data_type_t.TYPE_INT16) ||
				(type == DataType.data_type_t.TYPE_INT32) ||
				(type == DataType.data_type_t.TYPE_UINT32) )
			{
				System.out.print(tick.get_int(i));
				System.out.print(" ");
			}
			else if(type == DataType.data_type_t.TYPE_INT64)
			{
				System.out.print(tick.get_int64(i));
				System.out.print(" ");
			}
			else if(type == DataType.data_type_t.TYPE_STRING)
			{
				System.out.print(tick.get_string(i) + " ");
			}
			else if( (type == DataType.data_type_t.TYPE_FLOAT) || (type == DataType.data_type_t.TYPE_DOUBLE) )
			{
				System.out.print(tick.get_double(i));
				System.out.print(" ");
			}
			else if( type == DataType.data_type_t.TYPE_TIME32)
			{
				Date t = new Date(tick.get_int(i) * 1000);
				System.out.print(ExampleUtil.Date2String(t, timezone) + " ");
			}
			else if (type == DataType.data_type_t.TYPE_TIME_MSEC64 || type == DataType.data_type_t.TYPE_TIME_NSEC64)
			{
				Date t = new Date(tick.get_int64(i));
				System.out.print(ExampleUtil.Date2String(t, timezone) + " ");
			}
			else
			{
				System.out.print(tick.field_as_string(i) + " ");
			}
		}
		System.out.println();
	}

	// Process sorting order
    //------------------------------------------------------------
	public void process_sorting_order(boolean sorted_by_time_flag)
	{
		System.out.print(" Processing sorting order: sorted_by_time flag is ");
		if (!sorted_by_time_flag)
			System.out.print("not ");
		System.out.println("set");
	}

	// Report data quality changes
    //------------------------------------------------------------
	public void process_data_quality_change(String symbol_name, DataQualityType data_quality, JavaTimeval time)
	{
		System.out.print(" Processing data_quality_change: symbol: " + symbol_name + " data quality type: ");
		System.out.print(data_quality);
		System.out.println(" time: " + ExampleUtil.Date2String(time, timezone));
	}

    // Called after all the ticks were submitted
    //------------------------------------------------------------
	public void done()
	{
		System.out.println("Done " + symbol);
	}

	// Error processing
    //------------------------------------------------------------
	public void process_error(int error_code, String error_msg)
	{
		System.out.println("Processing error: " + error_msg);
	}
}
