//################################################################
//
//      UDEPMyVwap.cs
//
// this UDEP will output 3 ticks for every Nth tick
//              
//################################################################

using System;
using omd.onetick;

public class UDEPMyVwap : CSUDProcessorForAggrsCreator
{
    public override CSUDProcessorForAggrs create(System.DateTime start_datetime, System.DateTime end_datetime, EpParameters func_params)
    {
        return new UDEPMyVwap_proc(func_params);
    }

    public class UDEPMyVwap_proc : CSUDProcessorForAggrs
    {
        class tick_struct_t
        {
            public double myvwap = 0.0;
            public int volume = 0;
            public tick_struct_t()
            {
                myvwap = 0;
                volume = 0;
            }
        }

        tick_struct_t tick_struct = new tick_struct_t();
        int volume = 0;
        double turnover = 0.0;

        public UDEPMyVwap_proc(EpParameters func_params)
        {
        }

        public override void describe_tick(TickDescriptor desc)
        {
            desc.add_field("MYVWAP", DataType.data_type_t.TYPE_DOUBLE);
            desc.add_field("VOLUME", DataType.data_type_t.TYPE_INT32);
        }

        public override void process_event(Tick input_tick, System.DateTime timestamp, int source_index)
        {
            double price = input_tick.get_double("PRICE");
            int size = input_tick.get_int("SIZE");
            volume += size;
            turnover += price * size;
        }

        public override void age_out_tick(Tick tick, System.DateTime timestamp, int source_index)
        {
            double price = tick.get_double("PRICE");
            int size = tick.get_int("SIZE");
            volume -= size;
            turnover -= price * size;
        }

        public override void process_tick_descriptor(TickDescriptor tick_descriptor, int source_index)
        {
        }

        public override void finalize_calculations(Tick output_tick, System.DateTime timestamp)
        {
            if (volume == 0)
            {
                tick_struct.myvwap = 0;
            }
            else
            {
                tick_struct.myvwap = turnover / volume;
            }
            tick_struct.volume = volume;
            output_tick.set_value(0, tick_struct.myvwap);
            output_tick.set_value(1, tick_struct.volume);
        }

        public override void reset()
        {
            turnover = 0;
            volume = 0;
        }
    }
}
