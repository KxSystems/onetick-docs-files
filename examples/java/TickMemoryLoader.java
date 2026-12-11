

import com.omd.jomd.*;
import java.util.*;

public class TickMemoryLoader
{	
	private static String context = null;
	private static String dbname = null;
	public static OneTickLib lib = null;

	public static void main(String argv[])
	{
		try
		{
			parseOptions(argv);
			mainFunc(context, dbname);
		}
		catch (Exception exception)
		{
			System.err.println("Exception was thrown: "+exception+ "\n");
			System.exit(-1);
			
		}
		System.exit(0);
	}
	static void parseOptions(String argv[])
	{
		for (int i=0; i < argv.length;++i)
		{
			if (argv[i].equals("-context")==true)	
			{
				++i;
				if (i >= argv.length)
				{
					usage();
					throw new RuntimeException("Invalid parameters: -context was not specified");
				}
				context=argv[i];
			}
			if (argv[i].equals("-dbname")==true)	
			{
				++i;
				if (i >= argv.length)
				{
					usage();
					throw new RuntimeException("Invalid parameters: -dbname was not specified");
				}
				dbname=argv[i];
			}
		}
		if (dbname==null)
		{
			usage();
			throw new RuntimeException("Invalid parameters: -dbname was not specified");
		}
		if(context==null)
		{
			context = "DEFAULT";
		}
	}

	static void usage()
	{
		System.err.println("usage: TickMemoryLoader [-context <context>] -dbname <database name for memory-mapped files> \n");
	}

