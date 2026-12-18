# OneTick `.otq`-Building Event Processor Retrieval: Postgres/pgvector Setup for AI Agents

Purpose: give an AI agent building or editing `.otq` files a retrieval-grounded set of
Event Processor docs to query instead of guessing at EP parameters or file-format syntax.
This complements, it does not replace, `OTQ_FORMAT_NOTES.md` and `EP_CATALOG.md` in this
folder -- those are still the right things for a human (or an agent with plain file access)
to read directly. This setup is for the case where an agent talks to the EP docs over a
retrieval API instead of reading files, e.g. a RAG tool call, a chat-with-your-docs service,
or a coding agent with a vector-search tool but no filesystem access to this repo.

## What's in the retrieval store

| Source | Files | Chunks (approx) | Content |
|---|---|---|---|
| `ep_docs/*.md` (top-level + `DB/`, `ML/`, `OM/`, `OMD/`, `HELPER/`, `LICENSE/`, `SCHEDULER/`, `TEXT/`) | 279 | ~450 | One file per real Event Processor: type, description, parameters, doc-cited examples. Generated from `ep_guide/EP/*.htm` by `tools/generate_ep_docs.py`. |
| `ep_docs/_reference/*.md` | 33 | ~90 | Shared parameter/concept pages EPs point to (`AggregationParams`, `FilterParams`, `TickTypes`, `Pseudo-fields`, `StateVariables`, ...) -- necessary because e.g. every Aggregation EP's own page just lists parameter *names*; the actual parameter semantics live in `AggregationParams.md`. |
| `OTQ_FORMAT_NOTES.md` | 1 | ~22 | The `.otq` file-format spec itself (INI structure, `TYPE = GRAPH`/`CHAIN`/`SQL`/`PER_TICK_SCRIPT`, node wiring, bound/unbound symbols, provenance tiers) -- this is what actually teaches an agent how to *assemble* EPs into a valid file, which no single EP page covers. |
| `EP_CATALOG.md` | 1 | ~2 | The full EP name index, so an agent can confirm an EP exists before citing it. |

