//################################################################
//
//      java_price_multiplier.java
//
// This example illustrates generic UDF.
// Pass all existing tick fields modifying only 1 field
// field PRICE is multiplied by UDF Parameter "Multiplier")
//
//################################################################

import com.omd.jomd.*;

//================================================================
// To implement a UDF in Java, a class derived from a Java
// UDF creator base class should be defined
//================================================================

public class java_price_multiplier extends JavaUDProcessorGenericCreator
{

//================================================================
// The UDF itself is defined as a static inner class inside the creator.
// It derives from a UDF base class .
//================================================================

	public static class java_price_multiplierUDF extends JavaUDProcessorGeneric
	{
		private double multiplier = 1;
		private int priceIndex = -1;

		// Constructor
		public java_price_multiplierUDF(double mp)
		{
			multiplier = mp;
			priceIndex = -1;
		}

		// Method that must be implemented to report the structure of the tick output by this user-defined event processor.
		// In this case is empty, no changes in tick descriptor.
		public void describe_tick(TickDescriptor desc)
		{
		}

		// Method for processing a tick.
		// If this method returns true, output_tick will be propagated to the parent and sinks of this user-defined event processor.
		public boolean process_event(Tick input_tick, Tick output_tick, java.util.Date timestamp, int source_index)
		{
			output_tick.copy_values(input_tick);
			double price = input_tick.get_double(priceIndex) * multiplier;
			output_tick.set_value("PRICE", price);
			output_tick.set_value(priceIndex, price);
			return true;
		}

		// Method for processing a tick descriptor.
		public void process_tick_descriptor(TickDescriptor tick_descriptor, int source_index)
		{
			int num_fields=tick_descriptor.get_num_of_fields();
			for (int i=0; i<num_fields; ++i)
			{
				TickField field=tick_descriptor.get_field(i);
				if ( field.get_name().equals("PRICE") )
				{
					priceIndex=i;
					break;
				}
			}
			if (priceIndex==-1)
			{
				throw new RuntimeException("Error in java_price_multiplier :PRICE attribute not found in input ticks");
			}
			// We need to call this function in order to be able to call set value.
			// UDF's tick descriptor is empty initially, it gets appended to input fields.
			// but if we want to change the fields, we need them be in our schema.
			change_output_tick_descriptor(tick_descriptor);
		}

		public void process_error(int error_code, String error_msg, int source_index)
		{
			throw new RuntimeException("Error in java_price_multiplier:" + error_msg);
		}

		public boolean done(Tick output_tick)
		{
			return false;
		}
	}

	// Receive parameters and creates an UDF object.
	public JavaUDProcessorGeneric create(java.util.Date start_datetime,
		java.util.Date end_datetime, EpParameters func_params)
	{
		double mp = 1;

		for (int i = 0; i < func_params.size(); ++i)
		{
			EpParameter param = func_params.get(i);
			if (param.get_name().equals("multiplier"))
			{
				String value = param.get_value();
				try
				{
					mp = Double.parseDouble(value);
				}
				catch (NumberFormatException nfe)
				{
					throw new RuntimeException("multiplier parameter should be number");
				}
				break;
			}
		}
		return new java_price_multiplierUDF(mp);
	}

	// If true, tick_describe method of created event processors specifies fields that must be appended
	// to the fields of their input ticks to form an output tick.
	public boolean appends_new_fields()
	{
		return false;
	}

	// Constructor of creator object. Parameters for UDF (if required) should be set here.
	public java_price_multiplier()
	{
		EpParameterDescriptions c = new EpParameterDescriptions();
		c.add(new EpParameterDescription("multiplier", "1", ""));
		super.set_params(c);
	}
}