	static void mainFunc(String context, String dbname)
	{
		lib = new OneTickLib(null);
		Logger.log(Logger.severity_t.INFO_MSG, "Starting memory loader ...");
		double trd_price1=90.00;
		int trd_size1=100;
		String trd_cond_code1="AAAAAAAA";
		int trd_seq_num1=0;

		double trd_price2=25.00;
		int trd_size2=300;
		int trd_irg_cond2=10;
	
		double qte_bid_price1=89.90;
		int qte_bid_size1=1000;
		double qte_ask_price1=90.05;
		int qte_ask_size1=100;

		double qte_bid_price2=89.90;
		int qte_bid_size2=1000;
		double qte_ask_price2=90.05;
		int qte_ask_size2=100;

		MemoryLoader memory_loader = new MemoryLoader(context, dbname);

		boolean track_changes_flag=true;
		TickDescriptor tick_descriptor1= new TickDescriptor("trd_struct1",track_changes_flag);

		int current_index=0;
		tick_descriptor1.add_field("PRICE",DataType.data_type_t.TYPE_DOUBLE);
		int trd_price1_index=current_index++;
		tick_descriptor1.add_field("SIZE",DataType.data_type_t.TYPE_INT32);
		int trd_size1_index=current_index++;
		tick_descriptor1.add_string_field("COND_CODE",trd_cond_code1.length());
		int trd_cond_code1_index=current_index++;
		tick_descriptor1.add_field("SEQ_NUM",DataType.data_type_t.TYPE_UINT32,true);
		int trd_seq_num1_index=current_index;

		MemoryTickDescriptorHandle tick_descriptor_handle1=memory_loader.submit_tick_descriptor(tick_descriptor1);

		DynamicTick trd_tick1=new DynamicTick(tick_descriptor_handle1);

		TickDescriptor tick_descriptor2=new TickDescriptor("trd_struct2",track_changes_flag);

		current_index=0;
		tick_descriptor2.add_field("PRICE",DataType.data_type_t.TYPE_DOUBLE);
		int trd_price2_index=current_index++;
		tick_descriptor2.add_field("SIZE",DataType.data_type_t.TYPE_INT32);
		int trd_size2_index=current_index++;
		tick_descriptor2.add_field("IRGCOND",DataType.data_type_t.TYPE_INT16);
		int trd_irg_cond2_index=current_index;

		MemoryTickDescriptorHandle tick_descriptor_handle2=memory_loader.submit_tick_descriptor(tick_descriptor2);

		DynamicTick trd_tick2=new DynamicTick(tick_descriptor_handle2);

		track_changes_flag=false;
		TickDescriptor tick_descriptor3=new TickDescriptor("quote_struct",track_changes_flag);

		tick_descriptor3.add_field("ASK_PRICE",DataType.data_type_t.TYPE_DOUBLE);
		current_index=0;
		int qte_ask_price_index=current_index++;
		tick_descriptor3.add_field("ASK_SIZE",DataType.data_type_t.TYPE_INT32);
		int qte_ask_size_index=current_index++;
		tick_descriptor3.add_field("BID_PRICE",DataType.data_type_t.TYPE_DOUBLE);
		int qte_bid_price_index=current_index++;
		tick_descriptor3.add_field("BID_SIZE",DataType.data_type_t.TYPE_INT32);
		int qte_bid_size_index=current_index;

		MemoryTickDescriptorHandle tick_descriptor_handle3=memory_loader.submit_tick_descriptor(tick_descriptor3);
		DynamicTick qte_tick=new DynamicTick(tick_descriptor_handle3);

		int num_ticks=3600*7;

		Calendar calendar=Calendar.getInstance( TimeZone.getDefault());
		calendar.set(Calendar.HOUR,9);
		calendar.set(Calendar.MINUTE,30);
		calendar.set(Calendar.SECOND,0);
		calendar.add(Calendar.MILLISECOND, 100);
		Date cur_time = calendar.getTime();

		for (int i=0;i<num_ticks;++i)
		{
			trd_price1+=0.01;
			if (trd_price1 > 92.0)
			{
				trd_price1=90.00;
			}

			qte_bid_price1+=0.01;
			if (qte_bid_price1 >= trd_price1)
			{
				qte_bid_price1=89.90;
			}

			qte_ask_price1+=0.01;
			if (qte_ask_price1 > 92.50)
			{
				qte_ask_price1=trd_price1+0.05;
			}

			trd_size1+=10;
			if (trd_size1==400)
			{
				trd_size1=100;
			}

			qte_bid_size1+=10;
			if (qte_bid_size1 >= 3000)
			{
				qte_bid_size1=100;
			}		

			qte_ask_size1+=10;
			if (qte_ask_size1 >= 3000)
			{
				qte_ask_size1=100;
			}

			if (trd_cond_code1.charAt(0)=='A')
			{
				trd_cond_code1="BBBBBBBB";
			}
			else
			{
				trd_cond_code1="AAAAAAAA";
			}
			++trd_seq_num1;

//set field values in trd_tick1
			trd_tick1.set_value(trd_price1_index,trd_price1);
			trd_tick1.set_value(trd_size1_index,trd_size1);
			trd_tick1.set_value(trd_cond_code1_index,trd_cond_code1);
			trd_tick1.set_value(trd_seq_num1_index,(int)trd_seq_num1);

			memory_loader.submit_tick("IBM.N-TRD",tick_descriptor_handle1,cur_time,trd_tick1);

//set field values in qte_tick
			qte_tick.set_value(qte_ask_price_index,qte_ask_price1);
			qte_tick.set_value(qte_bid_price_index,qte_bid_price1);
			qte_tick.set_value(qte_ask_size_index,qte_ask_size1);
			qte_tick.set_value(qte_bid_size_index,qte_bid_size1);

			memory_loader.submit_tick("IBM.N-QTE",tick_descriptor_handle3,cur_time,qte_tick);

			trd_price2+=0.1;
			if (trd_price2 > 28.0)
			{
				trd_price2=25.00;
			}

			qte_bid_price2+=0.01;
			if (qte_bid_price2 >= trd_price2)
			{
				qte_bid_price2=24.8;
			}

			qte_ask_price2+=0.01;
			if (qte_ask_price2 > 28.2)
			{
				qte_ask_price2=trd_price2+0.2;
			}

//set field values in trd_tick2
			trd_tick2.set_value(trd_price2_index,trd_price2);
			trd_tick2.set_value(trd_size2_index,trd_size2);
			trd_tick2.set_value(trd_irg_cond2_index,trd_irg_cond2);
			memory_loader.submit_tick("A.N-TRD",tick_descriptor_handle2,cur_time,trd_tick2);


//set field values in qte_tick
			qte_tick.set_value(qte_ask_price_index,qte_ask_price2);
			qte_tick.set_value(qte_bid_price_index,qte_bid_price2);
			qte_tick.set_value(qte_ask_size_index,qte_ask_size2);
			qte_tick.set_value(qte_bid_size_index,qte_bid_size2);
			memory_loader.submit_tick("A.N-QTE",tick_descriptor_handle3,cur_time,qte_tick);

			cur_time.setTime(cur_time.getTime()+1000); //add one second
		}
		trd_seq_num1=1;	
		trd_price1=89.95;

//set field values in trd_tick1
		trd_tick1.set_value(trd_price1_index,trd_price1);
		trd_tick1.set_value(trd_seq_num1_index,(int)trd_seq_num1);

		memory_loader.submit_correction("IBM.N-TRD",tick_descriptor_handle1,cur_time,trd_tick1,CorrectionType.correction_type_t.CORRECT);
	}
}
