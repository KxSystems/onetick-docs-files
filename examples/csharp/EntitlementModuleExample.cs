using System;
using System.Collections.Generic;
using System.IO;
using omd.onetick;

/*
 *   This example implements a simple entitlements module to demonstrate 
 *   OneTick Entitlements API C# implementation. With this API, one can develop custom entitlement module  
 *   that could connect to any 3rd party entitlement system and/or use it's own entitlement logic.
 *   The code using this API must be built as a shared library. 
 *   The shared library name must be prefixed with csharp_ and suffixed with _entitlements.
 *   If entitlements are to be checked the queries must be executed through a tick_server.
 *   Entitlements checks are bypassed in stand-alone mode.
 *   The tick_server will load the shared library and call methods from library as needed.
*/


// The name of this class must be the same as the name of the shared library. This class must be in global namespace.
public class csharp_entitlements : OneTickEntitlementModuleCreator
{
    // Each implementation of csharp_Custom_entitlements must have a method create_entitlement_module 
    public override OneTickEntitlementModule create_entitlement_module(NameValuePairs name_value_pairs)
    {
        return new omd.onetick.examples.EntitlementModuleExample(name_value_pairs);
    }
}


namespace omd.onetick.examples
{
    class CustomEntitlementSession : EntitlementQuerySession
	{
        public List<Tuple<EntitlementResult, string>> delayed_enitlement_results = new List<Tuple<EntitlementResult, string>>();
        // Constructor
        public CustomEntitlementSession()
            : base()
        {
            if(true == EntitlementModuleExample.enable_log)
                Logger.log(Logger.severity_t.INFO_MSG, String.Format("The method {1}::{0} was called", System.Reflection.MethodBase.GetCurrentMethod().Name, this.GetType().FullName));
        }

        ~CustomEntitlementSession()
        {
            if(true == EntitlementModuleExample.enable_log)
                Logger.log(Logger.severity_t.INFO_MSG, String.Format("The method {1}::{0} was called", System.Reflection.MethodBase.GetCurrentMethod().Name, this.GetType().FullName));
        }
    }

    class EntitlementModuleExample : OneTickEntitlementModule
    {
        public static bool supports_multi_symbol_checks_flag;
        public static bool enable_log;

        // Constructor
        public EntitlementModuleExample(NameValuePairs name_value_pairs)
            : base(name_value_pairs)
        {
            supports_multi_symbol_checks_flag = false;
            enable_log = false;
            int num_name_value_pairs = name_value_pairs.size();
            for (int i = 0; i < num_name_value_pairs; ++i)
            {
                var name_value_pair = name_value_pairs.get_name_value_pair(i);
                if (name_value_pair.get_name() == "DO_MULTI_SYMBOL_CHECKS")
                    supports_multi_symbol_checks_flag = String.Equals(name_value_pair.get_value(), "true", StringComparison.OrdinalIgnoreCase);
                else if (name_value_pair.get_name() == "ENABLE_LOG")
                    enable_log = String.Equals(name_value_pair.get_value(), "true", StringComparison.OrdinalIgnoreCase);
            }
        }

        // Main startup routine, invoked by tick_server right after loading the entitlement plugin  
        public override void start()
        {
            if(true == enable_log)
            {
                Logger.log(Logger.severity_t.INFO_MSG, String.Format("The method {1}::{0} was called", System.Reflection.MethodBase.GetCurrentMethod().Name, this.GetType().FullName));
                Logger.log(Logger.severity_t.INFO_MSG, String.Format("DO_MULTI_SYMBOL_CHECKS={0} ENABLE_LOG={1}", supports_multi_symbol_checks_flag, enable_log));
            }
        }

        // Мethod to destroy entitlement module object. 
        // Unlike the c ++ API, implementation is not required here unless it is needed to clean up resources allocated in this class.
        public override void destroy()
        {
            if (true == enable_log)
                Logger.log(Logger.severity_t.INFO_MSG, String.Format("The method {1}::{0} was called", System.Reflection.MethodBase.GetCurrentMethod().Name, this.GetType().FullName));
        }

        // Мethod to create and return query session object.
        // Implementation of this method is required.   
        public override EntitlementQuerySession create_query_session()
        {
            if (true == enable_log)
                Logger.log(Logger.severity_t.INFO_MSG, String.Format("The method {1}::{0} was called", System.Reflection.MethodBase.GetCurrentMethod().Name, this.GetType().FullName));
            return new CustomEntitlementSession();
        }

        // Мethod to destroy query session object. 
        // This method is called at the end of a query.
        // Unlike the c ++ API, implementation is not required here unless it is needed to clean up resources allocated in this class.
        public override void destroy_query_session(EntitlementQuerySession query_session)
        {
            CustomEntitlementSession custom_session = (query_session as CustomEntitlementSession);
            if (true == enable_log)
                Logger.log(Logger.severity_t.INFO_MSG, String.Format("The method {1}::{0} was called", System.Reflection.MethodBase.GetCurrentMethod().Name, this.GetType().FullName));
            custom_session.delayed_enitlement_results.Clear();
        }

