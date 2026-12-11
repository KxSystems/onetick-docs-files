import com.omd.jomd.*;
import java.util.*;
import java.io.*;
import java.lang.Throwable;
import java.util.concurrent.locks.Lock;
import java.util.concurrent.Semaphore;

// This example demonstrates the general use cases of RTAdapter base class.
// The classes derived from RTAdapter class should call the base class members
//  to record normalized data.
// Consult C# API documentation for description of specific functions.
// Specificaly, client code should handle synchronization issues 
//  that arise from asynchronous execution of run() function
//  and calls of add_symbol()/remove_symbol() functions.
public class RTAdapterExample extends RTAdapter
{
	class PerSymbolData
	{
		public PerSymbolData(String symbol, long closure_id) {
			// The closure_id is being cached to be used when submitting the tick to the underlying engine.
			this.closure_id = closure_id;
			id = symbol;

			this.symbol = symbol;
		}
		
		public FidValueMsg tick_cache = null;
		public long closure_id = 0;

		// Data fields which are being used to update the values of successive ticks.
		public long last_open = 100;
		public double last_close = 1000.0;
		public String id;
		public String symbol;
	}
	
	class SymbolClosurePair_t {
		public String symbol;
		public String subscription_string;
		public long closure_id;
		
		public SymbolClosurePair_t(String _symbol, String _subscription_string, long _closure_id) {
			this.symbol = _symbol;
			this.subscription_string = _subscription_string;
			this.closure_id = _closure_id;
		}
	}

	private ArrayList<SymbolClosurePair_t> symbols_to_subscribe = new ArrayList<SymbolClosurePair_t>();
	private ArrayList<SymbolClosurePair_t> symbols_to_unsubscribe = new ArrayList<SymbolClosurePair_t>();
	private Semaphore addSymbolLock = new Semaphore(1, true);
	private Semaphore removeSymbolLock = new Semaphore(1, true);

	private HashMap<String, PerSymbolData> subscribed_symbols = new HashMap<String, PerSymbolData>();
	
	public RTAdapterExample() {
		try{
			// This will trigger automatic submission of heartbeat messages  every second.
			this.enable_auto_heartbeat_generation();
		}catch(java.lang.Exception ex)
		{}
	}
	
	public boolean supports_multiple_instances() {
		return true;
	}
	
	public boolean supports_subscription_closure() {
		return true;
	}
	
	public void add_symbol(String symbol, String subscription_string, long closure_id) {
		try {
			// Synchronizes modifications and read operations to symbols_to_subscribe.
			addSymbolLock.acquire();

			// Here we usually would need to subscribe for new symbols.
			// It is recommended not to subscribe and wait for the response in callback method
			//  rather to cache subscription requests and process them later from run() function.
			symbols_to_subscribe.add(new SymbolClosurePair_t(symbol, subscription_string, closure_id)); 
		} catch(java.lang.InterruptedException e){
		} finally {
			addSymbolLock.release();
		}
	}
	
	public void remove_symbol(String symbol, String subscription_string) {
		try {
			// Synchronizes modifications and read operations to symbols_to_unsubscribe.
			removeSymbolLock.acquire();

			// Here we usually would need to unsubscribe from subscribed symbols.
			// It is recommended not to process unsubscription and wait for the response in callback method
			//  rather to cache the requests and process them later from run() function.
			symbols_to_unsubscribe.add(new SymbolClosurePair_t(symbol, subscription_string, 0)); 
		} catch(java.lang.InterruptedException e){
		} finally {
			removeSymbolLock.release();
		}
	}

