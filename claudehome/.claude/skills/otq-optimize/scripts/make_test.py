"""Copy a user's .otq for local testing; the query logic is untouched.
- [_meta] start/end -> the synthetic test day (and TZ if given)
- --replace OLD=NEW: text swaps, e.g. a server-side CSV path -> a local file in <work_dir>/data_csv
- --security SECTION=DB::SYM: add a SECURITY line to a graph that has none
  (measure_perf needs a symbol for unbound branches; tickdb_query does not)
usage: python make_test.py <in.otq> <out.otq> <YYYYMMDD> [--tz GMT] [--replace OLD=NEW ...] [--security SEC=DB::SYM ...]
Check afterwards that the test copy gives the same output as the original on the same data."""
import sys, re, datetime as dt

a = sys.argv[1:]
if len(a) < 3:
    sys.exit(__doc__)
src, dst, day = a[0], a[1], a[2]
opts = {'--tz': [], '--replace': [], '--security': []}
i = 3
while i < len(a):
    opts[a[i]].append(a[i + 1]); i += 2
NL = chr(10)
nxt = (dt.datetime.strptime(day, '%Y%m%d') + dt.timedelta(days=1)).strftime('%Y%m%d')

t = open(src, encoding='latin-1').read()
for r in opts['--replace']:
    old, new = r.split('=', 1)
    if old not in t:
        print('WARNING: not found:', old)
    t = t.replace(old, new)
for s in opts['--security']:
    sec, sym = s.split('=', 1)
    t, n = re.subn(r'(?m)^\[' + re.escape(sec) + r'\]\r?$', '[' + sec + ']' + NL + 'SECURITY = ' + sym + ' 0', t, count=1)
    if not n:
        print('WARNING: no section', sec)
meta = t.index('[_meta]')
m = t[meta:]
m = re.sub(r'(?m)^start = .*$', f'start = {day}000000000', m)
m = re.sub(r'(?m)^end = .*$', f'end = {nxt}000000000', m)
if opts['--tz']:
    m = re.sub(r'(?m)^TZ = .*$', 'TZ = ' + opts['--tz'][0], m)
open(dst, 'w', encoding='latin-1', newline='').write(t[:meta] + m)
print('wrote', dst)