**Not included yet** (can be added later by extending `SOURCES` in `ep_ingest.py` -- see
"Extending the retrieval store" below): the 49 example `.otq` files in this folder, the ~90
official example `.otq` files under `docs\otqs\`, and the other large reference docs in
`kb\ep\` (`ONETICK_DOCS_REFERENCE.md`, `onetick-normconfig-guide_1.md`). Kept out of scope for this pass since the ask was
specifically the EP catalog + otq-building guide.

## Architecture

```
 ep_docs/*.md, OTQ_FORMAT_NOTES.md, EP_CATALOG.md
              |
              v  tools/ep_ingest.py  (chunk -> embed -> upsert)
              |
     Postgres + pgvector: onetick_ep_chunks table
              |
              v  tools/ep_query.py, or an agent's own retrieval tool call
      top-K relevant chunks, cosine-ranked
              |
              v
      agent prompt context for "build/edit this .otq file"
```

Each `ep_docs/*.md` file is small enough (median well under 3KB) to usually be a single
chunk -- there's no benefit to splitting an EP's own parameter list across chunks, and doing
so would just force the agent to retrieve twice to see one EP's full picture. Large files
(`OTQ_FORMAT_NOTES.md`, `PER_TICK_SCRIPT.md`, some `_reference/` pages) are split on `## `
heading boundaries, then further split with a 300-character overlap if a single section
still exceeds ~3000 characters (~750 tokens) -- see `MAX_CHUNK_CHARS`/`CHUNK_OVERLAP_CHARS`
in `tools/ep_ingest.py`.

## Environment reality check on this machine (done 2026-09-01)

Before picking a setup path I checked what's actually available here, so the steps below
are verified against this machine rather than generic:

| Option | Status here |
|---|---|
| Docker | Not installed (`docker` not found). |
| Native Postgres on Windows | Not installed (no `psql`, no Postgres service). |
| WSL2 | Registered but **not usable** -- `wsl --status` reports the Virtual Machine Platform Windows feature isn't enabled / virtualization isn't available. Don't try to fix this just for this task; it may require a BIOS-level change on a machine that could be a VM itself. |
| WSL1 "Ubuntu" (20.04.6 LTS) | **Already installed and working.** Confirmed it starts, has `apt`/`git`/`build-essential` already present, and has outbound internet access (`curl https://www.postgresql.org` → 200). |

Given that, **WSL1 Ubuntu is the path of least resistance**: no BIOS/virtualization changes,
no Docker Desktop install, and Postgres 12 + pgvector build cleanly there. (Postgres 12 is
older than the "14+" suggested above, but pgvector supports it fine and the exact version
doesn't matter for this use case.) The commands below are the exact package names/versions
I confirmed exist in Ubuntu 20.04's default repos (`apt-cache show`) -- I did not run the
installs myself, only verified availability, per your earlier answer that you'd do the
actual install/run.

If you later get Docker or a native Postgres instead, the "Alternative" section at the
bottom still applies -- only the Postgres/pgvector install step changes, everything from
schema creation onward is identical.

## Step-by-step setup (WSL1 Ubuntu)

Run these from a Windows terminal (PowerShell or this Bash tool) unless a step says
"inside WSL".

**1. Open a shell inside the existing WSL Ubuntu distro:**
```
wsl -d Ubuntu
```
Everything from here on runs inside that WSL shell. Windows drives are reachable under
`/mnt/<drive letter>/`, e.g. a project in `C:\onetick_work` is at `/mnt/c/onetick_work/` (`<PROJECT>` below).

**2. Install Postgres, its dev headers (needed to build pgvector), and Python tooling:**
```bash
sudo apt update
sudo apt install -y postgresql-12 postgresql-server-dev-12 python3-pip python3-venv libpq-dev git build-essential
```
(`git` and `build-essential` are already present on this machine's WSL image, but the
command is harmless to repeat.)

**3. Start Postgres** (WSL1 has no systemd, so use the SysV `service` command, not
`systemctl`):
```bash
sudo service postgresql start
```
You'll need to repeat this one command each time you restart the WSL distro (`wsl --shutdown`
or a Windows reboot stops it) -- it does not persist as an auto-starting service under WSL1.

**4. Build and install pgvector from source** (no prebuilt package for Ubuntu 20.04's
default Postgres 12, so this is the standard pgvector install method -- it's a small C
extension, this takes well under a minute):
```bash
cd /tmp
git clone --branch v0.7.4 https://github.com/pgvector/pgvector.git
cd pgvector
make
sudo make install
```

**5. Create the database user/database and load the schema:**
```bash
sudo -u postgres createuser --superuser "$USER"   # lets your WSL user run createdb/psql without sudo
sudo -u postgres createdb onetick_ep
psql -d onetick_ep -f <PROJECT>/tools/ep_schema.sql
```
If `CREATE EXTENSION vector;` (inside `ep_schema.sql`) fails here, pgvector didn't install
where this Postgres looks for extensions -- re-check step 4's `make install` output for
errors, and confirm `pg_config` on your PATH is the Postgres-12 one (`which pg_config`
should point under `/usr/lib/postgresql/12/bin/`).

**6. Set up a Python virtual environment and install the ingestion dependencies:**
```bash
cd <PROJECT>/tools
python3 -m venv .venv
source .venv/bin/activate
pip install -r requirements.txt
```
This installs `sentence-transformers`, which pulls in PyTorch -- expect this one to take a
few minutes and download a few hundred MB. The embedding model itself (~80MB) downloads on
first use in step 8, not during `pip install`.

**7. Dry run -- confirms chunking works before touching the database or downloading the
embedding model:**
```bash
python ep_ingest.py --dry-run
```
Expect output like `Collected 569 chunks from 314 files` (already verified this exact
command works, both on Windows Python and on this WSL's Python 3.8).

**8. Real ingest** (first run downloads the embedding model, so it'll be slower than
later re-runs):
```bash
export EP_PG_DSN="postgresql://$USER@localhost:5432/onetick_ep"
python ep_ingest.py
```

**9. Try a retrieval query:**
```bash
python ep_query.py "how do I select the ELSE branch of a WHERE_CLAUSE node"
python ep_query.py --kind event_processor --top-k 4 "trailing N-day simple moving average without PER_TICK_SCRIPT"
```

**Next time you come back** (new WSL session), you only need to redo the things that don't
persist: `sudo service postgresql start` (step 3) and `source .venv/bin/activate` (from
step 6, inside `tools/`) -- the database, schema, pgvector extension, and installed packages
all persist inside the WSL filesystem.

## Alternative: Docker or native Postgres

If you later install Docker Desktop or a native Windows Postgres instead of using WSL,
replace steps 1-5 above with:
```bash
docker run -d --name onetick-ep -e POSTGRES_PASSWORD=postgres -p 5432:5432 pgvector/pgvector:pg16
psql -h localhost -U postgres -d postgres -c "CREATE DATABASE onetick_ep;"
psql -h localhost -U postgres -d onetick_ep -f tools/ep_schema.sql
```
and run steps 6-9 from a normal Windows Python environment instead of inside WSL (adjust
`EP_PG_DSN` to `postgresql://postgres:postgres@localhost:5432/onetick_ep`).

Re-running `ep_ingest.py` after editing any source file is safe and incremental: it hashes
each chunk's content, only re-embeds chunks that actually changed, and removes rows for
chunks/files that no longer exist (see `upsert()` in `ep_ingest.py`).

## Schema

See `tools/ep_schema.sql` for the authoritative DDL. Summary:

```sql
onetick_ep_chunks (
    id, doc_path, doc_title, kind, category,
    chunk_index, chunk_count, content, content_hash,
    embedding VECTOR(384),   -- dimension must match your chosen embedder
    metadata JSONB, updated_at
)
```

`kind` is one of `event_processor`, `reference`, `guide` -- lets an agent restrict a search
(e.g. "only search EP docs, not the format guide") via `ep_query.py --kind event_processor`.
`category` carries the EP's own `Type:` field (Aggregation, Filter, Join, Transformer, ...)
for further filtering.

## Retrieval pattern for an agent building an `.otq` file

A reasonable tool-call pattern for an agent:

1. Query the retrieval store with the user's intent in plain language (e.g. "join trades to
   the prevailing quote with a 15ms lookback").
2. From the returned chunks, identify the EP(s) involved (here: `JOIN` or
   `TRD_QUOTE_JOIN`, from their `ep_docs/*.md` chunks) and the file-format mechanics needed
   to wire them up (from the `OTQ_FORMAT_NOTES.md` chunks -- node naming requirements,
   `TYPE = GRAPH` vs `CHAIN`, etc.).
3. Draft the `.otq` section using the exact parameter names/types the retrieved chunks
   named -- not from the model's own training-data memory of OneTick, which is exactly the
   failure mode `OTQ_FORMAT_NOTES.md`'s provenance-tiers framing (its opening section) was
   written to guard against.
4. If a needed EP or parameter didn't show up in retrieval, query again more specifically
   (e.g. by exact EP name) before falling back to judgment -- `EP_CATALOG.md`'s full name
   list is in the retrieval store precisely so an agent can confirm an EP exists rather than
   guess a plausible-sounding name.

## Swapping the embedding model

Default is `LocalEmbedder` (`sentence-transformers/all-MiniLM-L6-v2`, 384-dim, runs
offline). To use OpenAI's `text-embedding-3-small` (1536-dim) instead:

1. `pip install openai`, set `OPENAI_API_KEY`.
2. Edit `ep_schema.sql`: change `VECTOR(384)` to `VECTOR(1536)`, then re-run it (or
   `ALTER TABLE onetick_ep_chunks ALTER COLUMN embedding TYPE VECTOR(1536)` -- note this
   invalidates any already-ingested embeddings, since dimensions must match uniformly).
3. Run `ep_ingest.py --embedder openai` / `ep_query.py --embedder openai` (or set
   `EP_EMBEDDER=openai`).

Do not mix dimensions in the same table -- pgvector requires a fixed dimension per column,
and comparing a 384-dim query vector against 1536-dim rows (or vice versa) will error.

## Extending the retrieval store

To add another corpus (e.g. the `docs\otqs\*.otq` official examples, or
`ONETICK_DOCS_REFERENCE.md`), add it to `STANDALONE_SOURCES` or write a small loop mirroring
the `ep_docs` walk in `collect_chunks()` (`tools/ep_ingest.py`). Give `.otq` example files a
`kind` of e.g. `'otq_example'` so `ep_query.py --kind` can still filter them out when an
agent wants EP semantics rather than worked examples, or in when it explicitly wants a
worked example to pattern-match against.

## Regenerating `ep_docs/` after a OneTick docs upgrade

If the OneTick install at `<OT_INSTALL_DIR>\docs\ep_guide\EP` is upgraded
(new EPs, changed parameters), regenerate the per-EP markdown and re-ingest:

```bash
cd tools
python generate_ep_docs.py   # overwrites ep_docs/ from the current .htm pages
python ep_ingest.py          # incremental -- only changed/new/removed chunks touch the DB
```
