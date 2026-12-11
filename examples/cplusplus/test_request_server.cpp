#include <stdio.h>
#include <string.h>

#include <iostream>
#include <sstream>
#include <string>

#if defined WIN32
#include <winsock2.h>
#else
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#endif

#include "client_lib/onetick.h"
#include "client_lib/OneTickLibVersionCheck.h"

#include "ExampleUtil.h"

#if defined WIN32
typedef int socklen_t;
#else
typedef int SOCKET;
#define INVALID_SOCKET -1
#define SOCKET_ERROR   -1
#define closesocket(s) close(s);
#endif

/*
    This example implements a simple socket based protocol to demonstrate 
    OneTick Server-plugin API. With this API, one can develop an external
    protocol based server which is started and controlled by OneTick server.
    The code using this API must be built as a shared library.
    OneTick server will load the shared library and call methods from library
    in following order

        omd::Server* server = create_server();

        while (true)
        {
            omd::Server::Session* session = server->accept_session();
            omd::Server::SessionHandler* session_handler = server->get_session_handler()->new_instance();
            session_handler->process_session_start(session);

            while (true)
            {
                omd::Server::Request* request = session_handler->get_request(session);
                if (request == NULL)
                {
                    break;
                }

                session_handler->process_request(request);
                session_handler->discard_request(request);
            }

            session_handler->process_session_end(session);
            server->destroy_session(session);
            session_handler->destroy_instance();
        }


    To run this example,
    - Build this code as shared library using command specified in README.txt
    - add the library to REQUEST_SERVER_DLLS variable in $ONE_TICK_CONFIG
        e.g.
        REQUEST_SERVER_DLLS="/home/onetick/OMD/one_market_data/one_tick/examples/test_request_server
    - Start OneTick tick server in foreground with standard output sent to a terminal
    - Run command "telnet <tick server host> 10000" to start a session 
      with socket protocol server
    - On input, the server will execute fixed OneTick query and send the 
      results back over the client. Also this example code prints
      the method name to standard output which demonstrate the sequence 
      of calls by server.

*/

class TestPublisherCallback : public omd::EventProcessor::OutputCallback
{
public:

	void process_symbol_name(char const *symbol_name)
	{
		printf("setting symbol_name=%s\n",symbol_name);
		_symbol_name=symbol_name;
	}
	void process_callback_label(char const *callback_label)
	{
		_query_name=callback_label;
	}
	void process_tick_descriptor(omd::TickDescriptor const &tick_descriptor_param)
	{
		delete this->tick_descriptor;
		this->tick_descriptor=new omd::TickDescriptor(tick_descriptor_param);
		printf("processing tick descriptor for %s %s %s\n",_symbol_name.c_str(),_query_name.c_str(),_label.c_str());
		int num_fields=tick_descriptor_param.get_num_of_fields();
        std::stringstream ss;
		for (int i=0;i<num_fields;++i)
		{
			omd::TickField field=tick_descriptor_param.get_field(i);
			if (i>0)
			{
				ss << ",";	
			}
			ss << field.get_name();
		}
        ss << "," << _symbol_name << "," << _query_name << "\n\r";
        std::string str = ss.str();
	    send(this->output_socket, str.c_str(), str.length(), 0);
	}
	void process_event(omd::Tick const &tick,omd::timeval_t const &time)
	{
		printf("processing tick for %s %s %s\n",_symbol_name.c_str(),_query_name.c_str(),_label.c_str());
		int num_fields=this->tick_descriptor->get_num_of_fields();
        std::stringstream ss;
		for (int i=0;i<num_fields;++i)
		{
			if (i>0)
			{
				ss << ",";	
			}
			omd::TickField const &field=this->tick_descriptor->get_field(i);
			if (field.get_type()==omd::DataType::TYPE_STRING)
			{
				char string_field_buf[256];		
				int num_read_bytes; 
				tick.get_bytes(i,string_field_buf,sizeof(string_field_buf)-1,&num_read_bytes);
				string_field_buf[num_read_bytes]=0;
				ss << string_field_buf;
			}
			else
			{
				ss << tick.get_double(i);
			}
		}
        ss << "," << _symbol_name << "," << _query_name << "\n\r";
        std::string str = ss.str();
	    send(this->output_socket, str.c_str(), str.length(), 0);
	}
	void done (void)
	{
		printf("processing done for %s %s %s\n",_symbol_name.c_str(),_query_name.c_str(),_label.c_str());
	}
	void process_error(int error_code,char const *error_msg)
	{
		printf("processing error %d for %s %s %s :%s\n",error_code,_symbol_name.c_str(),_query_name.c_str(),_label.c_str(),error_msg);
	}

	virtual OutputCallback *replicate(void) const
	{
		return new TestPublisherCallback(*this);
	}
	virtual void destroy(void)
	{
		delete this;
	}
	~TestPublisherCallback(void)
	{
		delete this->tick_descriptor;
	}
	TestPublisherCallback(char const *label, int socket):_label(label),output_socket(socket),tick_descriptor(NULL)
	{
	}

private:
	std::string _symbol_name;
	std::string _query_name;
	std::string _label;
    int output_socket;

	omd::TickDescriptor *tick_descriptor;
};

class TestServer: public omd::Server
{
public:
    class TestSession: public omd::Server::Session
    {
    private:
        int socket;

