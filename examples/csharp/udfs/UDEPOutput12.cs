//################################################################
//
//      UDEPOutput12.cs
//
// this UDEP outputs value 12.0 in the end of each aggregation 
// bucket interval. After all buckets, it outputs 5 ticks 
// with value 11.0. The latter is demonstrate seldom needed 
// capability of aggregation UDFs to output ticks after 
// all buckets have been processed
//              
//################################################################
using System;
using omd.onetick;


public class UDEPOutput12 : CSUDProcessorForAggrsCreator
{
    public override CSUDProcessorForAggrs create(System.DateTime start_datetime, System.DateTime end_datetime, EpParameters func_params)
    {
        return new UDEPOutput12_proc();
    }

    public class UDEPOutput12_proc : CSUDProcessorForAggrs
    {
        public override void describe_tick(TickDescriptor desc)
        {
            desc.add_field("RESULT", DataType.data_type_t.TYPE_INT32);
        }

        public override void process_event(Tick input_tick, System.DateTime timestamp, int source_index)
        {
        }

        public override void finalize_calculations(Tick output_tick, System.DateTime timestamp)
        {
            output_tick.set_value("RESULT", 12.00);
        }

        public override void process_tick_descriptor(TickDescriptor tick_descriptor, int source_index)
        {
        }

        public override void reset()
        {
        }

        public override void done()
        {
            this.set_num_additional_events_to_output(5);
        }

        public override void propagate_additional_event(Tick output_tick, System.DateTime timestamp)
        {
            output_tick.set_value("RESULT", 11.00);
        }
    }
}
