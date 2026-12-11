/**
 * Writes a thousand of fake ticks into a native raw file. Tick timestamps are set within an hour before the execution time.
 */

import com.omd.jomd.*;
import java.util.*;

public class TickDumpWriterExample
{
    private static String global_dbname=null;
    private static String global_mount_name=null;
    private static String global_location="PRIMARY";
    private static String global_context_name="DEFAULT";
	
	public static OneTickLib lib = null;

    public static void main(String argv[])
    {
        try
        {
            parseOptions(argv);
            mainFunc(global_context_name,global_dbname,global_mount_name,global_location);
        }
        catch (Exception exception)
        {
            System.err.println("Exception was thrown: "+exception+ "\n");
			exception.printStackTrace(System.out);
            System.exit(-1);
            
        }
        System.exit(0);
    }
    static void parseOptions(String argv[])
    {
        for (int i=0; i < argv.length;++i)
        {
            if (argv[i].equals("-db")==true)    
            {
                ++i;
                if (i >= argv.length)
                {
                    usage();
                    throw new RuntimeException("Invalid parameters: -db was not specified");
                }
                global_dbname=argv[i];
            }
            else if (argv[i].equals("-mount")==true)   
            {
                ++i;
                if (i >= argv.length)
                {
                    usage();
                    throw new RuntimeException("Invalid parameters: -mount was not specified");
                }
                global_mount_name=argv[i];
            }
            else if (argv[i].equals("-location")==true) 
            {
                ++i;
                if (i >= argv.length)
                {
                    usage();
                    throw new RuntimeException("Invalid parameters: -location was not specified");
                }
                global_location=argv[i];
            }
            else if (argv[i].equals("-context")==true)  
            {
                ++i;
                if (i >= argv.length)
                {
                    usage();
                    throw new RuntimeException("Invalid parameters: -context was not specified");
                }
                global_context_name=argv[i];
            }
        }
        if (global_dbname==null)
        {
            usage();
            throw new RuntimeException("Invalid parameters: -db was not specified");
        }
        if (global_mount_name==null)
        {
            usage();
            throw new RuntimeException("Invalid parameters: -mount was not specified");
        }

    }

    static void usage()
    {
        System.err.println("usage: TickDumpWriterExample -db <database name> -mount <mount_name> -location <location> -context <context_name> \n");
    }
    static Date convert_YYYYMMDDhhmmss_to_time(long YYYYMMDDhhmmss)
    {
        int year=(int)(YYYYMMDDhhmmss/10000*1000000);
        int month=(int) (YYYYMMDDhhmmss/10000*10000%100);
        int mday=(int)(YYYYMMDDhhmmss/10000*100%100);
        int hour=(int)(YYYYMMDDhhmmss/10000%100);
        int minute=(int)(YYYYMMDDhhmmss/100%100);
        int second=(int)(YYYYMMDDhhmmss%100);

        GregorianCalendar calendar=new GregorianCalendar();
        calendar.set(Calendar.HOUR,hour);
        calendar.set(Calendar.MINUTE,minute);
        calendar.set(Calendar.SECOND,second);
        calendar.set(Calendar.MONTH,month-1);
        calendar.set(Calendar.YEAR,year);
        calendar.set(Calendar.DAY_OF_MONTH,mday);
        return calendar.getTime();
    }

    static void mainFunc(String context_name,String dbname,String mount_name,String location)
    {
        lib = new OneTickLib(null);
        Logger.log(Logger.severity_t.INFO_MSG, "Starting tick dump writer...");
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

        TickDumpWriter tick_dump_writer = new TickDumpWriter(context_name,dbname,location,mount_name);

        // Set the frequency of automatic flushing to 1 sec.
        // By default, automatic flushing is disabled. Calling method flush() explicitely is prefered,
        // because automatic flushing introduces synchronization, and is therefore more CPU-intensive. 
        tick_dump_writer.set_auto_flush_interval(1000);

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

        TickDumpWriterTickDescriptorHandle tick_descriptor_handle1=tick_dump_writer.submit_tick_descriptor(tick_descriptor1);

        DynamicTick trd_tick1=new DynamicTick(tick_descriptor_handle1);

        TickDescriptor tick_descriptor2=new TickDescriptor("trd_struct2",track_changes_flag);

        current_index=0;
        tick_descriptor2.add_field("PRICE",DataType.data_type_t.TYPE_DOUBLE);
        int trd_price2_index=current_index++;
        tick_descriptor2.add_field("SIZE",DataType.data_type_t.TYPE_INT32);
        int trd_size2_index=current_index++;
        tick_descriptor2.add_field("IRGCOND",DataType.data_type_t.TYPE_INT16);
        int trd_irg_cond2_index=current_index;

        TickDumpWriterTickDescriptorHandle tick_descriptor_handle2=tick_dump_writer.submit_tick_descriptor(tick_descriptor2);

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

        TickDumpWriterTickDescriptorHandle tick_descriptor_handle3=tick_dump_writer.submit_tick_descriptor(tick_descriptor3);
        DynamicTick qte_tick=new DynamicTick(tick_descriptor_handle3);

        int num_ticks=3600*7;

        Date cur_time = new Date(System.currentTimeMillis() - num_ticks*1000);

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

            tick_dump_writer.submit_tick("IBM.N-TRD",tick_descriptor_handle1,cur_time,trd_tick1);

//set field values in qte_tick
            qte_tick.set_value(qte_ask_price_index,qte_ask_price1);
            qte_tick.set_value(qte_bid_price_index,qte_bid_price1);
            qte_tick.set_value(qte_ask_size_index,qte_ask_size1);
            qte_tick.set_value(qte_bid_size_index,qte_bid_size1);

            tick_dump_writer.submit_tick("IBM.N-QTE",tick_descriptor_handle3,cur_time,qte_tick);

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
            tick_dump_writer.submit_tick("A.N-TRD",tick_descriptor_handle2,cur_time,trd_tick2);


//set field values in qte_tick
            qte_tick.set_value(qte_ask_price_index,qte_ask_price2);
            qte_tick.set_value(qte_bid_price_index,qte_bid_price2);
            qte_tick.set_value(qte_ask_size_index,qte_ask_size2);
            qte_tick.set_value(qte_bid_size_index,qte_bid_size2);
            tick_dump_writer.submit_tick("A.N-QTE",tick_descriptor_handle3,cur_time,qte_tick);
    
            cur_time.setTime(cur_time.getTime()+1000); //add one second
            tick_dump_writer.flush();  // flush for every _generated_ second
        }
        trd_seq_num1=1; 
        trd_price1=89.95;

//set field values in trd_tick1
        trd_tick1.set_value(trd_price1_index,trd_price1);
        trd_tick1.set_value(trd_seq_num1_index,(int)trd_seq_num1);

        tick_dump_writer.submit_correction("IBM.N-TRD",tick_descriptor_handle1,cur_time,trd_tick1,CorrectionType.correction_type_t.CORRECT);
        tick_dump_writer.flush();

        tick_dump_writer.delete();  // ATTENTION: in asynchronous mode it's important to call delete() to actually flush ticks to disk

        Logger.log(Logger.severity_t.INFO_MSG, "Exiting tick dump writer...");
    }
}
