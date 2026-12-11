//################################################################
//
//      java_tick_set.java
//
// This example illustrates accessing tick sets
//              
//################################################################

import com.omd.jomd.*;

public class java_tick_set extends JavaUDProcessorGenericCreator
{
	//================================================================
	// The UDF itself is defined as a static inner class inside the creator.
	// It derives from a UDF base class .
	//================================================================

	public static class java_tick_setproc extends JavaUDProcessorGeneric 
	{
		private String tick_set_name;

		//Constructor
		public java_tick_setproc(String name)
		{
			tick_set_name=name;
		}


		// Method that must be implemented to report the structure of the tick output by this user-defined event processor.
		// In this case is empty, no changes in tick descriptor.
		public void describe_tick(TickDescriptor desc)
		{
		}

		// Method for processing a tick descriptor.
		public void process_tick_descriptor(TickDescriptor tick_descriptor, int source_index)
		{
			UDStateVariableTable table=get_state_variable_table();
			UDTickSet tick_set=table.get_tick_set(tick_set_name);
			tick_set.process_tick_descriptor(tick_descriptor);
		}

		// Method for processing a tick.
		// If this method returns true, output_tick will be propagated to the parent and sinks of this user-defined event processor. 
		public boolean process_event(Tick input_tick, Tick output_tick, java.util.Date timestamp, int source_index) 
		{
			String field_name=new String("SEQ_NUM");
			UDStateVariableTable table=get_state_variable_table();
			UDTickSet tick_set=table.get_tick_set(tick_set_name);
			//Add the tick into the set
			tick_set.add_tick(timestamp,input_tick);

			TickSetTick tick_set_tick;
			bool_result_t result=new bool_result_t(false);
			tick_set_tick=tick_set.get_tick(input_tick,result);
			long val=tick_set_tick.get_int64(field_name);
			tick_set_tick.set_value(field_name,val+1);
			return true;
		}

		public void process_error(int error_code, String error_msg, int source_index) 
		{
			throw new RuntimeException("Error in java_tick_set UDF: " + error_msg);
		}

		public boolean done(Tick output_tick)
		{
			return false;
		}
	}

	// Method for creation of generic user-defined processor 
	// Receive parameters and creates an UDF object.
	public JavaUDProcessorGeneric create(java.util.Date start_datetime,
		java.util.Date end_datetime, EpParameters func_params)
	{
		String tick_set_name=new String();

		for (int i = 0; i < func_params.size(); ++i)
		{
			EpParameter param = func_params.get(i);
			if (param.get_name().equals("TICK_SET"))
			{
				String value = param.get_value();
				tick_set_name=value;
				break;
			}
		}
		if (tick_set_name.length()==0)
		{
			throw new RuntimeException("TICK_SET is a mandatory parameter");
		}
		return new java_tick_setproc(tick_set_name);
	}
	// If true, tick_describe method of created event processors specifies fields that must be appended
	// to the fields of their input ticks to form an output tick.
	public boolean appends_new_fields()
	{
		return true;
	}

	// Indicates the need for STATE_VARIABLES parameter, to explicitly list the state variables used
	public boolean needs_state_variables()
	{
		return true;
	}

	// Constructor of creator object. Parameters for UDF (if required) should be set here.
	public java_tick_set()
	{
		EpParameterDescriptions c = new EpParameterDescriptions();
		c.add(new EpParameterDescription("TICK_SET", "", "State variable name corresponding to a tick set"));
		super.set_params(c);
	}
}
