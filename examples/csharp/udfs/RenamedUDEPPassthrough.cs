//################################################################
//
//      RenamedUDEPPassthrough.cs
//
// this UDEP will act as a simple Passthrough, but instead of
// other UDEPs will have a user defined name "CSRenamedPassthrough"
//              
//################################################################

using System;
using omd.onetick;

public class RenamedUDEPPassthrough : CSUDProcessorGenericCreator
{
    public override CSUDProcessorGeneric create(System.DateTime start_datetime, System.DateTime end_datetime, EpParameters func_params)
    {
        return new RenamedUDEPPassthrough_proc();
    }

    public override bool appends_new_fields()
    {
        return true;
    }

    public override String get_udep_name()
    {
        return "CSRenamedPassthrough";
    }

    public class RenamedUDEPPassthrough_proc : CSUDProcessorGeneric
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
