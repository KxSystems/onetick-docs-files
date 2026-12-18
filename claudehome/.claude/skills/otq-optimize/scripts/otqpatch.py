"""Minimal in-place editor for one [section] of an INI .otq (keeps every other line and the user's layout)."""
import re

BS = chr(92)


class Otq:
    def __init__(self, path):
        self.text = open(path, encoding='latin-1').read()

    def _span(self, sec):
        m = re.search(r'(?m)^\[' + re.escape(sec) + r'\]\r?$', self.text)
        n = re.search(r'(?m)^\[', self.text[m.end():])
        return m.end(), m.end() + (n.start() if n else len(self.text) - m.end())

    def _entries(self, sec):
        """list of (key, start, end) for logical lines (continuations joined) in section"""
        a, b = self._span(sec)
        out, i = [], a
        body = self.text[a:b]
        pos = 0
        lines = body.split('\n')
        cur_start = None
        for ln in lines:
            if cur_start is None:
                cur_start = pos
            pos += len(ln) + 1
            if ln.rstrip('\r').endswith(BS):
                continue
            seg = body[cur_start:pos]
            k = seg.split(' = ', 1)[0].strip() if ' = ' in seg else None
            if k:
                out.append((k, a + cur_start, a + min(pos, len(body))))
            cur_start = None
        return out

    def get(self, sec, key):
        for k, s, e in self._entries(sec):
            if k == key:
                return self.text[s:e].split(' = ', 1)[1].rstrip('\n')
        return None

    def set(self, sec, key, value):
        """replace value of key (first occurrence) or append before section end"""
        for k, s, e in self._entries(sec):
            if k == key:
                self.text = self.text[:s] + f'{key} = {value}\n' + self.text[e:]
                return
        a, b = self._span(sec)
        self.text = self.text[:b] + f'{key} = {value}\n' + self.text[b:]

    def add_node(self, sec, node, ep, source, x, y, comment=None, name=None):
        assert self.get(sec, node) is None, node + ' exists'
        self.set(sec, node, ep)
        if comment:
            self.set(sec, node + '_COMMENT', comment)
        self.set(sec, node + '_EP_PARAMETERS_FLAG', '-2')
        if name:
            self.set(sec, node + '_NAME', name)
        self.set(sec, node + '_SOURCE', ' ' + source)
        self.set(sec, node + '_X', str(x))
        self.set(sec, node + '_Y', str(y))

    def resource(self, sec, node, old, new):
        """in node's SOURCE list, replace source `old` with `new`"""
        v = self.get(sec, node + '_SOURCE')
        parts = v.split()
        assert old in parts, (node, old, parts)
        self.set(sec, node + '_SOURCE', ' ' + ' '.join(new if p == old else p for p in parts))

    def xy(self, sec, node):
        return int(self.get(sec, node + '_X')), int(self.get(sec, node + '_Y'))

    def save(self, path):
        open(path, 'w', encoding='latin-1', newline='').write(self.text)
