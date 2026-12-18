# Splitting for the MCP server

This file is about 3 MB (~750k tokens). No model can read it whole, but every part starts with a stable `<a id="...">` anchor, so it splits cleanly into small chunks that a OneTick MCP server can serve one at a time. The steps below were tested on this file.

## What you end up with

```
<KB_DIR>\
  index.json            # one entry per chunk: id, part, title, chars, file
  chunks\<id>.md        # one EP, one reference page, one SQL section, one query file, one guide ...
```

| Anchor prefix | Part | One chunk is |
|---|---|---|
| `build-guide`, `splitting` | guide | Part 1 / Appendix B |
| `sql`, `sql-*` | sql | the SQL quick guide, one official SQL page |
| `cook-*` | cookbook | one cookbook group (heading + text) or one query file |
| `event-processors` | ep_index | the table of all EPs (name, category, type, usage count) |
| `ep-*` | ep | one EP page |
| `ref-*` | reference | one shared reference page (logical expressions, built-ins, ...) |
| `examples`, `examples-*` | example | the index of shipped examples, one shipped `.otq` |
| `other-*` | workspace_otq | one other workspace `.otq` |
| `kb-*` | knowledge | one knowledge-base guide |

A chunk longer than 40,000 characters (~10k tokens) is cut again at its own headings, or between lines (for example between table rows) when there is no heading. It is never cut inside a code block. Those pieces are numbered `<id>~1`, `<id>~2`, ....

## Step 1: split

Save as `<WORK_DIR>\tools\split_reference_for_mcp.py` and run it after each rebuild:

```
python split_reference_for_mcp.py <path>\OneTick_Reference_v2.md <KB_DIR>
```

```python
#!/usr/bin/env python3
"""Split OneTick_Reference_v2.md at its <a id> anchors into chunks + index.json for the MCP server."""
import json
import os
import re
import shutil
import sys

SRC, OUT = sys.argv[1], sys.argv[2]
MAX_CHARS = 40_000
PARTS = [("build-guide", "guide"), ("splitting", "guide"), ("sql", "sql"), ("cook", "cookbook"),
         ("event-processors", "ep_index"), ("ep-reference-pages", "reference"), ("ep-", "ep"), ("ref-", "reference"),
         ("examples", "example"), ("other-", "workspace_otq"), ("knowledge", "knowledge"), ("kb-", "knowledge")]
ANCHOR = re.compile(r'^<a id="([^"]+)"></a>$')
HEADING = re.compile(r"^#{2,6} (.+)$")


def part_of(cid):
    return next((p for prefix, p in PARTS if cid.startswith(prefix)), "other")


def title_of(lines):
    return next((m.group(1).strip() for l in lines if (m := HEADING.match(l))), "")


def cut(lines):
    """Split an oversized chunk at headings outside code fences."""
    pieces, cur, size, fenced = [], [], 0, False
    for l in lines:
        if l.startswith(("`" * 3, "~" * 3)):
            fenced = not fenced
        at_heading = HEADING.match(l) and size > MAX_CHARS // 4
        if not fenced and cur and (at_heading or size > MAX_CHARS):   # hard cap: cut between lines (table rows)
            pieces.append(cur)
            cur, size = [], 0
        cur.append(l)
        size += len(l) + 1
    return pieces + [cur] if cur else pieces


chunks, cid, buf = [], "contents", []
for line in open(SRC, encoding="utf-8").read().split("\n"):
    m = ANCHOR.match(line)
    if m:
        chunks.append((cid, buf))
        cid, buf = m.group(1), []
    else:
        buf.append(line)
chunks.append((cid, buf))

shutil.rmtree(OUT, ignore_errors=True)
os.makedirs(os.path.join(OUT, "chunks"))
index = []
for cid, lines in chunks:
    text = "\n".join(lines).strip()
    if not text:
        continue
    pieces = [lines] if len(text) <= MAX_CHARS else cut(lines)
    for n, piece in enumerate(pieces, 1):
        pid = cid if len(pieces) == 1 else f"{cid}~{n}"
        body = "\n".join(piece).strip()
        fname = re.sub(r"[^A-Za-z0-9_.-]", "_", pid) + ".md"
        with open(os.path.join(OUT, "chunks", fname), "w", encoding="utf-8") as f:
            f.write(body + "\n")
        index.append({"id": pid, "part": part_of(cid), "title": title_of(piece) or pid,
                      "chars": len(body), "file": fname})
with open(os.path.join(OUT, "index.json"), "w", encoding="utf-8") as f:
    json.dump(index, f, indent=0)
print(f"{len(index)} chunks, largest {max(c['chars'] for c in index)} chars -> {OUT}")
```

## Step 2: add four tools to `server.py`

Add these lines under the configuration block:

```python
KB_DIR = os.environ.get("ONETICK_KB_DIR", r"<KB_DIR>")


def kb_load():
    with open(os.path.join(KB_DIR, "index.json"), encoding="utf-8") as f:
        index = json.load(f)
    return {c["id"]: c for c in index}


def kb_text(entry):
    with open(os.path.join(KB_DIR, "chunks", entry["file"]), encoding="utf-8") as f:
        return f.read()


