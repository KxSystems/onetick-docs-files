import http.client
import json
import struct 
import test.TestProtocol_pb2 as TestProtocol_pb2
import omd.protobuf.OneTickDataType_pb2 as data_types_pb2
from base64 import b64encode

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

connection = http.client.HTTPConnection('localhost:8648')
params = json.dumps({"response":"protobuf","query_type":"otq","context":"DEFAULT","otq":"D:\\C\\WriteProtobufToKafka.otq","proto_file":"C:/Program Files/Protoc/bin/test/TestProtocol.proto","proto_message_type":"ff","sub_query":"Graph_1"})
connection.request("POST", "/omdwebapi/rest", body = params, headers={"Content-type":"application/json", 'Authorization' : 'Basic %s' %  b64encode(b"tomcat:tomcat").decode("ascii") })
response = connection.getresponse()   
if response.status != 200:
    raise RuntimeError(str(response.status)+" "+ response.reason +" "+ response.read().decode("ascii") ) 

while True:
    print("=======================================================================================")
    len_buf = socket_read_n(response, 4)
    if not len_buf:
        print("END_OF_STREAM")
        break
    msg_len = struct.unpack('>i', len_buf)[0]
    msg_buf = socket_read_n(response, msg_len)

    msg = TestProtocol_pb2.webapp_msg()
    msg.ParseFromString(msg_buf)
    msg_type = msg.WhichOneof("msg_type")
    if msg_type == "fx_msg":
        print(msg.fx_msg)
    elif msg_type == "data_quality":
        print(msg.data_quality)

connection.close()
