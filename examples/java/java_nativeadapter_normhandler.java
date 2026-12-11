import com.omd.jomd.*;

public class java_nativeadapter_normhandler extends CEPAdapterCreator
{
	public AdapterBase create_adapter(CEPAdapterCreationParams params) throws java.lang.Exception {
		// params - argument carries all FEED options, which can be used for 
		//  extra configurations.

		// Returning the instance of the adapter.
		// Note that 'start()' method will be called from the library.
		return new NativeAdapterExample();
	}
}