KB = kb_load() if os.path.isfile(os.path.join(KB_DIR, "index.json")) else {}
```

Add these to the list in `list_tools()`:

```python
        types.Tool(
            name="kb_guide",
            description=("OneTick query-building guide. Call FIRST before writing or fixing an .otq or OneTick SQL: "
                         "topic 'otq' = file anatomy, building blocks, pitfalls, workflow; 'sql' = SQL rules and verified examples."),
            inputSchema={"type": "object", "properties": {
                "topic": {"type": "string", "enum": ["otq", "sql"], "default": "otq"}}},
        ),
        types.Tool(
            name="kb_list",
            description=("List OneTick knowledge chunks (id, title, size). part: guide, sql, cookbook, ep_index, ep, "
                         "reference, example, workspace_otq, knowledge. Optional query filters by id/title substring."),
            inputSchema={"type": "object", "properties": {
                "part": {"type": "string"}, "query": {"type": "string"},
                "limit": {"type": "integer", "default": 50}}},
        ),
        types.Tool(
            name="kb_get",
            description=("Get one chunk by id, e.g. 'ep-compute' (EP page), 'ref-logicalexpressions', 'sql-sql~3', "
                         "'cook-nvda-direction-otq', 'examples-join-examples-otq', 'event-processors' (EP table)."),
            inputSchema={"type": "object", "properties": {"id": {"type": "string"}}, "required": ["id"]},
        ),
        types.Tool(
            name="kb_search",
            description="Keyword search over all OneTick chunks (EPs, references, SQL docs, queries, guides). Returns best ids with a snippet.",
            inputSchema={"type": "object", "properties": {
                "text": {"type": "string"}, "part": {"type": "string"},
                "limit": {"type": "integer", "default": 8}}, "required": ["text"]},
        ),
```

Add these branches to `call_tool()` before the final `else`:

```python
    elif name in ("kb_guide", "kb_list", "kb_get", "kb_search"):
        if not KB:
            return [types.TextContent(type="text", text=f"ERROR: no index.json in {KB_DIR}; run split_reference_for_mcp.py")]
        if name == "kb_guide":
            cid = "build-guide" if arguments.get("topic", "otq") == "otq" else "sql"
            return [types.TextContent(type="text", text=kb_text(KB[cid]))]
        if name == "kb_get":
            entry = KB.get(arguments["id"])
            if not entry:
                key = re.sub(r"[^a-z0-9]+", "-", arguments["id"].lower()).strip("-")
                near = [i for i in KB if key in i][:20]
                return [types.TextContent(type="text", text=f"Unknown id. Close matches: {near}")]
            return [types.TextContent(type="text", text=kb_text(entry))]
        part = arguments.get("part")
        rows = [c for c in KB.values() if not part or c["part"] == part]
        if name == "kb_list":
            q = (arguments.get("query") or "").lower()
            rows = [c for c in rows if q in c["id"].lower() or q in c["title"].lower()][:arguments.get("limit", 50)]
            return [types.TextContent(type="text", text="\n".join(f'{c["id"]} | {c["title"]} | {c["chars"]}' for c in rows))]
        words = [w for w in re.findall(r"\w+", arguments["text"].lower()) if len(w) > 1]
        scored = []
        for c in rows:
            body = kb_text(c).lower()
            score = sum(body.count(w) for w in words) + 20 * sum(w in c["id"].lower() or w in c["title"].lower() for w in words)
            if score:
                i = max(0, body.find(words[0]) - 80) if words else 0
                scored.append((score, c["id"], c["title"], " ".join(body[i:i + 240].split())))
        scored.sort(reverse=True)
        return [types.TextContent(type="text", text="\n".join(
            f"{s} | {i} | {t} | {snip}" for s, i, t, snip in scored[:arguments.get("limit", 8)]))]
```

`server.py` already imports `json` and `os`. Add `import re` at the top.

## Step 3: point Claude Desktop at it

In `claude_desktop_config.json`, add one variable to the existing `onetick` server, then restart Claude Desktop:

```json
"env": {
  "OTQ_PATH": "<OT_INSTALL_DIR>/bin/tickdb_query.exe",
  "ONETICK_KB_DIR": "<KB_DIR>"
}
```

## Step 4: tell the model how to use it

Put this in the project instructions (or the server's `instructions`):

> For OneTick work, call `kb_guide` first ('otq' or 'sql'). Before using an EP, read its page with `kb_get('ep-<name>')`, never guess parameters. Find a similar existing query with `kb_search` or `kb_list(part='cookbook')` and start from it. Probe the schema with a `FIRST_TICK(NUM_TICKS=3)` run before writing logic. Write with `write_otq_file`, run with `run_otq_file`, and on error check the pitfalls in `kb_guide`.

## Optional: semantic search

For questions in plain language ("how do I get the prevailing quote for each trade"), load `chunks/*.md` into Postgres/pgvector as described in [EP retrieval with Postgres/pgvector](#kb-ep-agent-setup) (`tools/ep_ingest.py`, `ep_schema.sql`, `ep_query.py`). Then make `kb_search` query the embeddings instead of counting keywords. Use the same chunk ids so that `kb_get` keeps working.

## Keeping it current

1. Add or change queries, or edit `docs_src/*.md` and the `COOKBOOK` / `KNOWLEDGE` lists in `build_onetick_reference_v2.py`.
2. Rebuild `OneTick_Reference_v2.md` (command at the top of the generator).
3. Run `split_reference_for_mcp.py` again and restart the MCP server.
