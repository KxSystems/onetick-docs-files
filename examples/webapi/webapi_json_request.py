import pandas as pd
import numpy as np
import json
import requests
import argparse

def get_type(type):
    if type == "TYPE_DOUBLE":
        return "float64"
    elif type == "TYPE_INT32":
        return "int32"
    elif type == "TYPE_STRING":
        return "object"
    elif type == "TYPE_TIME_MSEC64":
        return "datetime64[ms]"
    elif type == "TYPE_TIME_NSEC64":
        return "datetime64[ns]"
    elif type == "TYPE_VARSTRING":
        return "object"
    elif type == "TYPE_UINT32":
        return "uint32"
    elif type == "TYPE_INT8":
        return "int8"
    elif type == "TYPE_INT16":
        return "int16"
    elif type == "TYPE_INT64":
        return "int64"
    elif type == "TYPE_FLOAT":
        return "float32"
    elif type == "TYPE_UINT64":
        return "uint64"
    elif type == "TYPE_UINT32":
        return "uint32"
    else:
        return "object"


def process_msg(dataframe, msg, field_type_map):
    msg_type = msg["MSG_TYPE"]

    if msg_type == "PROCESS_TICK_DESCRIPTOR":
        field_type_map = {}
        field_type_map["TIMESTAMP"] = "datetime64[ms]"
        length = int(msg["NUM_FIELDS"])
        for index in range(length):
            field_type_map[msg["FIELD_NAMES"][index]] = get_type(msg["FIELD_TYPES"][index])

    elif msg_type == "PROCESS_EVENT":
        series = {}
        for field_name, field_type in field_type_map.items():
            if field_type[0] == "d":  # datetime
                series[field_name] = pd.Series(np.array(msg[field_name], dtype="int64").astype(field_type))
            else:
                series[field_name] = pd.Series(np.array(msg[field_name], dtype=field_type))
        num_of_ticks = len(msg["TIMESTAMP"])
        series["_SYMBOL_NAME"] = pd.Series([msg["_SYMBOL_NAME"]]*num_of_ticks)
        dataframe = dataframe.append(pd.DataFrame(series), ignore_index=True)

    elif msg_type == "EXCEPTION" or msg_type == "ERROR":
        raise Exception(msg["MSG"])

    return dataframe, field_type_map

def parse_arguments():
    parser = argparse.ArgumentParser(description='')
    parser.add_argument('-o','--otq', help='Path to otq file')
    parser.add_argument('-s','--start_time', help='Start time')
    parser.add_argument('-e','--end_time', help='End time')
    parser.add_argument('-p','--otq_params', help='OTQ parameters',default="")
    args = parser.parse_args()

    url = "http://tomcat:tomcat@localhost:53047/omdwebapi/rest?params="
    params = {
        "query_type": "otq",
        "context": "DEFAULT",
        "otq": args.otq,
        "response": "json",
        "bs_ticks": "500",
    }
    if args.start_time:
        params["s"] = args.start_time
    if args.end_time:
        params["e"] = args.end_time
    if  args.otq_params:
        params["otq_params"] = args.otq_params

    url += json.dumps(params)
    return url

def create_dataframe(url):
    socket = requests.get(url, stream=True).raw
    dataframe = pd.DataFrame()
    field_type_map = {}
    last_chunk = ""
    msgstr = ""
    while True:
        last_chunk += socket.read(1024).decode("ascii")
        for x in last_chunk:
            if x == '\n' and msgstr and msgstr[-1] == '}':
                msg = json.loads(msgstr)
                dataframe, field_type_map = process_msg(dataframe, msg, field_type_map)
                msgstr = ""
            else:
                msgstr += x
        last_chunk = msgstr
        msgstr = ''
        if socket.closed:
            if last_chunk:
                raise Exception(last_chunk)
            break
    return dataframe

if __name__ == "__main__":
    url = parse_arguments()
    dataframe = create_dataframe(url)
    print(dataframe)
    print(dataframe.dtypes)
