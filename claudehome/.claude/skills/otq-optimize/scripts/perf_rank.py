"""Rank EPs of measure_perf summaries by memory each EP holds itself (unreleased_memory).
usage: python perf_rank.py perf_before.txt [perf_after.txt] [top=25]
peak_allocated_memory is inherited along a chain, so it points at chains, not at the culprit."""
import sys
def load(f):
    out = {}
    for blk in open(f).read().split('\nindex,')[1:]:
        lines = ('index,' + blk).splitlines(); hdr = lines[0].split(',')
        if 'tag' not in hdr: continue          # presort tables have another header
        for l in lines[1:]:
            p = l.split(',')
            if len(p) != len(hdr): break
            r = dict(zip(hdr, p)); out.setdefault(r['tag'] + ':' + r['EP_name'], []).append(r)
    return out
args = [a for a in sys.argv[1:] if not a.isdigit()]
top = int(next((a for a in sys.argv[1:] if a.isdigit()), 25))
d = [load(f) for f in args]
keys = set().union(*d)
g = lambda x, k, f: sum(int(r[f]) for r in x.get(k, []))
print('%-28s' % 'tag:EP' + ''.join('%12s %10s' % ('held_MB#%d' % i, 'acc#%d' % i) for i in range(len(d))))
for k in sorted(keys, key=lambda k: -g(d[0], k, 'unreleased_memory'))[:top]:
    print('%-28s' % k + ''.join('%12.1f %10d' % (g(x, k, 'unreleased_memory') / 1e6, g(x, k, 'max_accumulated_ticks_count')) for x in d))
print('%-28s' % 'TOTAL' + ''.join('%12.1f %10s' % (sum(g(x, k, 'unreleased_memory') for k in keys) / 1e6, '') for x in d))
