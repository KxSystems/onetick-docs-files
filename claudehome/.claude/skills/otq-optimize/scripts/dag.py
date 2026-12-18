import sys, re
f, sec = sys.argv[1], sys.argv[2]
width = int(sys.argv[3]) if len(sys.argv) > 3 else 400
BS = chr(92)
lines = open(f, encoding='latin-1').read().split('\n')
out = []; buf = ''
for l in lines:
    buf = buf + '\n' + l if buf else l
    if buf.endswith(BS):
        continue
    out.append(buf); buf = ''
cur = None; d = {}
for l in out:
    m = re.match(r'^\[(.*)\]$', l)
    if m:
        cur = m.group(1); continue
    if cur == sec and ' = ' in l:
        k, v = l.split(' = ', 1); d.setdefault(k, []).append(v)
nodes = sorted({k for k in d if re.match(r'^(NODE_\d+|ROOT)$', k)})
skip = ('X', 'Y', 'SOURCE', 'NAME', 'EP_PARAMETERS_FLAG', 'COMMENT')
for n in nodes:
    ep = re.sub(r'\s+', ' ', d[n][0].replace(BS + '\n', ' '))
    src = d.get(n + '_SOURCE', [''])[0].strip()
    nm = d.get(n + '_NAME', [''])[0]
    extra = [f"{k[len(n)+1:]}={'|'.join(v)[:150]}" for k, v in d.items()
             if k.startswith(n + '_') and k[len(n)+1:] not in skip]
    print(f"{n} [{nm}] <- {src} :: {ep[:width]} {' ; '.join(extra)}")
for k in d:
    if not k.startswith('NODE_') and not k.startswith('ROOT'):
        print('#', k, '=', d[k][0][:200])
