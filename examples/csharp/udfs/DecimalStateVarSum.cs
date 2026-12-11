//################################################################
//
//      DecimalStateVarSum.cs
//
// Illustrates an example usage of 128 bit base 10 (decimal)
// floating point type state variables. The first example
// operates on OT_decimal128 values. The second one converts
// them to the native C# decimal type System.decimal
//              
//################################################################

using System;

using omd.onetick;

public class DecimalStateVarSum : CSUDProcessorGenericCreator
{
    //================================================================
    // The UDF itself is defined as a static inner class inside the creator.
    // It derives from a UDF base class .
    //================================================================
    public class DecimalStateVarSum_proc : CSUDProcessorGeneric
    {
        private string field_name;
        private string state_var_name;
        private int field_index;

        //Constructor
        public DecimalStateVarSum_proc(string f, string s)
        {
            field_name = f;
            state_var_name = s;
        }

        public override void describe_tick(TickDescriptor desc)
        {
        }

        public override void process_tick_descriptor(TickDescriptor tick_descriptor, int source_index)
        {
            int num_fields = tick_descriptor.get_num_of_fields();
            for (int i = 0; i < num_fields; ++i)
            {
                TickField field = tick_descriptor.get_field(i);
                if (String.Compare(field.get_name(), field_name, true) == 0)
                {
                    field_index = i;
                    break;
                }
            }
            if (field_index == -1)
            {
                throw new OneTickException("Error in DecimalStateVarSum: required attribute not found in input ticks");
            }
            this.change_output_tick_descriptor(tick_descriptor);
        }

        public override bool process_event(Tick input_tick, Tick output_tick, System.DateTime timestamp, int source_index)
        {
		    OT_decimal128 field_value = input_tick.get_decimal128(field_index);
		    output_tick.set_value(field_index, field_value);

		    UDStateVariableTable table=this.get_state_variable_table();
		    UDStateVariable state_var=table.get_variable(state_var_name);
		    if (state_var.get_type() != DataType.data_type_t.TYPE_DECIMAL128)
		    {
                throw new OneTickException("Error in DecimalStateVarSum: required state variable is not of decimal type");
		    }

            OT_decimal128 state_var_value = state_var.get_decimal128();
		    if (OT_decimal_utils.is_nan(state_var_value) == true)
		    {
			    state_var_value = field_value;
		    }
		    else
		    {
                state_var_value.add_assign(field_value);
		    }
    		state_var.set_value(state_var_value);

            return true;
        }

        public override bool done(Tick output_tick)
        {
            return false;
        }
    }

    public override CSUDProcessorGeneric create(System.DateTime start_datetime, System.DateTime end_datetime, EpParameters func_params)
    {
        string field_name = "";
        string state_var_name = "";
        for (int i = 0; i < func_params.size(); ++i)
        {
            EpParameter param = func_params.get(i);
            if (param.get_name().Equals("FIELD_NAME"))
            {
                field_name = param.get_value();
            }
            else if (param.get_name().Equals("STATE_VARIABLES"))
            {
                string state_variables = param.get_value();
                string[] state_var_list = state_variables.Split(new Char[] {','});
                if (state_var_list.Length != 1)
                {
                    throw new OneTickException("Error in DecimalStateVarSum: STATE_VARIABLES must contain a single variable only");
                }
                state_var_name = state_var_list[0];
            }
        }
        if (String.Compare(field_name, "") == 0)
        {
            throw new OneTickException("Error in DecimalStateVarSum: FIELD_NAME cannot be empty");
        }
        if (String.Compare(state_var_name, "") == 0)
        {
            throw new OneTickException("Error in DecimalStateVarSum: STATE_VAR_NAME cannot be empty");
        }
        return new DecimalStateVarSum_proc(field_name, state_var_name);
    }

    public override bool appends_new_fields()
    {
        return false;
    }

    public DecimalStateVarSum()
    {
        EpParameterDescriptions c = new EpParameterDescriptions();
        c.Add(new EpParameterDescription("FIELD_NAME", "", "input field name"));
        c.Add(new EpParameterDescription("STATE_VARIABLES", "", "state variable name"));
        base.set_params(c);
    }
}
