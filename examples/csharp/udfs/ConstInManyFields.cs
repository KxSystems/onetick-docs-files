//################################################################
//
//      OMDConstInManyFields.cs
//
// this UDEP outputs value 12.0 in the end of each 
// aggregation bucket intreval.
//              
//################################################################

using System;

using omd.onetick;
//================================================================
// To implement a UDF in C#, a class derived from a CS
// UDF creator base class should be defined
//================================================================

class ConstInManyFields : CSUDProcessorForAggrsCreator
{
 	// Method for creation of generic user-defined processor 
	// Receive parameters and creates an UDF object.
    public override CSUDProcessorForAggrs create(System.DateTime start_datetime, System.DateTime end_datetime, EpParameters func_params)
	{
		return new ConstInManyFields_proc(func_params);
	}

    // This UDEP outputs value 12.0 in the end of each aggregation bucket intereval.
    public class ConstInManyFields_proc: CSUDProcessorForAggrs
    {
        public ConstInManyFields_proc(EpParameters func_params)
        {
        }

        public override void describe_tick(TickDescriptor desc) 
		{
			desc.add_field("RESULT", DataType.data_type_t.TYPE_DOUBLE);
			desc.add_field("RESULT1", DataType.data_type_t.TYPE_DOUBLE);
			desc.add_field("RESULT2", DataType.data_type_t.TYPE_DOUBLE);
			desc.add_field("RESULT3", DataType.data_type_t.TYPE_DOUBLE);
		}
        
        public override void process_tick_descriptor(TickDescriptor tick_descriptor, int source_index)
		{
		}

        public override void process_event(Tick input_tick, System.DateTime timestamp, int source_index) 
		{
        }

        public override void finalize_calculations(Tick output_tick, System.DateTime timestamp)
        {
            output_tick.set_value("RESULT", 12);
            output_tick.set_value("RESULT1", 12.0);
            output_tick.set_value("RESULT2", 12.0);
            output_tick.set_value("RESULT3", 12.0);
        }

        public override void reset()
        {
        }
    }
}

