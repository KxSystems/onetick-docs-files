#include "client_lib/onetick.h"
#include "RTAdapterExample.h"

class RTAdapterCreator : public omd::CEPAdapterCreator {
	virtual omd::AdapterBase * create_adapter( const omd::CEPAdapterCreationParams &params) const {
		// params - argument carries all FEED options, which can be used for 
		//  extra configurations.
		RTAdapterExample* adapter = new RTAdapterExample();

		// Returning the instance of the adapter.
		// Note that 'start()' method will be called from the library.
		return adapter;
	}

	virtual void destroy () {
		// Destroy the instance fot he Creator.
		delete this;
	}
};

// This method will be called from OneTick library.
// It should call add_cep_creator() on CEPAdapterFactory to register a feed type and a CEPAdapterCreator for it.
extern "C" _OMD_USER_DLL_ENTRY_POINT void register_cep_adapters(omd::CEPAdapterFactory *cep_adapter_factory) {
	cep_adapter_factory->add_cep_creator("rtadapter_normhandler", new RTAdapterCreator());
}