	public void run() throws java.lang.Exception
	{
		// This is the feed handled method which will be started in a separate thread
		//  when 'start()' method of the adapter is invoked.
		// Note that in case of CEP, the start() will be invoked from the OneTick library.

		try
		{
			System.out.println("Starting runing...");

			ArrayList<SymbolClosurePair_t> temp = new ArrayList<SymbolClosurePair_t>();

			// To ensure a graceful exit of the adapter 'adapter_exit_requested()' flag shall be
			// checked in a loop and unless it is false, the function shall return.
			while (false == adapter_exit_requested())
			{
				// Subscribing to new symbols.
				{
					temp.clear();
					
					// Making copy of symbols_to_subscribe.
					try {
						// Synchronizes modifications and read operations to symbols_to_subscribe.
						addSymbolLock.acquire();
						if (symbols_to_subscribe.size() > 0 ) {
							temp.addAll(symbols_to_subscribe);
							this.symbols_to_subscribe.clear();
						}
					} catch(java.lang.InterruptedException e){
					} finally {
						addSymbolLock.release();
					}

					Iterator i = temp.iterator();
					while(i.hasNext()) {
						SymbolClosurePair_t symbol_data = (SymbolClosurePair_t)i.next();

						// In this example, instead of subscribing to symbols we will store subscribed symbols
						//  in subscribed_symbols and later we will submit ticks for these symbols.
						this.subscribed_symbols.put(symbol_data.symbol, new PerSymbolData(symbol_data.symbol, symbol_data.closure_id));
					}
				}

				// Unsubscribing from old symbols.
				{
					temp.clear();
					
					// Making copy of symbols_to_unsubscribe.
					try {
						// Synchronizes modifications and read operations to symbols_to_unsubscribe.
						removeSymbolLock.acquire();
						if (symbols_to_unsubscribe.size() > 0 ) {
							temp.addAll(symbols_to_unsubscribe);
							symbols_to_unsubscribe.clear();
						}
					} catch(java.lang.InterruptedException e){
					} finally {
						removeSymbolLock.release();
					}

					Iterator i = temp.iterator();
					while(i.hasNext()) {
						SymbolClosurePair_t symbol_data = (SymbolClosurePair_t)i.next();

						// In this example, instead of unsubscribing from symbols we will remove symbols
						//  from subscribed_symbols so that we don't submit ticks for these symbols later.
						PerSymbolData cached_entry = subscribed_symbols.get(symbol_data.symbol);
						this.subscribed_symbols.remove(symbol_data.symbol);
						
						// The adapter shall take case of the lifetime of FidValueMsg returned by create_fidval_msg() method.
						// destroy_fidval_msg() should be called for those.
						if(cached_entry != null && cached_entry.tick_cache != null) {
							this.destroy_fidval_msg(cached_entry.tick_cache);
						}
					}
				}

				// Submit ticks.
				// Generally client application will get ticks from FEED and submit them to OneTick.
				// In this example we will generate ticks for symbols from subscribed_symbols and submit them.
				{
					Collection<PerSymbolData> values = this.subscribed_symbols.values();
					Iterator i = values.iterator();
					while(i.hasNext()) {
						PerSymbolData symbol_data = (PerSymbolData)i.next();

						// For submitting ticks we will need FidValueMsg object.
						// A single FidValueMsg can be shared per all symbols and all tick types or
						//  each symbol can have separate FidValueMsg object associated.

						// In this example, we make one per symbol.
						// Since creating FidValueMsg is an expensive operation it is advised to cache them.
						// When FidValueMsg object is no longer needed (upon unsubscription etc.) destroy_fidval_msg() should be called.
						if(symbol_data.tick_cache == null)
						{
							symbol_data.tick_cache = this.create_fidval_msg();

							// For every new symbol we need to submit RECORD_IMAGE message before submitting any data message.
							JavaTimeval now = new JavaTimeval(new Date());
							symbol_data.tick_cache.begin_record(FidValueDumpWriter.record_type_t.RECORD_IMAGE, now, symbol_data.symbol, symbol_data.symbol.length());	
							symbol_data.tick_cache.end_record();

							this.submit_message(symbol_data.tick_cache, symbol_data.closure_id);
						}

						JavaTimeval now = new JavaTimeval(new Date());

						// Setting some values for tick message.
						// FidValueMsg::begin_record() resets message's internal cache.
						symbol_data.tick_cache.begin_record(FidValueDumpWriter.record_type_t.RECORD_UPDATE, now, symbol_data.symbol, symbol_data.symbol.length());	
						symbol_data.tick_cache.add_value(10, symbol_data.last_open);
						symbol_data.tick_cache.add_value(11, symbol_data.last_close);
						symbol_data.tick_cache.add_value(12, symbol_data.id );
						symbol_data.tick_cache.end_record();

						symbol_data.last_open += 1;
						symbol_data.last_close += 0.1;
						
						// Submit tick message to the internal engine.
						this.submit_message(symbol_data.tick_cache, symbol_data.closure_id);
					}
				}

				// Sleep 200 ms between loops
				Thread.sleep(200);
			}
			
			System.out.println("Finished");
		}
		catch(Throwable t)
		{
			t.printStackTrace();

			// The fatal errors shall be processed by the following method.
			// Note, that 'process_fatal_error()' can be used also from 3rd pary callbacks, in which case
			//  'adapter_exit_requested()' will return true!
			this.process_fatal_error(t.getMessage());
		}
	}
}
