//################################################################
//
//      java_data_source_udf.java
//
// This example illustrates generic UDF, which is used as source data.
// Generates the stream of 10 ticks with a one numeric value "COUNT" 
// whose value for each tick is equal increased from 1 to 10:
//
//################################################################

import com.omd.jomd.*;

//================================================================
// To implement a UDF in Java, a class derived from a Java
// UDF creator base class should be defined
//================================================================

public class java_data_source_udf extends JavaUDProcessorGenericCreator
{
	//================================================================
	// The UDF itself is defined as a static inner class inside the creator.
	// It derives from a UDF base class .
	//================================================================

	public static class data_source_udep extends JavaUDProcessorGeneric 
	{
		int counter = 0;

		//Constructor
		public data_source_udep(EpParameters func_params)
		{
			counter = 0;
		}

		public void describe_tick(TickDescriptor desc) 
		{
			desc.add_field("COUNT", DataType.data_type_t.TYPE_INT32);
		}
		
		// Method for processing a tick descriptor.
		public void process_tick_descriptor(TickDescriptor tick_descriptor, int source_index)
		{
		}

		// Method for processing a tick.
		// If this method returns true, output_tick will be propagated to the parent and sinks of this user-defined event processor. 
		public boolean process_event(Tick input_tick, Tick output_tick, java.util.Date timestamp, int source_index)
		{
			return true;
		}

		public boolean done(Tick output_tick, java.util.Date timestamp) 
		{
			return false;
		}

		public void propagate_additional_event(Tick output_tick, java.util.Date timestamp) 
		{
			++counter;
			output_tick.set_value("COUNT", counter);
			if(counter < 10)
			{
				set_num_additional_events_to_output(1);
			}
		}

		public void set_symbol_name(String symbol_name, java.util.Date symbol_datetime, int source_index) 
		{
			set_num_additional_events_to_output(1);
		}

		public void process_error(int error_code, String error_msg, int source_index) 
		{
			throw new RuntimeException("Error in java_data_source_udf UDF: " + error_msg);
		}
		
		public boolean is_data_source()
		{
			return true;
		}
	}
	
	// Method for creation of generic user-defined processor 
	// Receive parameters and creates an UDF object.
	public JavaUDProcessorGeneric create(java.util.Date start_datetime,
		java.util.Date end_datetime, EpParameters func_params)
	{
		return new data_source_udep(func_params);
	}

	// If true, tick_describe method of created event processors specifies fields that must be appended
	// to the fields of their input ticks to form an output tick.
	public boolean appends_new_fields()
	{
		return false;
	}

	// Constructor of creator object. Parameters for UDF (if required) should be set here.
	public java_data_source_udf()
	{
		EpParameterDescriptions c = new EpParameterDescriptions();
		super.set_params(c);
	}
}
