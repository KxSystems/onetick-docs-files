using System;
using System.IO;
using System.Runtime.InteropServices;
using System.Threading;
using System.Collections;

using omd.onetick;

// This example demonstrates the general use cases of RTAdapter base class.
// The classes derived from RTAdapter class should call the base class members
//  to record normalized data.
// Consult C# API documentation for description of specific functions.
// Specificaly, client code should handle synchronization issues 
//  that arise from asynchronous execution of run() function
//  and calls of add_symbol()/remove_symbol() functions.
public class RTAdapterExample : RTAdapter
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

	private ArrayList symbols_to_subscribe = new ArrayList();
	private ArrayList symbols_to_unsubscribe = new ArrayList();
	private Object addSymbolLock = new Object();
	private Object removeSymbolLock = new Object();

	private Hashtable subscribed_symbols = new Hashtable();
	
	public RTAdapterExample() {
		// This will trigger automatic submission of heartbeat messages  every second.
		this.enable_auto_heartbeat_generation();
	}
	
	public override bool supports_multiple_instances() {
		return true;
	}
	
	public override bool supports_subscription_closure() {
		return true;
	}
	
	public override void add_symbol(String symbol, String subscription_string, long closure_id) {
		try {
			// Synchronizes modifications and read operations to symbols_to_subscribe.
			Monitor.Enter(this.addSymbolLock);

			// Here we usually would need to subscribe for new symbols.
			// It is recommended not to subscribe and wait for the response in callback method
			//  rather to cache subscription requests and process them later from run() function.
			this.symbols_to_subscribe.Add( new SymbolClosurePair_t(symbol, subscription_string, closure_id));
		} finally {
			Monitor.Exit(this.addSymbolLock);
        }
	}
	
	public override void remove_symbol(String symbol, String subscription_string) {
		try {
			// Synchronizes modifications and read operations to symbols_to_unsubscribe.
			Monitor.Enter(this.removeSymbolLock);
			
			// Here we usually would need to unsubscribe from subscribed symbols.
			// It is recommended not to process unsubscription and wait for the response in callback method
			//  rather to cache the requests and process them later from run() function.
			this.symbols_to_unsubscribe.Add( new SymbolClosurePair_t(symbol, subscription_string, 0));
		} finally {
			Monitor.Exit(this.removeSymbolLock);
        }
	}

	public override void run()
	{
		// This is the feed handled method which will be started in a separate thread
		//  when 'start()' method of the adapter is invoked.
		// Note that in case of CEP, the start() will be invoked from the OneTick library.

		try
		{
			ArrayList temp;

			// To ensure a graceful exit of the adapter 'adapter_exit_requested()' flag shall be
			// checked in a loop and unless it is false, the function shall return.
			while (false == adapter_exit_requested())
			{
				// Subscribing to new symbols.
				{
					temp = null;
					
					// Making copy of symbols_to_subscribe.
					try {
						// Synchronizes modifications and read operations to symbols_to_subscribe.
						Monitor.Enter(this.addSymbolLock);
						if (this.symbols_to_subscribe.Count > 0)
						{
							temp = new ArrayList(this.symbols_to_subscribe);
							this.symbols_to_subscribe.Clear();
						}
					} finally {
						Monitor.Exit(this.addSymbolLock);
					}

					if(null != temp)
					{
						foreach( SymbolClosurePair_t dataElement in temp ) {
							// In this example, instead of subscribing to symbols we will store subscribed symbols
							//  in subscribed_symbols and later we will submit ticks for these symbols.
							this.subscribed_symbols.Add(dataElement.symbol, new PerSymbolData(dataElement.symbol, dataElement.closure_id));
						}
					}
				}

				// Unsubscribing from old symbols.
				{
					temp = null;

					// Making copy of symbols_to_unsubscribe.
					try {
						// Synchronizes modifications and read operations to symbols_to_unsubscribe.
						Monitor.Enter(this.removeSymbolLock);
						if (this.symbols_to_unsubscribe.Count > 0)
						{
							temp = new ArrayList(this.symbols_to_unsubscribe);
							this.symbols_to_unsubscribe.Clear();
						}
					} finally {
						Monitor.Exit(this.removeSymbolLock);
					}
					
					if (null != temp)
					{
						foreach (SymbolClosurePair_t dataElement in temp) {
							// In this example, instead of unsubscribing from symbols we will remove symbols
							//  from subscribed_symbols so that we don't submit ticks for these symbols later.
							PerSymbolData cached_entry = (PerSymbolData) this.subscribed_symbols[dataElement.symbol];
							this.subscribed_symbols.Remove(dataElement.symbol);

							// The adapter shall take case of the lifetime of FidValueMsg returned by create_fidval_msg() method.
							// destroy_fidval_msg() should be called for those.
							if(cached_entry != null && cached_entry.tick_cache != null) {
								this.destroy_fidval_msg(cached_entry.tick_cache);
							}
						}
					}
				}

				// Submit ticks.
				// Generally client application will get ticks from FEED and submit them to OneTick.
				// In this example we will generate ticks for symbols from subscribed_symbols and submit them.
				{
					DateTime epoch = new DateTime(1970, 1, 1, 0, 0, 0);
					TimeSpan span = TimeSpan.Zero;;
					timeval_t now = null;
						foreach( PerSymbolData symbol_data in subscribed_symbols.Values ) {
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
							span = DateTime.UtcNow.Subtract(epoch);
							now = new timeval_t( (int) span.TotalSeconds, span.Milliseconds*1000);
							symbol_data.tick_cache.begin_record(FidValueDumpWriter.record_type_t.RECORD_IMAGE, now, symbol_data.symbol, symbol_data.symbol.Length);	
							symbol_data.tick_cache.end_record();

							this.submit_message(symbol_data.tick_cache, symbol_data.closure_id);
						}

						span = DateTime.UtcNow.Subtract(epoch);
						now = new timeval_t( (int) span.TotalSeconds, span.Milliseconds*1000);

						// Setting some values for tick message.
						// FidValueMsg::begin_record() resets message's internal cache.
						symbol_data.tick_cache.begin_record(FidValueDumpWriter.record_type_t.RECORD_UPDATE, now, symbol_data.symbol, symbol_data.symbol.Length);	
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
				Thread.Sleep(200);
			}
		}
		catch(Exception ex)
		{
			System.Console.WriteLine(ex.ToString());

			// The fatal errors shall be processed by the following method.
			// Note, that 'process_fatal_error()' can be used also from 3rd pary callbacks, in which case
			//  'adapter_exit_requested()' will return true!
			this.process_fatal_error(ex.ToString());
		}
	}
}
