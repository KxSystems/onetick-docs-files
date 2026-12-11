using System;
using omd.onetick;

public class UDEPOBSnapshot : CSUDProcessorForOBAggrsCreator
{
    public UDEPOBSnapshot()
    {
        EpParameterDescriptions c = new EpParameterDescriptions();
        c.Add(new EpParameterDescription("IS_RUNNING_AGGR", "false", ""));
        c.Add(new EpParameterDescription("GROUP_BY", "", ""));
        c.Add(new EpParameterDescription("SHOW_FULL_DETAIL", "false", ""));
        base.set_params(c);
    }

    public override CSUDProcessorForOBAggrs create(timeval_t start_datetime, timeval_t end_datetime, EpParameters func_params)
    {
        return new UDEPOBSnapshot_proc(func_params);
    }

    public bool detailed_book_needed()
    {
        return false;
    }

    public class UDEPOBSnapshot_proc : CSUDProcessorForOBAggrs
    {
        private SellBookIterator sell_book_it, sell_book_it_end;
		private BuyBookIterator buy_book_it, buy_book_it_end;
		private int level_field_id;
		private int update_time_field_id;
		private short book_level;
		private bool current_book_side;
		private double last_price;

        public UDEPOBSnapshot_proc(EpParameters func_params)
        {
            reset();
        }

        public override void describe_tick(TickDescriptor desc)
        {
            desc.add_field("PRICE", DataType.data_type_t.TYPE_DOUBLE);
            desc.add_field("SIZE", DataType.data_type_t.TYPE_INT64);
            desc.add_field("UPDATE_DATETIME", DataType.data_type_t.TYPE_TIME_NSEC64);
            desc.add_field("LAST_REPORTED_SIZE", DataType.data_type_t.TYPE_INT64);
            desc.add_field("LEVEL", DataType.data_type_t.TYPE_INT16);
            desc.add_field("SIDE", DataType.data_type_t.TYPE_INT8);
        }

        public override void process_tick_descriptor(TickDescriptor tick_descriptor, int source_index)
        {
			bool is_aggregated_book_flag = is_aggregated_book();
			if (is_aggregated_book_flag == false)
			{
				bool dont_compress_flag=true;
				int num_fields = tick_descriptor.get_num_of_fields();

				tick_descriptor.add_field("LEVEL", DataType.data_type_t.TYPE_INT16, dont_compress_flag);
				level_field_id=num_fields;
				tick_descriptor.add_field("UPDATE_TIME", DataType.data_type_t.TYPE_TIME_NSEC64, dont_compress_flag);
				update_time_field_id = num_fields + 1;

				change_output_tick_descriptor(tick_descriptor);
			}
        }

        public override void propagate_additional_event(Tick output_tick, timeval_t timestamp)
		{
			if (current_book_side == true)
			{
				if (last_price != sell_book_it.get_price())
				{
					++book_level;
					last_price = sell_book_it.get_price();
				}
				propagate_book_entry(output_tick,is_aggregated_book(),current_book_side,sell_book_it);
				sell_book_it.next();
				if (sell_book_it.eq(sell_book_it_end))
				{
					current_book_side = false;
					book_level = 0;
				}
			}
			else
			{
				if (last_price != buy_book_it.get_price())
				{
					++book_level;
					last_price = buy_book_it.get_price();
				}
				propagate_book_entry(output_tick,is_aggregated_book(),current_book_side,buy_book_it);
				buy_book_it.next();
			}
		}

        public override void finalize_calculations(Tick output_tick, timeval_t timestamp)
        {
			sell_book_it = get_sell_iterator_begin();
			sell_book_it_end = get_sell_iterator_end();
			buy_book_it = get_buy_iterator_begin();
			buy_book_it_end = get_buy_iterator_end();

			last_price = 0.0;
			book_level = 0;

            timeval_t timestamp_tmp = timestamp;
			if (sell_book_it.neq(sell_book_it_end))
			{
				current_book_side = true;
				propagate_additional_event(output_tick, timestamp_tmp);
				set_num_additional_events_to_output(get_num_levels(true) - 1 + get_num_levels(false));
			}
			else
			{
				current_book_side = false;
				if (buy_book_it.neq(buy_book_it_end))
				{
					propagate_additional_event(output_tick, timestamp_tmp);
					set_num_additional_events_to_output(get_num_levels(false)-1);
				}
				else
				{
					do_not_propagate_current_output_tick();
				}
			}
        }

        void propagate_book_entry(Tick output_tick, bool is_aggregated_book_flag, bool buy_sell_flag, SellBookIterator it)
		{
			if (is_aggregated_book_flag==true)
			{
				output_tick.set_value(0,it.get_price());
				output_tick.set_value(1,it.get_aggregated_info().get_size());
				output_tick.set_nsectime(2,it.get_aggregated_info().get_update_datetime_nsec());
				output_tick.set_value(3,it.get_aggregated_info().get_last_reported_size());
				output_tick.set_value(4,book_level);
				if(buy_sell_flag == true)
				{
					output_tick.set_value(5, 1);
				}
				else
				{
					output_tick.set_value(5, 0);
				}
			}
			else
			{
				Tick tick=it.get_tick();
				output_tick.copy_values(tick);
				// for non aggregated books we have added 2 fields
				output_tick.set_value(level_field_id,book_level);
				output_tick.set_nsectime(update_time_field_id,it.get_aggregated_info().get_update_datetime_nsec());
			}
		}

        void propagate_book_entry(Tick output_tick, bool is_aggregated_book_flag, bool buy_sell_flag, BuyBookIterator it)
		{
			if (is_aggregated_book_flag==true)
			{
				output_tick.set_value(0,it.get_price());
				output_tick.set_value(1,it.get_aggregated_info().get_size());
				output_tick.set_nsectime(2,it.get_aggregated_info().get_update_datetime_nsec());
				output_tick.set_value(3,it.get_aggregated_info().get_last_reported_size());
				output_tick.set_value(4,book_level);
				if(buy_sell_flag == true)
				{
					output_tick.set_value(5, 1);
				}
				else
				{
					output_tick.set_value(5, 0);
				}
			}
			else
			{
				Tick tick=it.get_tick();
				output_tick.copy_values(tick);
				// for non aggregated books we have added 2 fields
				output_tick.set_value(level_field_id,book_level);
				output_tick.set_nsectime(update_time_field_id,it.get_aggregated_info().get_update_datetime_nsec());
			}
		}

        public override void reset()
        {
            book_level = 0;
        }
    }
}
