//run 'g++ webapi_proto_test.cpp -lprotobuf -lcurl' to compile
//

#define PROTOBUF_USE_DLLS

#include <vector>
#include <string.h>
#include <arpa/inet.h>
#include <curl/curl.h>
#include "google/protobuf/descriptor.h"
#include "google/protobuf/descriptor.h"
#include "google/protobuf/descriptor.pb.h"
#include "google/protobuf/dynamic_message.h"
#include "google/protobuf/timestamp.pb.h"

#if defined(GetMessage)
#undef GetMessage
#endif

namespace gp = google::protobuf; 

size_t function_pt(void *ptr, size_t size, size_t nmemb, void *buffer_ptr)
{
  std::vector<char>* buffer = (std::vector<char>*)buffer_ptr;
  const size_t chunk_size = size*nmemb;
  buffer->insert(buffer->end(),(char*)ptr,(char*)ptr+chunk_size);
  return chunk_size;
}

int main(int argc, char *argv[])
{
  gp::Timestamp temp_timestamp;
  try
  {

  if(argc < 3){
    fprintf( stderr, "invalid number of arguments");
    return -1;
  }
  
  CURLcode ret;
  CURL *hnd;
  char errbuf[CURL_ERROR_SIZE];
  std::vector<char> buffer;

  hnd = curl_easy_init();
  curl_easy_setopt(hnd, CURLOPT_BUFFERSIZE, 102400L);
  curl_easy_setopt(hnd, CURLOPT_URL, argv[1]);
  curl_easy_setopt(hnd, CURLOPT_USERPWD, "tomcat:tomcat");
  curl_easy_setopt(hnd, CURLOPT_POSTFIELDS, argv[2]);
  curl_easy_setopt(hnd, CURLOPT_POSTFIELDSIZE_LARGE, (curl_off_t)(strlen(argv[2])));
  curl_easy_setopt(hnd, CURLOPT_HTTP_VERSION, (long)CURL_HTTP_VERSION_2TLS);
  curl_easy_setopt(hnd, CURLOPT_CUSTOMREQUEST, "POST");
  curl_easy_setopt(hnd, CURLOPT_WRITEFUNCTION, &function_pt);
  curl_easy_setopt(hnd, CURLOPT_WRITEDATA, &buffer);
  curl_easy_setopt(hnd, CURLOPT_ERRORBUFFER, errbuf);

  ret = curl_easy_perform(hnd);
  if(ret != CURLE_OK) 
  {
    size_t len = strlen(errbuf);
    fprintf(stderr, "\nlibcurl: (%d) ", ret);
    if(len)
      fprintf(stderr, "%s%s", errbuf,
              ((errbuf[len - 1] != '\n') ? "\n" : ""));
    else
      fprintf(stderr, "%s\n", curl_easy_strerror(ret));
    return -1;
  }
  long http_code = 0;
  curl_easy_getinfo(hnd, CURLINFO_RESPONSE_CODE, &http_code);
  if(http_code!=200)
  {
    buffer.push_back(0);
    fprintf(stderr, "%s\n", buffer.data());
    return -1;
  }

  std::vector<gp::Message*> proto_messages;
	gp::DescriptorPool descriptor_pool;
  {
    gp::FileDescriptorProto timestamp_file_desc_proto;
    const gp::DescriptorPool* generated_pool = gp::DescriptorPool::generated_pool();
    const gp::FileDescriptor* timestamp_file_desc = generated_pool->FindFileByName("google/protobuf/timestamp.proto");
    if (timestamp_file_desc != nullptr)
    {
      timestamp_file_desc->CopyTo(&timestamp_file_desc_proto);
    }
    descriptor_pool.BuildFile(timestamp_file_desc_proto);
  }
  gp::DynamicMessageFactory factory;

  char* current_message = buffer.data();
  size_t chunk_size = buffer.size();
  while(true)
  {
    uint32_t msg_len;
    memcpy(&msg_len,current_message,4);
    msg_len = ntohl(msg_len);

    int32_t msg_type;
    memcpy(&msg_type,current_message+4,4);
    msg_type = ntohl(msg_type);

    char* msg = current_message + 8;
    size_t msg_length = msg_len - 4;

    if(msg_type >= 0)
    {
      gp::Message* proto_msg = proto_messages[msg_type];
      proto_msg->ParseFromArray(msg,msg_length);

      const gp::Reflection* refl = proto_msg->GetReflection();
			const gp::Descriptor* msg_desc = proto_msg->GetDescriptor();
			const int fieldCount = msg_desc->field_count();
			for (int i = 0; i < fieldCount; ++i)
			{
				const gp::FieldDescriptor* field = msg_desc->field(i);
        switch (field->type())
        {
        case gp::FieldDescriptor::TYPE_INT64:
        case gp::FieldDescriptor::TYPE_SINT64:
        case gp::FieldDescriptor::TYPE_SFIXED64:
          printf("%ld\t",refl->GetInt64(*proto_msg, field));
          break;
        case gp::FieldDescriptor::TYPE_INT32:
        case gp::FieldDescriptor::TYPE_SINT32:
        case gp::FieldDescriptor::TYPE_SFIXED32:
          printf("%d\t",refl->GetInt32(*proto_msg, field));
          break;
        case gp::FieldDescriptor::TYPE_UINT64: 
        case gp::FieldDescriptor::TYPE_FIXED64: 
          printf("%lu\t",refl->GetUInt64(*proto_msg, field));
          break;
        case gp::FieldDescriptor::TYPE_UINT32:
        case gp::FieldDescriptor::TYPE_FIXED32: 
          printf("%u\t",refl->GetUInt32(*proto_msg, field));
          break;   
        case gp::FieldDescriptor::TYPE_DOUBLE:
          printf("%f\t",refl->GetDouble(*proto_msg, field));
          break;        
        case gp::FieldDescriptor::TYPE_FLOAT:
          printf("%f\t",refl->GetFloat(*proto_msg, field));
          break;  
        case gp::FieldDescriptor::TYPE_STRING:
        case gp::FieldDescriptor::TYPE_BYTES:
          printf("%s\t",refl->GetStringReference(*proto_msg, field,NULL).c_str());
          break;
        case gp::FieldDescriptor::TYPE_MESSAGE://google.protobuf.Timestamp
          const gp::Message& timestamp = refl->GetMessage(*proto_msg, field,NULL);
          const gp::Descriptor* timestamp_desc = timestamp.GetDescriptor();
		      const gp::Reflection* timestamp_refl = timestamp.GetReflection();
          printf("%ld.%09d\t", timestamp_refl->GetInt64(timestamp,timestamp_desc->field(0))//seconds
                             , timestamp_refl->GetInt32(timestamp,timestamp_desc->field(1)));//nanos
          break;
        }
			}
      printf("\n");
    }
    else if(msg_type == -1)
    {
      gp::FileDescriptorProto file_proto;
      file_proto.ParseFromArray(msg,msg_length);
      const gp::FileDescriptor* file_desc = descriptor_pool.BuildFile(file_proto);
      
      const gp::Message* prototype_msg = factory.GetPrototype(file_desc->message_type(0));
      proto_messages.push_back(prototype_msg->New());

      const std::string proto_file_content = file_desc->DebugString();
      printf("%s",proto_file_content.c_str());
    }

    current_message += (4+msg_len);
    chunk_size -= (4+msg_len);
    if(chunk_size == 0)
    {
      break;
    }
  }

  for(auto it = proto_messages.begin();it != proto_messages.end();++it)
  {
    delete *it;
  }

  //double elapsed;
  //curl_easy_getinfo(hnd, CURLINFO_TOTAL_TIME, &elapsed);
  //printf("Elapsed time: %.1f seconds\n",elapsed);

  curl_easy_cleanup(hnd);
  hnd = NULL;
  return (int)ret;


  }
  catch(const std::exception& ex)
  {
    fprintf( stderr, "%s", ex.what());
    return  EXIT_FAILURE;
  }
}
