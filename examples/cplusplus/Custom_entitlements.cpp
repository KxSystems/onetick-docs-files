#include "client_lib/onetick.h"
#include "client_lib/OneTickLibVersionCheck.h"
#include "Custom_entitlements.h"

#ifdef WIN32
#define LL_FORMAT_STRING "I64"
#else
#define LL_FORMAT_STRING "ll"
#endif
/*
    This example implements a simple entitlements module to demonstrate 
    OneTick Entitlements API. With this API, one can develop custom entitlement module  
	that could connect to any 3rd party entitlement system and/or use it's own entitlement logic.
    The code using this API must be built as a shared library.
	If entitlements are to be checked the queries must be executed through a tick_server.
	Entitlements checks are bypassed in stand-alone mode.
    The tick_server will load the shared library and call methods from library as needed.
	
    To run this example,
    - Build this code as shared library using command specified in README.txt
    - copy the resulted Custom_entitlements.dll or (Custom_entitlements.so, depending on system) to "\bin" directiory of your OneTick destribution
        e.g. OMD\one_market_data\one_tick\bin
    - configure OneTick entitlements as described below and in "docs\Entitlements.html" document
		add the following (similar) section to server locator file (e.g. locator.server) :
		
		<ENTITLEMENTS>
			<ENTITLEMENTS_MODULE_GROUP ID=CUSTOM_ENTITLE>
				<ENTITLEMENTS_MODULE ID=CUSTOM_ENTITLE_MODULE DB_NAMES="DEMO_L1,FULL_DEMO_L1,REUTERS" TYPE="Custom" ENTITLEMENTS_LOG_FILE="C:/OMD/log/custom_entitlements_log.txt" >
				</ENTITLEMENTS_MODULE>
			</ENTITLEMENTS_MODULE_GROUP>
		</ENTITLEMENTS>
    
		This Custom_entitlements module logs entitlement checks and their outcome into the file pointed to by parameter ENTITLEMENTS_LOG_FILE 
		This particular module doesn't use any sophisticated entitlement schemes.
		It just entitles any symbols that start with letter 'A' and denies others.
		
	- run tick_server at a specific port using the context, for which the entitlements were configured (e.g. DEFAULT)
    - execute the query (remotely) throgh the tick_server. Entitlements will be automatically checked for the symbols of configured databases (databases specified in DB_NAMES). 
*/


/* ------------------------------------------------------------------------------------------------------------ */

// CustomEntitlementQuerySession implementation

/*
Implementation of CustomEntitlementQuerySession class.
This class is derived from omd::EntitlementQuerySession and is ment to implement
any specific session based functionaly one may need. In this example left unimplemented.
*/

Custom_entitlements::CustomEntitlementQuerySession::CustomEntitlementQuerySession()
{
}
		
Custom_entitlements::CustomEntitlementQuerySession::~CustomEntitlementQuerySession()
{
	entitlement_results_t::iterator entitlement_results_it=this->delayed_entitlement_results.begin();
	entitlement_results_t::iterator entitlement_results_end_it=this->delayed_entitlement_results.end();
	for (;entitlement_results_it!=entitlement_results_end_it;++entitlement_results_it)
	{
		delete (*entitlement_results_it);
	}
	
}

void Custom_entitlements::CustomEntitlementQuerySession::execute_scheduled_checks(FILE *entitlements_log_file)
{
	entitlement_results_t::iterator entitlement_results_it=this->delayed_entitlement_results.begin();
	entitlement_results_t::iterator entitlement_results_end_it=this->delayed_entitlement_results.end();
	entitlement_requests_t::const_iterator entitlement_requests_it=this->entitlement_requests.begin();
	entitlement_requests_t::const_iterator entitlement_requests_end_it=this->entitlement_requests.end();
	for (;entitlement_results_it!=entitlement_results_end_it;++entitlement_results_it,++entitlement_requests_it)
	{
		bool permissioned_flag;
		if (entitlement_requests_it->symbol_name[0]=='A')
		{
			permissioned_flag=true;
		}
		else
		{
			permissioned_flag=false;
		}
		(*entitlement_results_it)->set_entitled_flag(permissioned_flag);
		if (permissioned_flag==false)
		{	
			(*entitlement_results_it)->set_failure_reason("symbol does not start with letter A");
		}
		entitlement_request_t const &entitlement_request=*entitlement_requests_it;
		fprintf(entitlements_log_file,"%s,%s,%s,%s,%d,%" LL_FORMAT_STRING "d,%" LL_FORMAT_STRING "d\n",entitlement_request.username.c_str(),entitlement_request.symbol_name.c_str(),entitlement_request.dbname.c_str(),entitlement_request.tick_type.c_str(),permissioned_flag,entitlement_request.start_time_sec,entitlement_request.end_time_sec);
	}
	fflush(entitlements_log_file);
}

void Custom_entitlements::CustomEntitlementQuerySession::schedule_delayed_permission_check(char const *username,char const *symbol_name,char const *dbname,char const *tick_type,omd::OT_int64 start_time_sec,omd::OT_int64 end_time_sec,EntitlementResult **entitlement_result)
{
	this->entitlement_requests.push_back(entitlement_request_t(username,symbol_name,dbname,tick_type,start_time_sec,end_time_sec));
	this->delayed_entitlement_results.push_back(new omd::EntitlementModule::EntitlementResult);
	*entitlement_result=this->delayed_entitlement_results.back();
}

/* ------------------------------------------------------------------------------------------------------------ */