    public:
        TestSession(int socket): socket(socket)
        {
        }
        ~TestSession(void)
        {
            closesocket(socket);
        }
        int get_socket(void)
        {
            return socket;
        }
    };

    class TestRequest: public omd::Server::Request
    {
    public:
        TestRequest(TestSession* session_param, int input_param): session(session_param), input(input_param)
        {
        }
        int get_input(void)
        {
            return input;
        }
        TestSession* get_session(void)
        {
            return session;
        }
    private:
        int input;
        TestSession* session;
    };

	class TestSessionHandler: public omd::Server::SessionHandler
	{
	public:
        TestSessionHandler(void)
        {
        }

        virtual SessionHandler* new_instance(void) const
        {
            printf("TestServer::TestSessionHandler::new_instance\n");
            return new TestSessionHandler();
        }

        virtual void destroy_instance(void)
        {
            printf("TestServer::TestSessionHandler::destroy_instance\n");
            delete this;
        }

        virtual omd::Server::Request* get_request(omd::Server::Session* session)
        {
            // Read request from the session, return NULL in case of end of session.
            printf("TestServer::TestSessionHandler::get_request\n");

            TestServer::TestSession* ses = static_cast<TestServer::TestSession*>(session);
            char msg[256];
            sprintf(msg, "Type 0 for VWAP\n\r     1 for LAST\n\r     q to quit ... ");
            send(ses->get_socket(), msg, strlen(msg), 0);

            int nread;
            char buf[1];
        
            while ((nread = recv(ses->get_socket(), buf, sizeof(buf), 0)) > 0)
            {
                int c = buf[0];
                switch (c)
                {
                    case '0':
                    case '1':
                        return new TestRequest(ses, c-'0');
                    case 'q':
                        return NULL;
                    default:
                        break;
                }
            }
            return NULL;
        }

        virtual void discard_request(omd::Server::Request* request)
        {
            printf("TestServer::TestSessionHandler::discard_request\n");
            delete request;
        }

        virtual void process_request(omd::Server::Request* request)
        {
            // Map request to OneTick query and execute it here
            printf("TestServer::TestSessionHandler::process_request\n");

            omd::Connection conn;
            conn.connect("DEFAULT");

            omd::RequestGroup::ChainQueryGroup chain_query;
            std::vector<std::string> chain_queries;
            TestServer::TestRequest* req = static_cast<TestServer::TestRequest*>(request);
            TestServer::TestSession* ses = req->get_session();
            if (req->get_input() == 0)
            {
                chain_queries.push_back("VWAP;TRD");
            }
            else
            {
                chain_queries.push_back("LAST;TRD");
            }
            chain_query.set_chain_queries(chain_queries);

            // Set symbols to query
            std::vector<std::string> symbols;
            symbols.push_back("DEMO_L1::A");
            chain_query.set_symbol_names(symbols);

            // Set start and end time
            omd::OT_int64 start = omd::YYYYMMDDhhmmss_to_gmt_seconds(20031201093000LL, "EST5EDT");
            chain_query.set_start_time(omd::timeval_t(start ,0));
            omd::OT_int64 end = omd::YYYYMMDDhhmmss_to_gmt_seconds(20031201093500LL, "EST5EDT");
            chain_query.set_end_time(omd::timeval_t(end ,0));

            // Create user callback object
            TestPublisherCallback cb("", ses->get_socket());

            // Evaluate query
            omd::RequestGroup::process_chain_queries(chain_query, cb, conn);

            // Disconnect
            conn.disconnect(); 
        }
	};

	TestServer(u_short port): server_socket(-1)
    {
        printf("TestServer::TestServer\n");

        struct sockaddr_in servaddr, cliaddr;
        this->server_socket=socket(AF_INET,SOCK_STREAM,0);

        memset(&servaddr, 0, sizeof(servaddr));
        servaddr.sin_family = AF_INET;
        servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
        servaddr.sin_port = htons(port);
        if (bind(this->server_socket, (struct sockaddr *)&servaddr, sizeof(servaddr)) != 0)
        {
            printf("bind to port:%d failed\n", port);
        }

        listen(server_socket, 5);
    }

    virtual ~TestServer(void)
    {
        closesocket(server_socket);
    }

    virtual Session* accept_session(void)
    {
        printf("TestServer::accept_session\n");
        struct sockaddr_in client_addr;
        socklen_t len = sizeof(client_addr);

        int client_socket = accept(this->server_socket, (struct sockaddr *)&client_addr, &len);

        printf("Accepted connection from client\n");

        return new TestSession(client_socket);
    }

    virtual void destroy_session(omd::Server::Session* session)
    {
        printf("TestServer::destroy_session\n");
        delete session;
    }

private:
	int server_socket;

};

extern "C" _OMD_USER_DLL_ENTRY_POINT omd::Server* create_server(void)
{
#if defined WIN32
    WSADATA wsa_data;
    WSAStartup(MAKEWORD(2,2), &wsa_data);
#endif
    
    // Create request server for your protocol
	ONE_TICK_LIB_VERSION_CHECK_FOR_MODULE(__FILE__);
    printf("create_server ...\n");
    TestServer* server = new TestServer(10000);
	server->set_server_session_handler(new TestServer::TestSessionHandler());

    return server;
}

