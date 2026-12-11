//################################################################
//
//      UDEPEachNthRow.cs
//
// this UDEP will output 3 ticks for every Nth tick
//              
//################################################################

using System;

using omd.onetick;


public class UDEPEachNthRow : CSUDProcessorGenericCreator
{
    public UDEPEachNthRow()
    {
        EpParameterDescriptions c = new EpParameterDescriptions();
        c.Add(new EpParameterDescription("Each Nth tick", "1", "Propagate each Nth tick"));
        c.Add(new EpParameterDescription("RENAME_FIELDS", "", "renaming output fields in the format: old_name1=new_name1,old_name2=new_name2,..."));
        base.set_params(c);
    }

    public override CSUDProcessorGeneric create(System.DateTime start_datetime, System.DateTime end_datetime, EpParameters func_params)
    {
        return new UDEPEachNthRow_proc(func_params);
    }

    public override bool appends_new_fields()
    {
        return true;
    }

    public class UDEPEachNthRow_proc : CSUDProcessorGeneric
    {
        class tick_struct_t
        {
            public double double_value = 0.0;
            public String string_value = "";
            public double price = 0.0;

            public tick_struct_t()
            {
                double_value = 300.00;
                price = 0;
                string_value = "AAAA";
            }
        }

        tick_struct_t tick_struct = new tick_struct_t();
        int each_N = 0;
        int counter = 0;

        public UDEPEachNthRow_proc(EpParameters func_params)
        {
            each_N = 1;
            counter = 0;
            for (int i = 0; i < func_params.size(); ++i)
            {
                EpParameter param = func_params.get(i);
                if (param.get_name().Equals("Each Nth tick"))
                {
                    String value = param.get_value();
                    try
                    {
                        int intvalue = Convert.ToInt32(value);
                        each_N = (intvalue == 0) ? 1 : intvalue;
                    }
                    catch (FormatException nfe)
                    {
                        throw new Exception("Error in UDEPEachNthRow UDF: \"Each Nth tick\" argument should take a double argument", nfe);
                    }
                    break;
                }
            }
        }

        public override void describe_tick(TickDescriptor desc)
        {
            desc.add_field("DOUBLE_VALUE", DataType.data_type_t.TYPE_DOUBLE);
            desc.add_string_field("STRING_VALUE", 4);
            desc.add_field("PRICE", DataType.data_type_t.TYPE_DOUBLE);
        }

        public override bool process_event(Tick input_tick, Tick output_tick, System.DateTime timestamp, int source_index)
        {
            tick_struct.double_value -= 0.01;
            output_tick.set_value(0, tick_struct.double_value);
            output_tick.set_value(1, tick_struct.string_value);
            output_tick.set_value("PRICE", tick_struct.price);
            tick_struct.price = tick_struct.double_value;

            counter += 1;
            bool propagate_flag = (counter % each_N == 0);
            if (propagate_flag == true)
            {
                this.set_num_additional_events_to_output(2);
            }
            return propagate_flag;
        }


        public override void propagate_additional_event(Tick output_tick, System.DateTime timestamp)
        {
            tick_struct.double_value = 20;
            output_tick.set_value(0, tick_struct.double_value);
            output_tick.set_value(1, tick_struct.string_value);
            output_tick.set_value("PRICE", tick_struct.price);
        }

        public override bool done(Tick output_tick)
        {
            return false;
        }

        public override void process_tick_descriptor(TickDescriptor tick_descriptor, int source_index)
        {
        }
    }
}
	