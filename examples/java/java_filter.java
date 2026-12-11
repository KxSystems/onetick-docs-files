//################################################################
//
//      java_filter.java
//
// This example illustrates filter UDF.
// This filter outputs trades that are greater than the latest mid quote
//              
//################################################################

import com.omd.jomd.*;

//================================================================
// To implement a UDF in Java, a class derived from a Java
// UDF creator base class should be defined
//================================================================

public class java_filter extends JavaUDProcessorFilterCreator
{
	//================================================================
	// The UDF itself is defined as a static inner class inside the creator.
	// It derives from a UDF base class .
	//================================================================

	public static class java_filter_proc extends JavaUDProcessorFilter 
	{
		private int trd_index = 0;
		private int quote_index = 1;
		private int ask_price_index = -1;
		private int bid_price_index = -1;
		private int price_index = -1;
		private double current_mid_price = -1;

		//Constructor
		/*public java_filter_proc()
		{
			trd_index = 0;
			quote_index = 1;
			ask_price_index = -1;
			bid_price_index = -1;
			price_index = -1;
			current_mid_price = -1;
		}*/

		// If returns true,only ticks with this source_index and ticks that have the same
		// tick descriptor as ticks with this source index will be propagated. 
		public boolean should_propagate_ticks(int source_index)
		{
			return (source_index==trd_index);
		}

		// Method for processing a tick descriptor.
		public void process_tick_descriptor(TickDescriptor tick_descriptor, int source_index)
		{
			int num_fields=tick_descriptor.get_num_of_fields();
			for (int i=0;i<num_fields;++i)
			{
				TickField field=tick_descriptor.get_field(i);
				if ( field.get_name().equals("ASK_PRICE") )
				{
					ask_price_index=i;
				}
				else if ( field.get_name().equals("BID_PRICE") )
				{
					bid_price_index=i;
				}
				else if ( field.get_name().equals("PRICE") )
				{
					price_index=i;
				}
			}
		}

		// If returns true, the tick will be propagated to the parent and sinks of this user-defined event processor.
		public boolean tick_matches(Tick input_tick, java.util.Date timestamp, int source_index)
		{
			if (source_index == trd_index ) 
			{
				double price=input_tick.get_double(price_index);
				if (price <= current_mid_price )
				{
					return false;
				}
				else
				{
					return true;
				}
			}
			else if (source_index == quote_index)
			{
				double ask_price=input_tick.get_double(ask_price_index);
				double bid_price=input_tick.get_double(bid_price_index);
				current_mid_price=(ask_price+bid_price)/2;
				return false;
			}
			return false;
		}

		public void set_source_order_for_source_name(String source_name, int source_order)
		{
			if ( source_name.equals("TRD") )
			{
				trd_index=source_order;
			}
			else if ( source_name.equals("QTE") )
			{
				quote_index=source_order;
			}
		}

		// Error processing
		public void process_error(int error_code, String error_msg, int source_index) 
		{
			throw new RuntimeException("Error in java_filter UDF: " + error_msg);
		}

		// This method that is invoked after all ticks have already been submitted to this user-defined event processor.
		/*public void done(Tick output_tick) 
		{
		}*/
	}
	
	// Method for creation of filter user-defined processor 
	public JavaUDProcessorFilter create(java.util.Date start_datetime,
		java.util.Date end_datetime, EpParameters func_params)
	{
		return new java_filter_proc();
	}

	// Should return a list of tick types that the event processor created by this class is expected to process simultaneously 
	public void get_expected_tick_types( StringCollection tick_types)
	{
		tick_types.add("TRD");
		tick_types.add("QTE");
		return;
	}

	// Constructor of creator object. Parameters for UDF (if required) should be set here.
	/*public java_filter()
	{
	}*/
}