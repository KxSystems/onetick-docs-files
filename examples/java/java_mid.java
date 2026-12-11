//################################################################
//
//      java_mid.java
//
// This example illustrates generic UDF.
// Adds to the stream of quote ticks a numeric attribute named "MID" 
// whose value for each tick is equal to:
// 1. MID = (BID_PRICE+ASK+PRICE)/2 if parameter use_size_weight = 0
// 2. MID = (BID_PRICE*BID_SIZE + ASK_PRICE*ASK_SIZE)/(BID_SIZE+ASK_SIZE) if parameter use_size_weight = 1
//              
//################################################################

import com.omd.jomd.*;

//================================================================
// To implement a UDF in Java, a class derived from a Java
// UDF creator base class should be defined
//================================================================

public class java_mid extends JavaUDProcessorGenericCreator
{
	//================================================================
	// The UDF itself is defined as a static inner class inside the creator.
	// It derives from a UDF base class .
	//================================================================

	public static class java_midproc extends JavaUDProcessorGeneric 
	{
		private boolean size_weight = false;

		//Constructor
		public java_midproc(boolean s)
		{
			size_weight = s;
		}

		// Method that must be implemented to report the structure of the tick output by this user-defined event processor.
		// In this case is empty, no changes in tick descriptor.
		public void describe_tick(TickDescriptor desc) 
		{
			desc.add_field("mid", DataType.data_type_t.TYPE_DOUBLE);
		}

		// Method for processing a tick descriptor.
		public void process_tick_descriptor(TickDescriptor tick_descriptor, int source_index)
		{
		}

		// Method for processing a tick.
		// If this method returns true, output_tick will be propagated to the parent and sinks of this user-defined event processor. 
		public boolean process_event(Tick input_tick, Tick output_tick, java.util.Date timestamp, int source_index) 
		{
			double a = input_tick.get_double("ASK_PRICE");
			double b = input_tick.get_double("BID_PRICE");

			if(size_weight)
			{
				int asize = input_tick.get_int("ASK_SIZE");
				int bsize = input_tick.get_int("BID_SIZE");

				output_tick.set_value(0, (b * bsize + a * asize) / (bsize + asize));
			}
			else
			{
				output_tick.set_value(0, (b + a) / 2);
			}

			return true;
		}

		public void process_error(int error_code, String error_msg, int source_index) 
		{
			throw new RuntimeException("Error in java_mid UDF: " + error_msg);
		}

		public boolean done(Tick output_tick) 
		{
			return false;
		}
	}
	
	// Method for creation of generic user-defined processor 
	// Receive parameters and creates an UDF object.
	public JavaUDProcessorGeneric create(java.util.Date start_datetime,
		java.util.Date end_datetime, EpParameters func_params)
	{
		boolean use_sizes = false;

		for (int i = 0; i < func_params.size(); ++i)
		{
			EpParameter param = func_params.get(i);
			if (param.get_name().equals("use_size_weight"))
			{
				String value = param.get_value();
				try
				{
					int intvalue = Integer.parseInt(value);
					use_sizes = (intvalue != 0);
				}
				catch (NumberFormatException nfe)
				{
					throw new RuntimeException("Error in java_mid UDF: use_size_weight argument should take an integer 0/1 argument");
				}
				break;
			}
		}
		return new java_midproc(use_sizes);
	}
	// If true, tick_describe method of created event processors specifies fields that must be appended
	// to the fields of their input ticks to form an output tick.
	public boolean appends_new_fields()
	{
		return true;
	}

	// Constructor of creator object. Parameters for UDF (if required) should be set here.
	public java_mid()
	{
		EpParameterDescriptions c = new EpParameterDescriptions();
		c.add(new EpParameterDescription("use_size_weight", "0", "use sizes in calculating mid"));
		super.set_params(c);
	}

}