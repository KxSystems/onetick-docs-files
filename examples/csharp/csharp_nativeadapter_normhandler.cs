using omd.onetick;

public class csharp_nativeadapter_normhandler : CEPAdapterCreator
{
	public override AdapterBase create_adapter(CEPAdapterCreationParams parameters) {
		// parameters - argument carries all FEED options, which can be used for 
		//  extra configurations.

		// Returning the instance of the adapter.
		// Note that 'start()' method will be called from the library.
		return new NativeAdapterExample();
	}
}
