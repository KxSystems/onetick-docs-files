"""Synthetic data for example_query.otq (TEST_DB, one symbol TEST1, day from example_tables.json).

Keys line up the way the query joins them: every TRD.ORDER_ID is an ORD.ORDER_ID.
Shape knobs: orders, status updates per order (UPD), fills per order (FILLS).
usage: python example_gen_data.py <work_dir> [orders=20000] [UPD=3] [FILLS=2] [seed=7]
Writes <work_dir>/data_csv/ord.csv and trd.csv, time-sorted (CSV_FILE_LISTING needs that)."""
import sys, os, random, datetime as dt

W = sys.argv[1]
N = int(sys.argv[2]) if len(sys.argv) > 2 else 20000
UPD = int(sys.argv[3]) if len(sys.argv) > 3 else 3
FILLS = int(sys.argv[4]) if len(sys.argv) > 4 else 2
random.seed(int(sys.argv[5]) if len(sys.argv) > 5 else 7)
os.makedirs(f'{W}/data_csv', exist_ok=True)
DAY = dt.datetime(2026, 1, 5, 1, 0, 0)
span = 20 * 3600  # spread over 20 hours of the day (GMT)


def ts(sec):
    t = DAY + dt.timedelta(seconds=sec)
    return t.strftime('%Y%m%d%H%M%S') + '.%03d' % (t.microsecond // 1000)


ords, trds = [], []
for i in range(N):
    oid = 'O%07d' % i
    t0 = random.uniform(0, span - 600)
    px = round(random.uniform(10, 500), 2)
    side = random.choice((0, 1))
    client, trader = 'C%04d' % random.randrange(500), 'TRADER_%03d' % random.randrange(80)
    acct, note = 'ACCT-%06d' % random.randrange(10 ** 6), 'note ' + 'x' * random.randrange(20, 100)
    t = t0
    for st in range(UPD + 1):           # new + status updates; LAST_TICK keeps the last one
        ords.append((t, f'TEST1,{ts(t)},{oid},{client},{side},{px},{random.randrange(1, 100) * 100},{st},{trader},{acct},{note}'))
        t += random.uniform(0.001, 60)
    for f in range(FILLS):
        tf = t0 + random.uniform(0.001, 600)
        trds.append((tf, f'TEST1,{ts(tf)},{oid},T{i:07d}_{f},{round(px + random.uniform(-0.05, 0.05), 2)},'
                         f'{random.randrange(1, 50) * 100},V{random.randrange(8)},CPTY_{random.randrange(300):03d},{note}'))

for name, rows, hdr in (('ord.csv', ords, 'SYM,TS,ORDER_ID,CLIENT,SIDE,LIMIT_PRICE,QTY,STATUS,TRADER,ACCOUNT,NOTE'),
                        ('trd.csv', trds, 'SYM,TS,ORDER_ID,TRADE_ID,PRICE,SIZE,VENUE,COUNTERPARTY,NOTE')):
    rows.sort(key=lambda r: r[0])
    with open(f'{W}/data_csv/{name}', 'w', newline='') as f:
        f.write(hdr + '\n' + '\n'.join(r[1] for r in rows) + '\n')
    print(name, len(rows), 'rows')
