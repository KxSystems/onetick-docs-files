//################################################################
//
//      cs_mid.cs
//
// This example illustrates generic UDF.
// Adds to the stream of quote ticks a numeric attribute named "MID" 
// whose value for each tick is equal to:
// 1. MID = (BID_PRICE+ASK+PRICE)/2 if parameter use_size_weight = 0
// 2. MID = (BID_PRICE*BID_SIZE + ASK_PRICE*ASK_SIZE)/(BID_SIZE+ASK_SIZE) if parameter use_size_weight = 1
//              
//################################################################

using System;

using omd.onetick;
//================================================================
// To implement a UDF in C#, a class derived from a CS
// UDF creator base class should be defined
//================================================================

public class cs_mid : CSUDProcessorGenericCreator
{
	//================================================================
	// The UDF itself is defined as a static inner class inside the creator.
	// It derives from a UDF base class .
	//================================================================
	public class cs_midproc: CSUDProcessorGeneric 
	{
		private bool size_weight = false;

		//Constructor
		public cs_midproc(bool s)
		{
			size_weight = s;
		}

		// Method that must be implemented to report the structure of the tick output by this user-defined event processor.
		// In this case is empty, no changes in tick descriptor.
        public override void describe_tick(TickDescriptor desc) 
		{
			desc.add_field("mid", DataType.data_type_t.TYPE_DOUBLE);
		}

		// Method for processing a tick descriptor.
        public override void process_tick_descriptor(TickDescriptor tick_descriptor, int source_index)
		{
		}

		// Method for processing a tick.
		// If this method returns true, output_tick will be propagated to the parent and sinks of this user-defined event processor. 
        public override bool process_event(Tick input_tick, Tick output_tick, System.DateTime timestamp, int source_index) 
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

        public override void process_error(int error_code, String error_msg, int source_index) 
		{
			throw new Exception("Error in cs_mid UDF: " + error_msg);
		}

        public override bool done(Tick output_tick) 
		{
			return false;
		}
	}
	
	// Method for creation of generic user-defined processor 
	// Receive parameters and creates an UDF object.
    public override CSUDProcessorGeneric create(System.DateTime start_datetime, System.DateTime end_datetime, EpParameters func_params)
	{
		bool use_sizes = false;

		for (int i = 0; i < func_params.size(); ++i)
		{
			EpParameter param = func_params.get(i);
			if (param.get_name().Equals("use_size_weight"))
			{
				String value = param.get_value();
				try
				{
					int intvalue = Convert.ToInt32(value);
					use_sizes = (intvalue != 0);
				}
				catch (FormatException nfe)
				{
					throw new Exception("Error in cs_mid UDF: use_size_weight argument should take an integer 0/1 argument", nfe);
				}
				break;
			}
		}
		return new cs_midproc(use_sizes);
	}
	// If true, tick_describe method of created event processors specifies fields that must be appended
	// to the fields of their input ticks to form an output tick.
    public override bool appends_new_fields()
	{
		return true;
	}

	// Constructor of creator object. Parameters for UDF (if required) should be set here.
	public cs_mid()
	{
		EpParameterDescriptions c = new EpParameterDescriptions();
		c.Add(new EpParameterDescription("use_size_weight", "0", "use sizes in calculating mid"));
        base.set_params(c);
	}
}