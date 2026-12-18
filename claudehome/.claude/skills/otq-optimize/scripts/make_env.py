"""Private OneTick env for local optimization tests: config, locator, ACL, load query. Nothing shared is touched.

usage: python make_env.py <work_dir> <spec.json> [--base-config <one_tick_config.txt>]

<spec.json> lists the test tables (see references/example_tables.json):
  {"date": "YYYYMMDD", "tz": "GMT",
   "tables": [{"db": "TEST_DB", "tick_type": "TRD", "csv": "trd.csv",
               "fields": "string SYM,string TS,double PRICE,...",   # CSV columns with types; SYM, TS required
               "add": "msectime T2=T2_MS",                          # optional ADD_FIELDS conversions
               "drop": "T2_MS"}]}                                    # optional fields to drop after "add"
CSV files go in <work_dir>/data_csv/; TS looks like 20260105093000.123 (time-sorted rows).

Writes <work_dir>/env/{one_tick_config.txt,locator.txt,acl.txt} and <work_dir>/load_data.otq
(one graph load_<TICK_TYPE> per table: CSV_FILE_LISTING -> ADD_FIELDS -> WRITE_TO_ONETICK_DB).
License lines are copied from the base config (default: the ONE_TICK_CONFIG env var), nothing else.
Then run every query with ONE_TICK_CONFIG=<work_dir>/env/one_tick_config.txt, context DEFAULT
(scripts/run.sh and perf.sh do this).
"""
import os, sys, json, getpass, datetime as dt

args = sys.argv[1:]
base = os.environ.get('ONE_TICK_CONFIG', '')
if '--base-config' in args:
    i = args.index('--base-config'); base = args[i + 1]; del args[i:i + 2]
if len(args) != 2:
    sys.exit(__doc__)
W = os.path.abspath(args[0]).replace(chr(92), '/')
spec = json.load(open(args[1]))
if not base or not os.path.isfile(base):
    sys.exit('Need the user\'s one_tick_config.txt for the license lines: set ONE_TICK_CONFIG or pass --base-config')

lic = [l.rstrip('\n') for l in open(base, encoding='latin-1')
       if l.strip().split('=', 1)[0].strip().upper().startswith(('ONE_TICK_LICENSE', 'LICENSE_'))]
if not lic:
    print('WARNING: no ONE_TICK_LICENSE*/LICENSE_* lines in', base, '- queries may fail with a license error')

dbs = sorted({t['db'] for t in spec['tables']})
day = dt.datetime.strptime(spec['date'], '%Y%m%d')
nxt = (day + dt.timedelta(days=1)).strftime('%Y%m%d')
for d in ('env', 'data_csv') + tuple('data/' + db for db in dbs):
    os.makedirs(f'{W}/{d}', exist_ok=True)

loc = '<VERSION_INFO VERSION="2"/>\n<DATABASES>\n'
for db in dbs:
    loc += (f'<db ID="{db}" SYMBOLOGY="TEST" day_boundary_tz="GMT">\n<LOCATIONS>\n'
            f'<location access_method="file" location="{W}/data/{db}" start_time="20000101000000" end_time="20991231000000"/>\n'
            '</LOCATIONS>\n</db>\n')
loc += '</DATABASES>\n'
open(f'{W}/env/locator.txt', 'w').write(loc)

# ACL: one tag per line (else ERR_08301729LIWOA); WRITE_TO_ONETICK_DB needs write access
acl = f'<roles>\n  <role name="Admin">\n    <user name="{getpass.getuser()}" />\n  </role>\n</roles>\n<databases>\n'
for db in dbs:
    acl += (f'  <db ID="{db}" read_access="true" write_access="true" >\n'
            '    <allow role="Admin" read_access="true" write_access="true" />\n  </db>\n')
acl += '</databases>\n'
open(f'{W}/env/acl.txt', 'w').write(acl)

open(f'{W}/env/one_tick_config.txt', 'w').write(
    f'DB_LOCATOR.DEFAULT="{W}/env/locator.txt"\n' + '\n'.join(lic) + '\n' +
    f'CSV_FILE_PATH="{W}/data_csv"\nOTQ_FILE_PATH="{W}"\nALLOW_NO_CERTIFICATE=true\nDUMP_PERF_METRICS=ON\n'
    f'ACCESS_CONTROL_FILE="{W}/env/acl.txt"\n')

s = ''
for t in spec['tables']:
    tt, db = t['tick_type'], t['db']
    s += f'[load_{tt}]\nTYPE = GRAPH\nCPU_NUMBER = 1\nSECURITY = LOCAL::{W}/data_csv/{t["csv"]} 0\n'
    s += ('NODE_1 = CSV_FILE_LISTING(FIRST_LINE_IS_TITLE=true,FIELD_DELIMITERS="\',\'",TIME_ASSIGNMENT=TS,'
          f'DISCARD_TIMESTAMP_COLUMN=true,FIELDS="{t["fields"]}")\nNODE_1_EP_PARAMETERS_FLAG = -2\nNODE_1_X = 1057\nNODE_1_Y = 100\n')
    adds = f'string[16] TT="{tt}"' + (',' + t['add'] if t.get('add') else '')
    s += f'NODE_2 = ADD_FIELDS(FIELDS="{adds}")\nNODE_2_EP_PARAMETERS_FLAG = -2\nNODE_2_SOURCE = NODE_1\nNODE_2_X = 1057\nNODE_2_Y = 350\n'
    prev = 'NODE_2'
    if t.get('drop'):
        s += (f'NODE_3 = PASSTHROUGH(FIELDS="{t["drop"]}",DROP_FIELDS=true)\nNODE_3_EP_PARAMETERS_FLAG = -2\n'
              f'NODE_3_SOURCE = NODE_2\nNODE_3_X = 1057\nNODE_3_Y = 600\n')
        prev = 'NODE_3'
    s += (f'ROOT = WRITE_TO_ONETICK_DB(PROPAGATE_TICKS=false,DATABASE={db},DATE={spec["date"]},SYMBOL_NAME_FIELD=SYM,'
          'TICK_TYPE_FIELD=TT,KEEP_SYMBOL_NAME_AND_TICK_TYPE=false,APPEND_MODE=true,OUT_OF_RANGE_TICK_ACTION=EXCEPTION)\n'
          f'ROOT_EP_PARAMETERS_FLAG = -2\nROOT_SOURCE = {prev}\nROOT_X = 1057\nROOT_Y = 850\n\n')
s += f'[_meta]\nfile_version = 1.0\nstart = {spec["date"]}000000000\nend = {nxt}000000000\nTZ = {spec.get("tz", "GMT")}\n'
open(f'{W}/load_data.otq', 'w').write(s)

print('env ready:', W)
print('load each table (CSV must exist in data_csv/), e.g.:')
for t in spec['tables']:
    print(f'  W={W} bash <skill>/scripts/run.sh load_data.otq load_{t["tick_type"]} load_{t["tick_type"]}')