        // Return true if this entitlement module is more efficient in processing
        // multiple symbols simultaneously than on by one 
        // and if it implements methods create_query_session, schedule_delayed_permission_check, 
        // execute_scheduled_checks, and destroy_query_session
        public override bool supports_multi_symbol_checks()
        {
            return supports_multi_symbol_checks_flag;
        }

        // Check whether a symbol is permissioned to be queried
        // username - userid of the user which issued the query
        // user_roles - array of names of groups to which the user belongs 
        // symbol_name - symbol name
        // dbname - database of queried symbol
        // tick_type - tick type of queried symbol 
        // start_time_sec - start time of a query in seconds since Jan 1, 1970
        // end_time_sec - end time of a query in seconds since Jan 1, 1970
        // cur_time_sec - time of the entitlement check in seconds since Jan 1, 1970
        // client_address - IP address of the host from which the query was issued
        // query_session - if not NULL, it is a session created using create_query_session method for tracking all symbol requests within a given query
        // query_properties - properties of the query 
        // entitlement_result - result of this entitlement check.
        //It is IMPORTANT to note that changing the value of parameter entitlement_result can lead to undefined behavior.
        //For correct behavior, you should only call the appropriate methods of this argument as shown below.
        public override void permissioned_for_symbol(string username, StringCollection user_roles, string symbol_name, string dbname, string tick_type, long start_time_sec, long end_time_sec, long cur_time_sec, string client_address, EntitlementQuerySession query_session, QueryProperties query_properties, EntitlementResult entitlement_result)
        {
            if (symbol_name[0] == 'A' || symbol_name[0] == 'M')
            {
                entitlement_result.set_entitled_flag(true);
            }
            else
            {
                entitlement_result.set_entitled_flag(false);
                entitlement_result.set_failure_reason("symbol does not start with letter A or M");
            }

            if (true == enable_log)
                Logger.log(Logger.severity_t.INFO_MSG, String.Format("The method {1}::{0} was called for symbol {2}, the result is {3}", System.Reflection.MethodBase.GetCurrentMethod().Name, this.GetType().FullName, symbol_name, entitlement_result.get_entitled_flag()));
        }

        // Schedule delayed check of whether a symbol is permissioned to be queried.
        // This method must be implemented if method supports_multi_symbol_checks returns true.
        // username - userid of the user which issued the query
        // user_roles - array of names of groups to which the user belongs 
        // symbol_name - symbol name
        // dbname - database of queried symbol
        // tick_type - tick type of queried symbol 
        // start_time_sec - start time of a query in seconds since Jan 1, 1970
        // end_time_sec - end time of a query in seconds since Jan 1, 1970
        // cur_time_sec - time of the entitlement check in seconds since Jan 1, 1970
        // client_address - IP address of the host from which the query was issued
        // query_session - a session created using create_query_session method for tracking all symbol requests within a given query
        // query_properties - properties of the query 
        // entitlement_result - the implementation of this method must create and save this object as shown below for later use in the execute_scheduled_checks method.
        public override void schedule_delayed_permission_check(string username, StringCollection user_roles, string symbol_name, string dbname, string tick_type, long start_time_sec, long end_time_sec, long cur_time_sec, string client_address, EntitlementQuerySession query_session, QueryProperties query_properties, EntitlementResult entitlement_result)
        {
            if (true == enable_log)
                Logger.log(Logger.severity_t.INFO_MSG, String.Format("The method {1}::{0} was called for symbol {2}", System.Reflection.MethodBase.GetCurrentMethod().Name, this.GetType().FullName, symbol_name));

            CustomEntitlementSession custm_query_session = (query_session as CustomEntitlementSession);

            custm_query_session.delayed_enitlement_results.Add(new Tuple<EntitlementResult, string>(entitlement_result, symbol_name));
        }

        // Check permissions of symbols that were scheduled for delayed check, using method schedule_delayed_permission_check.
        // This method must be implemented if method supports_multi_symbol_checks returns true.
        public override void execute_scheduled_checks(EntitlementQuerySession query_session)
        {
            if (true == enable_log)
                Logger.log(Logger.severity_t.INFO_MSG, String.Format("The method {1}::{0} was called", System.Reflection.MethodBase.GetCurrentMethod().Name, this.GetType().FullName));

            CustomEntitlementSession custm_query_session = (query_session as CustomEntitlementSession);

            foreach (var res in custm_query_session.delayed_enitlement_results)
            {
                bool permissioned_flag;

                if (res.Item2.Length > 0 && ('A' == res.Item2[0] || 'M' == res.Item2[0]))
                {
                    permissioned_flag = true;
                }
                else
                {
                    permissioned_flag = false;
                    res.Item1.set_failure_reason("symbol does not start with letter A or M");
                }

                res.Item1.set_entitled_flag(permissioned_flag);

                if (true == enable_log)
                    Logger.log(Logger.severity_t.INFO_MSG, String.Format("\tScheduled checking for the symbol {0} is completed, the result is {1}", res.Item2, permissioned_flag));
            }
        }
    }
}