// Custom_entitlements implementation

/*
Implementation of the main entitlement module (Custom_entitlements).
This class implements entitlements interface defined in abstract class omd::EntitlementModule.
The main entitlements checking logic goes here. In particular the following method :

			void permissioned_for_symbol(char const *username,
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

is used to implement any custom entitlements checking logic for particular symbol. 										 
*/

// constructor
Custom_entitlements::Custom_entitlements(omd::NameValuePairs const &name_value_pairs) : 
		omd::EntitlementModule(name_value_pairs),
		entitlements_log_file(NULL),
		supports_multi_symbol_checks_flag(false)
{
	int num_name_value_pairs=name_value_pairs.size();
	for (int i=0;i<num_name_value_pairs;++i)
	{
		omd::NameValuePair const &name_value_pair=name_value_pairs.get_name_value_pair(i);
		if (strcmp(name_value_pair.get_name(),"ENTITLEMENTS_LOG_FILE")==0)
		{
			entitlements_log_filename=name_value_pair.get_value();
		}
		else if (strcmp(name_value_pair.get_name(),"DO_MULTI_SYMBOL_CHECKS")==0)
		{
			this->supports_multi_symbol_checks_flag=true;
		}
	}
	if (entitlements_log_filename.empty()==true)
	{
		std::stringstream msg;
		msg << "In Custom_entitlements module: parameter ENTITLEMENTS_LOG_FILE was not specified";
		throw std::runtime_error(msg.str());
	}
	this->entitlements_log_file=fopen(this->entitlements_log_filename.c_str(),"w+");
	if (this->entitlements_log_file==NULL)
	{
		std::stringstream msg;
		msg << "In Custom_entitlements module: error opening file ";
		msg << this->entitlements_log_filename;
		throw std::runtime_error(msg.str());
	}
	
}

// destructor
Custom_entitlements::~Custom_entitlements(void)
{
	if (this->entitlements_log_file!=NULL)
	{
		fclose(entitlements_log_file);
	}	
}

// main startup routine, invoked by tick_server right after loading the entitlement plugin  
void Custom_entitlements::start(void)
{
}

// destruction special
void Custom_entitlements::destroy(void)
{
	delete this;
}
	
// method to create and return query session object	
omd::EntitlementQuerySession * Custom_entitlements::create_query_session(void)
{
	return new CustomEntitlementQuerySession();
}
	
// method to destroy query session object 	
void Custom_entitlements::destroy_query_session(omd::EntitlementQuerySession *query_session)
{
	delete query_session;
}

// main permission checking routine	
void Custom_entitlements::permissioned_for_symbol(char const *username,int num_roles,char const **user_roles,char const *symbol_name,char const *dbname,char const *tick_type,omd::OT_int64 start_time_sec,omd::OT_int64 end_time_sec,omd::OT_int64 cur_time_sec,char const * client_address,omd::EntitlementQuerySession *query_session,omd::RequestGroup::QueryProperties const &query_properties,omd::EntitlementModule::EntitlementResult *entitlement_result) const
{
	bool permissioned_flag;
	if (symbol_name[0]=='A')
	{
		permissioned_flag=true;
	}
	else
	{
		permissioned_flag=false;
	}
	fprintf(this->entitlements_log_file,"%s,%s,%s,%s,%d,%" LL_FORMAT_STRING "d,%" LL_FORMAT_STRING "d,%s\n",username,symbol_name,dbname,tick_type,permissioned_flag,start_time_sec,end_time_sec,query_properties.get_user_defined_properties());
	fflush(this->entitlements_log_file);
	entitlement_result->set_entitled_flag(permissioned_flag);
	if (permissioned_flag==false)
	{	
		entitlement_result->set_failure_reason("symbol does not start with letter A");
	}
}

//check entitlements for all symbols at once
//this method is only used in multi-symbol entitlelemt mode

void Custom_entitlements::execute_scheduled_checks(omd::EntitlementQuerySession *query_session)
{
	CustomEntitlementQuerySession *custom_entitlement_query_session=dynamic_cast<CustomEntitlementQuerySession*>(query_session);
	custom_entitlement_query_session->execute_scheduled_checks(this->entitlements_log_file);
}

//schedule delayed entitlements check
//this method is only used in multi-symbol entitlelemt mode

void Custom_entitlements::schedule_delayed_permission_check(char const *username,int num_roles,char const **user_roles,char const *symbol_name,char const *dbname,char const *tick_type,omd::OT_int64 start_time_sec,omd::OT_int64 end_time_sec,omd::OT_int64 cur_time_sec,char const * client_address,omd::EntitlementQuerySession *query_session,omd::RequestGroup::QueryProperties const &query_properties,EntitlementResult **entitlement_result)
{
	CustomEntitlementQuerySession *custom_entitlement_query_session=dynamic_cast<CustomEntitlementQuerySession*>(query_session);
	custom_entitlement_query_session->schedule_delayed_permission_check(username,symbol_name,dbname,tick_type,start_time_sec,end_time_sec,entitlement_result);
}

// library entry point
extern "C" DLL_EXPORT omd::EntitlementModule *register_entitlement_module(omd::NameValuePairs const & name_value_pairs)
{
	ONE_TICK_LIB_VERSION_CHECK_FOR_MODULE(__FILE__);
	return new Custom_entitlements(name_value_pairs);	
}
extern "C" DLL_EXPORT int report_entitlement_module_version(void)
{
	return OMD_ENTITLEMENT_MODULE_VERSION;
}
