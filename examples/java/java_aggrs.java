//################################################################
//
//      java_aggrs.java
//
// This example illustrates aggregation UDF.
// Calculate VWAP and VOLUME using all built-in bucket aggregation parameters
// (e.g., BUCKET_INTERVAL, etc.)
//              
//################################################################

import com.omd.jomd.*;

//================================================================
// To implement a UDF in Java, a class derived from a Java
// UDF creator base class should be defined
//================================================================

public class java_aggrs extends JavaUDProcessorForAggrsCreator
{
	//================================================================
	// The UDF itself is defined as a static inner class inside the creator.
	// It derives from a UDF base class .
	//================================================================

	public static class java_aggrs_proc extends JavaUDProcessorForAggrs 
	{
		private int volume;
		private double turnover;

		//Constructor
		public java_aggrs_proc()
		{
			reset();
		}

		// This method which is called before any ticks have been submitted to an aggregation time bucket. 
		public void reset()
		{
			volume = 0;
			turnover = 0;
		}

		// Method that must be implemented to report the structure of the tick output by this user-defined event processor.
		// In this case is empty, no changes in tick descriptor.
		public void describe_tick(TickDescriptor desc) 
		{
			desc.add_field("vwap", DataType.data_type_t.TYPE_DOUBLE);
			desc.add_field("volume", DataType.data_type_t.TYPE_INT32);
		}

		// Method for processing a tick descriptor.
		public void process_tick_descriptor(TickDescriptor tick_descriptor, int source_index)
		{
		}

		// Method for processing a tick.
		// If this method returns true, output_tick will be propagated to the parent and sinks of this user-defined event processor. 
		public void process_event(Tick input_tick, java.util.Date timestamp, int source_index) 
		{
			double price=input_tick.get_double("PRICE");
			int size=input_tick.get_int("SIZE");
			volume+=size;
			turnover+=price*size;
		}

		public void finalize_calculations(Tick output_tick, java.util.Date timestamp)
		{
			double myvwap = turnover/volume;
			output_tick.set_value(0, myvwap);
			output_tick.set_value(1, volume);
		}

		public void process_error(int error_code, String error_msg, int source_index) 
		{
			throw new RuntimeException("Error in java_aggrs UDF: " + error_msg);
		}

		public boolean done(Tick output_tick) 
		{
			return false;
		}
	}
	
	// Method for creation of generic user-defined processor 
	// Receive parameters and creates an UDF object.
	public JavaUDProcessorForAggrs create(java.util.Date start_datetime,
		java.util.Date end_datetime, EpParameters func_params)
	{
		return new java_aggrs_proc();
	}

	// If true, describe method of created event processors specifies fields that must be appended
	// to the fields of their input ticks to form an output tick.
	public boolean appends_new_fields()
	{
		return true;
	}

	// Constructor of creator object. Parameters for UDF (if required) should be set here.
	public java_aggrs()
	{
	}
}