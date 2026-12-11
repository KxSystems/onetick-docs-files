import http.client
import json
import struct 
import omd.protobuf.OneTickDataType_pb2 as OneTickDataType_pb2
import google.protobuf.descriptor_pb2 as gp_descriptor
import google.protobuf.message_factory as gp_message_factory
import google.protobuf.timestamp_pb2 as gp_timestamp
from base64 import b64encode
from google.protobuf import descriptor_pb2

def socket_read_n(sock, n):
    buf = b''
    while n > 0:
        data = sock.read(n)
        if not data:
            if buf:
                raise RuntimeError('unexpected connection close')
            else:
                return buf
        buf += data
        n -= len(data)
    return buf

connection = http.client.HTTPConnection('localhost:58863')
params = json.dumps({"response":"protobuf","query_type":"otq","context":"DEFAULT","otq":"forw.otq","sub_query":"Graph_1"})
connection.request("POST", "/omdwebapi/rest", body = params, headers={"Content-type":"application/json",'Authorization' : 'Basic %s' %  b64encode(b"tomcat:tomcat").decode("ascii")})
response = connection.getresponse()   
if response.status != 200:
    raise RuntimeError(str(response.status)+" "+ response.reason +" "+ response.read().decode("ascii") ) 


message_factory = gp_message_factory.MessageFactory()
data_quality_prototype = None
tick_prototypes = []

while True:
    #print("=======================================================================================")
    len_buf = socket_read_n(response, 4)
    if not len_buf:
        print("END_OF_STREAM")
        break
    msg_len = struct.unpack('>i', len_buf)[0]
    msg_buf = socket_read_n(response, msg_len)
    msg_type = struct.unpack('>i', msg_buf[:4])[0]
    msg_buf = msg_buf[4:]

    if msg_type >= 0:
        prot = tick_prototypes[msg_type]
        prot.ParseFromString(msg_buf)
        for desc,val in prot.ListFields():
            print(val,end='\t')
        print()
    elif msg_type == -1:
        file_descriptor_proto = gp_descriptor.FileDescriptorProto()
        file_descriptor_proto.ParseFromString(msg_buf)
        print(file_descriptor_proto)
        prototypes = gp_message_factory.GetMessages([descriptor_pb2.FileDescriptorProto.FromString(gp_timestamp.DESCRIPTOR.serialized_pb),file_descriptor_proto])
        it = iter(prototypes.values())    
        next(it)
        prototype = next(it) #get second element of prototypes
        tick_prototypes.append(prototype())
    elif msg_type == -4:
        e = OneTickDataType_pb2.Exception()
        e.ParseFromString(msg_buf)
        print(e.error_message)
           


connection.close()
