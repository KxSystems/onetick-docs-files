'''
This script contains whole implementation of the example described in docs/Administration_Monitoring/am_host_manager_aws_example.html.
Don't try to run this script without reading the document.
'''
import onetick.core
import datetime
from time import sleep
from argparse import ArgumentParser, SUPPRESS

class MyInfoCallback (onetick.core.PythonOutputCallback):
	symbol = None
	label = None
	ex_symbol_data = None
	
	def __init__(self):
		onetick.core.PythonOutputCallback.__init__(self)
	
	def replicate(self):
		cb = MyInfoCallback()
		cb.symbol = self.symbol
		cb.label = self.label
		cb.ex_symbol_data = self.ex_symbol_data
		return cb.__disown__()
	
	def process_callback_label(self, callback_label):
		self.label = callback_label
	
	def process_symbol_name(self, symbol_name):
		self.symbol = symbol_name
	
	def process_symbol_parameters(self, symbol_params):
		self.ex_symbol_data = onetick.core.SymbolSpec.extract_closure_ptr(symbol_params)
		
	def process_tick_descriptor(self, tick_descriptor):
		pass
		
	def process_event_nanos(self, tick, time):
		print("Processing tick: nano_time:" + str(time), " " + str(self.label) + " " + str(self.symbol))

def run_query(context):
	conn = onetick.core.Connection()
	conn.connect(context)
	sec = onetick.core.YYYYMMDDhhmmss_to_gmt_seconds(20060601080000, "EST5EDT")
	startTime = datetime.datetime.utcfromtimestamp(sec).replace(microsecond=0)
	endTime = startTime + datetime.timedelta(hours=1)
	chainquery = onetick.core.ChainQueryGroup()
	chainquery.set_symbol_names( ["FULL_DEMO_L1::A"] );
	chainquery.set_chain_queries( ["PASSTHROUGH,MERGE;TRD"] );
	chainquery.set_start_time(startTime);
	chainquery.set_end_time(endTime);
	cb = MyInfoCallback()
	onetick.core.RequestGroup.process_chain_queries(chainquery, cb, conn);

if __name__ == '__main__':
	parser = ArgumentParser()
	parser.add_argument("--context", dest="context", help="Context to operate in.", default="")
	parser.add_argument("--pem_file_path", dest="pem_file_path", help="The path of the private key file on primary master machine to use for authenticating on EC2 instances", default="")
	parser.add_argument("--access_key", dest="access_key", help="The Access Key ID, which will be used for starting and terminating EC2 instances.", default="")
	parser.add_argument("--secret_key", dest="secret_key", help="The Secret Key, which will be used for starting and terminating EC2 instances", default="")
	parser.add_argument("--key_pair_name", dest="key_pair_name", help="Name of public and private key pair defined in the AWS system.", default="")
	parser.add_argument("--efs_dns_name", dest="efs_dns_name", help="EFS DNS Name with FULL_DEMO_L1 installed in it.", default="")

	(options, args) = parser.parse_known_args()

	# Initialize OneTickLib
	omdlib = onetick.core.OneTickLib(None)
	omdlib.set_logging_level(onetick.core.OneTickLib.LOGGING_LEVEL_MAX);
	context = options.context

	# Configure license parameters to use on new hosts
	license_params = onetick.core.AmHostManagerLicenseParams()
	license_params.set_license_type("exported")
	license_params.set_license_features(["QUERY","LOAD","COLL"])

	# Configure connection parameters to connect to new hosts
	connection_params = onetick.core.AmHostManagerConnectionParams()
	connection_params.set_use_primary_master_as_proxy_flag(True)
	connection_params.set_remote_connection_method("ssh")
	connection_params.set_remote_connection_port(22)
	connection_params.set_auth_username("onetick")
	connection_params.set_auth_private_key(options.pem_file_path)

	# Configure AWS parameters to start and terminate EC2 instances
	amazon_params = onetick.core.AmHostManagerAmazonCloudParams()
	amazon_params.set_instance_type("t2.small")
	amazon_params.set_image_id("ami-09c3f19b79a210db7")
	amazon_params.set_key_pair_name(options.key_pair_name)
	amazon_params.set_access_key(options.access_key)
	amazon_params.set_secret_key(options.secret_key)
	amazon_params.set_storage(options.efs_dns_name)

	# Object in which we will get action result
	action_result = onetick.core.AmHostManagerActionResult()

	# Configure parameters for Duplication Action
	duplicate_params = onetick.core.AmHostManagerDuplicateParams()
	duplicate_params.set_host_id("template_host")
	duplicate_params.set_prefix_for_hosts("duplicate")
	duplicate_params.set_number_of_hosts(2)
	duplicate_params.set_omd_home("/home/onetick") 
	duplicate_params.set_onetick_package_path("/home/onetick/one_market_data_server_64_gcc4.8_Linux_x86_64.tar.gz")
	duplicate_params.set_license_params(license_params)
	duplicate_params.set_cloud_params(amazon_params)
	duplicate_params.set_connection_params(connection_params)

	try:
	   onetick.core.AmHostManager.duplicate_host(context, duplicate_params, action_result)
	except onetick.core.OneTickException as err:
	   print("Failed to execute am host manager: ", format(err))

	# Extract list of new host ids
	duplicated_host_ids = action_result.get_succeeded_host_ids()

	# Run query against FULL_DEMO_L1
	run_query(context)

	# Configure parameters for Shutdown Action
	shutdown_params = onetick.core.AmHostManagerShutdownParams()
	shutdown_params.set_host_ids([duplicated_host_ids[1]])
	shutdown_params.set_stop_running_jobs_flag(True)

	try:
	   onetick.core.AmHostManager.shutdown_hosts(context, shutdown_params)
	except onetick.core.OneTickException as err:
	   print("Failed to execute am host manager: ", format(err))

	# Run query against FULL_DEMO_L1
	run_query(context)

	# Configure parameters for Wake Up Action
	wake_up_params = onetick.core.AmHostManagerWakeUpParams()
	wake_up_params.set_host_ids([duplicated_host_ids[0]])
	wake_up_params.set_connection_params(connection_params)

	# Parameters for shutdown are oldery configured, so we need
	# only change name of hosts, which we are going to shutdown
	shutdown_params.set_host_ids([duplicated_host_ids[1]])

	try:
	   onetick.core.AmHostManager.wake_up_hosts(context, wake_up_params)
	   onetick.core.AmHostManager.shutdown_hosts(context, shutdown_params)
	except onetick.core.OneTickException as err:
	   print("Failed to execute am host manager: ", format(err))

	# Run query against FULL_DEMO_L1
	run_query(context)

	# Configure parameters for Uninstall Action
	hosts_to_uninstall = onetick.core.StringCollection(duplicated_host_ids)
	hosts_to_uninstall.push_back("template_host")

	uninstall_params = onetick.core.AmHostManagerUninstallParams()
	uninstall_params.set_host_ids(hosts_to_uninstall)
	uninstall_params.set_connection_params(connection_params)
	uninstall_params.set_cloud_params(amazon_params)
	uninstall_params.set_terminate_cloud_machines_flag(True)

	try:
	   onetick.core.AmHostManager.uninstall_hosts(context, uninstall_params)
	except onetick.core.OneTickException as err:
	   print("Failed to execute am host manager: ", format(err))
	      