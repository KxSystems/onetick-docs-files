"""Memory optimization steps for example_query.otq::Report (a template for real queries).
Edits a copy in place with otqpatch (user layout kept, new nodes placed beside their sink, each with a
_COMMENT). Numbered steps so each can be tested alone with run.sh + cmp.sh.
usage: python example_optimize.py <in.otq> <out.otq> [steps, e.g. 1,2]
(run with scripts/ on the path: PYTHONPATH=<skill>/scripts)"""
import sys
from otqpatch import Otq

src, dst = sys.argv[1], sys.argv[2]
steps = set(sys.argv[3].split(',')) if len(sys.argv) > 3 else {'1', '2'}
o = Otq(src)
S = 'Report'
TAG = 'memopt: '


def before(sec, sink, old_src, node, ep, comment, dx=-260, dy=-60, name=None):
    """insert `node` on the edge old_src -> sink.
    A JOIN sink matches its inputs by node NAME: the inserted node takes the old source's name."""
    if name is None:
        name = o.get(sec, old_src + '_NAME')
    x, y = o.xy(sec, sink)
    o.add_node(sec, node, ep, old_src, x + dx, y + dy, TAG + comment, name)
    o.resource(sec, sink, old_src, node)


# 1. LAST_TICK(GROUP_BY=ORDER_ID) keeps one whole ORD tick (11 fields, ~250 bytes of strings) per order
#    for the whole query. Only ORDER_ID, CLIENT, LIMIT_PRICE are used after it (join key + ROOT TABLE).
#    NODE_1 has no _NAME, and the sink is LAST_TICK (not a JOIN), so no name is needed here.
if '1' in steps:
    before(S, 'NODE_2', 'NODE_1', 'NODE_5', 'PASSTHROUGH(FIELDS="ORDER_ID,CLIENT,LIMIT_PRICE")',
           'LAST_TICK below keeps one tick per ORDER_ID; only these 3 fields are used later.')

# 2. The keyed JOIN (no time condition) keeps every TRD tick for the whole query.
#    Only ORDER_ID (key), PRICE, SIZE are used after it. NODE_5 is inserted before a JOIN input, so it
#    inherits NODE_3's _NAME (TRD); without it the JOIN fails with ERR_02293490IEWSO.
if '2' in steps:
    before(S, 'NODE_4', 'NODE_3', 'NODE_6', 'PASSTHROUGH(FIELDS="ORDER_ID,PRICE,SIZE")',
           'keyed JOIN stores all fills; only key + 2 fields are used after it.', dx=260)

o.save(dst)
print('wrote', dst, 'steps', sorted(steps))
