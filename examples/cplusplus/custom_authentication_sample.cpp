#include "client_lib/onetick.h"
#include "client_lib/OneTickEncryptedSocket.h"
#include "client_lib/OneTickAuthenticationModule.h"
#include "client_lib/OneTickLibVersionCheck.h"

#include <string>
#include <cstring>

#ifdef _WIN32
#define DLL_EXPORT __declspec(dllexport)
#else
#define DLL_EXPORT
#endif //_WIN32

class CustomAuthenticationHandlerClient : public omd::OneTickAuthenticationHandlerClient
{
public:
	virtual void process_server_request(int iteration_number, const omd::OT_string& server_request, omd::OT_string* client_reply)
	{
		if (iteration_number == 0)
		{
			const std::string password = omd::OneTickLib::get_one_tick_lib()->get_password_for_user(this->connection_username_);
			client_reply->assign(password.c_str(), password.size());
		}
		else if (iteration_number == 1)
		{
			client_reply->assign("OneTickHiddenPass");
		}
	}
};

class CustomAuthenticationHandlerServer : public omd::OneTickAuthenticationHandlerServer
{
public:
	virtual authentication_status_t process_client_reply(int iteration_number, const omd::OT_string& client_reply, omd::OT_string* server_request)
	{
		if (iteration_number == 0)
		{
			if (client_reply == "OneTickPass")
				return AUTHENTICATION_IN_PROGRESS; // successful iteration

			error_message_.assign("got wrong password");
			return AUTHENTICATION_FAILED;
		}
		else if (iteration_number == 1)
		{
			if (client_reply == "OneTickHiddenPass")
				return AUTHENTICATION_SUCCEEDED; // end of authentication

			error_message_.assign("got wrong password");
			return AUTHENTICATION_FAILED;
		}
	}

	virtual omd::OT_string get_error_message() const
	{
		return error_message_;
	}

	virtual omd::OT_string get_authentication_username(void) const
	{
		return "";
	}

private:
	omd::OT_string error_message_;
};

// caller responsible for deletion
extern "C" DLL_EXPORT omd::OneTickAuthenticationHandlerClient* get_custom_client_authentication_handler()
{
	ONE_TICK_LIB_VERSION_CHECK_FOR_MODULE(__FILE__);
	return new CustomAuthenticationHandlerClient();
}

// caller responsible for deletion
extern "C" DLL_EXPORT omd::OneTickAuthenticationHandlerServer* get_custom_server_authentication_handler()
{
	ONE_TICK_LIB_VERSION_CHECK_FOR_MODULE(__FILE__);
	return new CustomAuthenticationHandlerServer();
}

