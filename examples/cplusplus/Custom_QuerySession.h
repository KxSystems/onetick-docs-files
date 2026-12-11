#ifndef CUSTOM_QUERY_SESSION_H
#define CUSTOM_QUERY_SESSION_H

#include "client_lib/onetick.h"

class CustomEntitlementQuerySession : public omd::EntitlementQuerySession
{

	public:

	CustomEntitlementQuerySession(); 
	~CustomEntitlementQuerySession();
};

#endif // CUSTOM_QUERY_SESSION_H
