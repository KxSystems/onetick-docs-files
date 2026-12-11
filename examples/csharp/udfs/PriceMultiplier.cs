//################################################################
//
//      OMDPriceMultiplier.cs
//
// this UDEP will output the tick that is identical to the 
// input tick, except price field will be modified.
//              
//################################################################

using System;

using omd.onetick;
//================================================================
// To implement a UDF in C#, a class derived from a CS
// UDF creator base class should be defined
//================================================================


class PriceMultiplier : CSUDProcessorGenericCreator
{
    // Constructor of creator object. Parameters for UDF (if required) should be set here.
    public PriceMultiplier()
    {
        EpParameterDescriptions c = new EpParameterDescriptions();
        c.Add(new EpParameterDescription("Multiplier", "2", "price multiplier"));
        base.set_params(c);
    }

    // Method for creation of generic user-defined processor 
    // Receive parameters and creates an UDF object.
    public override CSUDProcessorGeneric create(System.DateTime start_datetime, System.DateTime end_datetime, EpParameters func_params)
    {
        return new PriceMultiplier_proc(func_params);
    }

    public override bool appends_new_fields()
    {
        return false;
    }

    public class PriceMultiplier_proc : CSUDProcessorGeneric
    {
        private double multiplier = 1;
        private int price_index = -1;

        public PriceMultiplier_proc(EpParameters func_params)
        {
            for (int i = 0; i < func_params.size(); ++i)
            {
                EpParameter param = func_params.get(i);
                if (param.get_name().Equals("Multiplier"))
                {
                    String value = param.get_value();
                    try
                    {
                        double dvalue = Convert.ToDouble(value);
                        multiplier = (dvalue == 0) ? 1 : dvalue;
                    }
                    catch (FormatException nfe)
                    {
                        throw new Exception("Error in PriceMultiplier UDF: Multiplier argument should take a double argument", nfe);
                    }
                    break;
                }
            }
        }

        public override void describe_tick(TickDescriptor desc)
        {
        }

        // If this method returns true, output_tick will be propagated to the parent and sinks of this user-defined event processor. 
        public override bool process_event(Tick input_tick, Tick output_tick, System.DateTime timestamp, int source_index)
        {
            output_tick.copy_values(input_tick);
            double price = input_tick.get_double(price_index);
            output_tick.set_value(price_index, price * multiplier);
            return true;
        }

        public override void process_tick_descriptor(TickDescriptor tick_descriptor, int source_index)
        {
            int num_fields = tick_descriptor.get_num_of_fields();
            for (int i = 0; i < num_fields; ++i)
            {
                TickField field = tick_descriptor.get_field(i);
                if (String.Compare(field.get_name(), "PRICE", true) == 0)
                {
                    price_index = i;
                    break;
                }
            }
            if (price_index == -1)
            {
                throw new OneTickException("Error in PriceMultiplier: PRICE attribute not found in input ticks");
            }
            this.change_output_tick_descriptor(tick_descriptor);
        }
    }
}