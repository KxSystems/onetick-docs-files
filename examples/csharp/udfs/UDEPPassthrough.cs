//################################################################
//
//      UDEPPassthrough.cs
//
// this UDEP will act as a simple Passthrough
//              
//################################################################

using System;
using omd.onetick;

public class UDEPPassthrough : CSUDProcessorGenericCreator
{
    public override CSUDProcessorGeneric create(System.DateTime start_datetime, System.DateTime end_datetime, EpParameters func_params)
    {
        return new UDEPPassthrough_proc();
    }

    public override bool appends_new_fields()
    {
        return true;
    }

    public class UDEPPassthrough_proc : CSUDProcessorGeneric
    {
        public override void describe_tick(TickDescriptor desc)
        {
        }

        public override bool process_event(Tick input_tick, Tick output_tick, System.DateTime timestamp, int source_index)
        {
            return true;
        }
        public override void process_tick_descriptor(TickDescriptor tick_descriptor, int source_index)
        {
        }
    }
}
