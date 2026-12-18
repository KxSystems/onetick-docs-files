#!/usr/bin/env python3
"""
Generate JWAW_Repro.otq: synthetic-tick reproductions of three JOIN_WITH_AGGREGATED_WINDOW behaviours.
No market data: TICK_GENERATOR makes the ticks and every tick carries its own timestamp (V for aggregation
ticks, PT for pass ticks), so each output row shows exactly which aggregation ticks the window held:
  N = NUM_TICKS, FV = FIRST(V) = oldest tick in the window, LV = LAST(V) = newest.
Queries:
  WinStart_<agg>_<pass>_<win>_<boundary>   trailing window, agg/pass ticks every <agg>/<pass> s
  Fwd_<win>                                forward window (PASS_SOURCE_DELAY_MSEC = -win*1000) across NY midnight
  StackAlone / StackAfterFwd               30 s forward window, alone vs downstream of a 600 s forward JWAW
"""
OUT = r"<WORK_DIR>\JWAW_Repro.otq"
SEC = "SECURITY = LOCAL::dummy 0\nSHOW_TEMPLATE =\nTYPE = GRAPH\n"
HDR = "CPU_NUMBER = 1\nNESTED_OTQS_USE_ONLY_SINKS_FOR_OUTPUT = TRUE\none_to_many_symbol_mapping = 0\n"
AGG = "NUM_TICKS N, FIRST(INPUT_FIELD_NAME='V') FV, LAST(INPUT_FIELD_NAME='V') LV"


def gen(node, every, field, name, per_ts=1):
    return (f'{node} = TICK_GENERATOR(BUCKET_INTERVAL={every},NUM_TICKS_PER_TIMESTAMP={per_ts},FIELDS="X long = 1")\n{node}_TICK_TYPE = TRD\n'
            f'{node}_NAME = {name}_G\n'
            f'{node}A = ADD_FIELDS(FIELDS="long {field} = TIMESTAMP")\n{node}A_SOURCE =  {node}\n{node}A_NAME = {name}\n')


def jwaw(node, src, win, delay=0, boundary="PREV_WINDOW", agg="A", pas="P", prefix=""):
    a = AGG.replace(" N,", f" {prefix}N,").replace(" FV,", f" {prefix}FV,").replace(" LV", f" {prefix}LV")
    return (f'{node} = JOIN_WITH_AGGREGATED_WINDOW(AGGREGATION="{a}",BUCKET_INTERVAL={win},AGGREGATION_SOURCE={agg},'
            f'PASS_SOURCE={pas},APPEND_OUTPUT_FIELD_NAME=false,BOUNDARY_AGGR_TICK_BEHAVIOR={boundary},'
            f'PASS_SOURCE_DELAY_MSEC={delay})\n{node}_SOURCE =  {src}\n')


def query(name, body, root_src, fields, meta_note=""):
    return (f"[{name}]\n{HDR}{body}ROOT = PASSTHROUGH(FIELDS=\"{fields}\")\nROOT_SOURCE =  {root_src}\n{SEC}\n")


def main():
    qs = []
    for agg, pas, win in ((3500, 3500, 86400), (7, 7, 20), (7, 3, 20), (1, 7, 20)):
        for b in ("PREV_WINDOW", "NEXT_WINDOW"):
            body = gen("NODE_1", agg, "V", "A") + gen("NODE_2", pas, "PT", "P") + jwaw("NODE_3", "NODE_1A NODE_2A", win, boundary=b)
            qs.append(query(f"WinStart_{agg}_{pas}_{win}_{b}", body, "NODE_3", "PT,N,FV,LV"))
    for win in (600, 30):
        body = gen("NODE_1", 60 if win == 600 else 5, "V", "A") + gen("NODE_2", 60 if win == 600 else 5, "PT", "P") \
               + jwaw("NODE_3", "NODE_1A NODE_2A", win, delay=-win * 1000)
        qs.append(query(f"Fwd_{win}", body, "NODE_3", "PT,N,FV,LV"))
    body = gen("NODE_1", 1, "V", "A") + gen("NODE_2", 30, "PT", "P") + jwaw("NODE_3", "NODE_1A NODE_2A", 30, delay=-30000, prefix="B_")
    qs.append(query("StackAlone", body, "NODE_3", "PT,B_N,B_FV,B_LV"))
    body = (gen("NODE_1", 1, "V", "A") + gen("NODE_2", 30, "PT", "P")
            + jwaw("NODE_3", "NODE_1A NODE_2A", 600, delay=-600000, prefix="F_") + "NODE_3_NAME = P2\n"
            + jwaw("NODE_4", "NODE_1A NODE_3", 30, delay=-30000, pas="P2", prefix="B_"))
    qs.append(query("StackAfterFwd", body, "NODE_4", "PT,F_N,F_FV,F_LV,B_N,B_FV,B_LV"))
    # same stream fanned out to both inputs, several ticks per timestamp (like one tick per book level)
    def fan(src):
        return (f"NODE_2 = PASSTHROUGH\nNODE_2_SOURCE =  {src}\nNODE_2_NAME = A\n"
                f'NODE_3 = ADD_FIELDS(FIELDS="long PT = V")\nNODE_3_SOURCE =  {src}\nNODE_3_NAME = P\n')
    for every, win, k in ((3500, 86400, 3), (30, 86400, 5)):
        body = gen("NODE_1", every, "V", "S", per_ts=k) + fan("NODE_1A") + jwaw("NODE_4", "NODE_2 NODE_3", win)
        qs.append(query(f"Self_{every}_{win}_x{k}", body, "NODE_4", "PT,N,FV,LV"))
    # the same, but the stream first goes through a 600 s forward JWAW (as in ForBessel_Lead.otq)
    body = (gen("NODE_1", 30, "V", "S", per_ts=5) + gen("NODE_9", 1, "TV", "T")
            + 'NODE_8 = JOIN_WITH_AGGREGATED_WINDOW(AGGREGATION="NUM_TICKS FWD_N",BUCKET_INTERVAL=600,AGGREGATION_SOURCE=T,'
              'PASS_SOURCE=S,APPEND_OUTPUT_FIELD_NAME=false,BOUNDARY_AGGR_TICK_BEHAVIOR=PREV_WINDOW,PASS_SOURCE_DELAY_MSEC=-600000)\n'
              'NODE_8_SOURCE =  NODE_9A NODE_1A\n'
            + fan("NODE_8") + jwaw("NODE_4", "NODE_2 NODE_3", 86400))
    qs.append(query("SelfAfterFwd_30_86400_x5", body, "NODE_4", "PT,FWD_N,N,FV,LV"))
    meta = ("[_meta]\nApplyTimesDaily = 0\nstart = 20261014220000000\nend = 20261015020000000\n"
            "execute_based_on_query_structure = 1\nfile_version = 1.0\nRunningQuery = 0\nSYMBOL_DATE =\n"
            "TZ = America/New_York\nUSER_NAME = \n")
    open(OUT, "w", encoding="utf-8").write("\n" + "".join(qs) + meta)
    print(f"wrote {OUT}")


if __name__ == "__main__":
    main()
