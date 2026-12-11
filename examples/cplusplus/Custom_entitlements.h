#ifndef CUSTOM_ENTITLEMENTS_H
#define CUSTOM_ENTITLEMENTS_H

#include <float.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sys/stat.h>
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <fstream>
#include <iostream>
#include <sstream>

#ifdef _WIN32
#define DLL_EXPORT __declspec(dllexport)
#else
#define DLL_EXPORT
#endif //_WIN32

class Custom_entitlements: public omd::EntitlementModule
{

	class CustomEntitlementQuerySession : public omd::EntitlementQuerySession
	{
		typedef std::list<omd::EntitlementModule::EntitlementResult *> entitlement_results_t;

		struct entitlement_request_t
		{
			std::string username;
			std::string symbol_name;
			std::string dbname;
			std::string tick_type;
			omd::OT_int64 start_time_sec;
			omd::OT_int64 end_time_sec;	

			entitlement_request_t(char const *username,char const *symbol_name,char const *dbname,char const *tick_type,omd::OT_int64 start_time_sec,omd::OT_int64 end_time_sec):username(username),symbol_name(symbol_name),dbname(dbname),tick_type(tick_type),start_time_sec(start_time_sec),end_time_sec(end_time_sec)
			{
			}
		};
		typedef std::list<entitlement_request_t> entitlement_requests_t;

		entitlement_results_t delayed_entitlement_results;
		entitlement_requests_t entitlement_requests;

		public:

		void execute_scheduled_checks(FILE *entitlements_log_file);
		void schedule_delayed_permission_check(char const *username,char const *symbol_name,char const *dbname,char const *tick_type,omd::OT_int64 start_time_sec,omd::OT_int64 end_time_sec,EntitlementResult **entitlement_result);

		CustomEntitlementQuerySession(); 
		~CustomEntitlementQuerySession();
	};


	std::string entitlements_log_filename;
	FILE *entitlements_log_file;
	bool supports_multi_symbol_checks_flag;
	
	public:
	
	Custom_entitlements(omd::NameValuePairs const &name_value_pairs);
	virtual ~Custom_entitlements(void);
	virtual void start(void);
	virtual void destroy(void);
	virtual omd::EntitlementQuerySession * create_query_session(void);
	virtual void destroy_query_session(omd::EntitlementQuerySession *query_session);

	virtual bool supports_multi_symbol_checks(void) const
	{	
		return this->supports_multi_symbol_checks_flag;
	}
	virtual void execute_scheduled_checks(omd::EntitlementQuerySession *query_session);

	virtual void schedule_delayed_permission_check(char const *username,int num_roles,char const **user_roles,char const *symbol_name,char const *dbname,char const *tick_type,omd::OT_int64 start_time_sec,omd::OT_int64 end_time_sec,omd::OT_int64 cur_time_sec,char const * client_address,omd::EntitlementQuerySession *query_session,omd::RequestGroup::QueryProperties const &query_properties,EntitlementResult **entitlement_result);

	virtual void permissioned_for_symbol(char const *username,
										 int num_roles,
										 char const **user_roles,
										 char const *symbol_name,
										 char const *dbname,
										 char const *tick_type,
										 omd::OT_int64 start_time_sec,
										 omd::OT_int64 end_time_sec,
										 omd::OT_int64 cur_time_sec,
										 char const * client_address,
										 omd::EntitlementQuerySession *query_session,
										 omd::RequestGroup::QueryProperties const &query_properties,
										 omd::EntitlementModule::EntitlementResult *entitlement_result) const;
};

#endif // CUSTOM_ENTITLEMENTS_H
