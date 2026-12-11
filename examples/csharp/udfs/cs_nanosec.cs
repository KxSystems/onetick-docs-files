//################################################################
//
//      cs_nanosec.cs
//
// This example illustrates generic UDF.
// Adds to the stream of quote ticks a numeric attribute named "NANO"
// whose value for each tick is equal to:
// NANO = nanosecond part of original TIMESTAMP of input tick
//              
//################################################################

using System;

using omd.onetick;
//================================================================
// To implement a UDF in C#, a class derived from a CS
// UDF creator base class should be defined
//================================================================

public class cs_nanosec : CSUDProcessorGenericCreator
{
	//================================================================
	// The UDF itself is defined as a static inner class inside the creator.
	// It derives from a UDF base class .
	//================================================================
	public class cs_nanosec_proc: CSUDProcessorGeneric 
	{
		//Constructor
		public cs_nanosec_proc()
		{
		}

		// Method that must be implemented to report the structure of the tick output by this user-defined event processor.
		// In this case is empty, no changes in tick descriptor.
        public override void describe_tick(TickDescriptor desc) 
		{
//			desc.add_field("NANO", DataType.data_type_t.TYPE_TIME_NSEC64);
			desc.add_field("NANO", DataType.data_type_t.TYPE_INT32);
		}

		// Method for processing a tick descriptor.
        public override void process_tick_descriptor(TickDescriptor tick_descriptor, int source_index)
		{
		}

		// Method for processing a tick.
		// If this method returns true, output_tick will be propagated to the parent and sinks of this user-defined event processor. 
        public override bool process_event(Tick input_tick, Tick output_tick, omd.onetick.timeval_t timestamp, int source_index) 
		{
			long nano = timestamp.psecs()/1000 + timestamp.usecs()*1000;
//			Console.WriteLine(nano + ":" + timestamp.secs() + ":" + timestamp.usecs() + ":" + timestamp.psecs());

			output_tick.set_value("NANO", nano);
			return true;
		}

        public override void process_error(int error_code, String error_msg, int source_index) 
		{
			throw new Exception("Error in cs_nanosec UDF: " + error_msg);
		}

        public override bool done(Tick output_tick) 
		{
			return false;
		}
	}
	
	// Method for creation of generic user-defined processor 
	// Receive parameters and creates an UDF object.
    public override CSUDProcessorGeneric create(omd.onetick.timeval_t start_datetime, omd.onetick.timeval_t end_datetime, EpParameters func_params)
	{
		return new cs_nanosec_proc();
	}

	// If true, tick_describe method of created event processors specifies fields that must be appended
	// to the fields of their input ticks to form an output tick.
    public override bool appends_new_fields()
	{
		return true;
	}

	// Constructor of creator object. Parameters for UDF (if required) should be set here.
	public cs_nanosec()
	{
	}
}