//################################################################
//
//      UDEPTrdGTMidFilter.cs
//
// This filter outputs trades that are greater than 
// the latest mid quote.
//              
//################################################################

using System;
using omd.onetick;

public class UDEPTrdGTMidFilter : CSUDProcessorFilterCreator
{
    public override CSUDProcessorFilter create(System.DateTime start_datetime, System.DateTime end_datetime, EpParameters func_params)
    {
        return new UDEPTrdGTMidFilter_proc();
    }

    public override void get_expected_tick_types(StringCollection tick_types)
    {
        tick_types.Add("TRD");
        tick_types.Add("QTE");
    }

    public class UDEPTrdGTMidFilter_proc : CSUDProcessorFilter
    {
        int trd_index = 0;
        int quote_index = 0;
        int ask_price_index = 0;
        int bid_price_index = 0;
        int price_index = 0;
        double current_mid_price = 0.0;

        public UDEPTrdGTMidFilter_proc()
        {
            trd_index = 0;
            quote_index = 1;
            ask_price_index = -1;
            bid_price_index = -1;
            price_index = -1;
            current_mid_price = -1.0;
        }

        public override void process_tick_descriptor(TickDescriptor tick_descriptor, int source_index)
        {
            int num_fields = tick_descriptor.get_num_of_fields();
            for (int i = 0; i < num_fields; ++i)
            {
                TickField field = tick_descriptor.get_field(i);
                if (field.get_name() == "ASK_PRICE")
                {
                    ask_price_index = i;
                }
                else if (field.get_name() == "BID_PRICE")
                {
                    bid_price_index = i;
                }
                else if (field.get_name() == "PRICE")
                {
                    price_index = i;
                }
            }
        }
        public override bool should_propagate_ticks(int source_index)
        {
            return source_index == trd_index;
        }

        public override bool tick_matches(Tick input_tick, System.DateTime timestamp, int source_index)
        {
            if (source_index == trd_index)
            {
                double price = input_tick.get_double(price_index);
                if (price <= current_mid_price)
                {
                    return false;
                }
                else
                {
                    return true;
                }
            }
            else if (source_index == quote_index)
            {
                double ask_price = input_tick.get_double(ask_price_index);
                double bid_price = input_tick.get_double(bid_price_index);
                current_mid_price = (ask_price + bid_price) / 2;
                return false;
            }
            return false;
        }

        public override void set_source_order_for_source_name(String source_name, int source_order)
        {
            if (source_name.Equals("TRD"))
            {
                trd_index = source_order;
            }
            else if (source_name.Equals("QTE"))
            {
                quote_index = source_order;
            }
        }
    }
}