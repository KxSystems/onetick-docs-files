# OneTick + Python — Practical Reference

A self-contained guide to using Python with OneTick. Covers the three available modules, environment setup, using `.py` files in place of `.otq` files, and ready-to-adapt scripts for both local (`onetick.query`) and cloud REST (`onetick.query_webapi`) access.

---

## 1. The three Python modules

OneTick ships (or distributes via pip) three Python modules. Pick based on whether you have a local OneTick install and how high-level you want the API to feel.

### `onetick.query_webapi`
- **Pure Python over HTTP(S)** to a tick server or tomcat webserver.
- **No OneTick binaries or env vars needed on the client** — just `pip install onetick.query_webapi-*-py3-none-any.whl`.
- Use this for cloud access (e.g. `https://rest.cloud.onetick.com`) or when you don't want to install OneTick locally.

### `onetick.query`
- Creates and runs queries via the local OneTick install.
- Depends on `onetick.core` and `NumPy_OneTickQuery`.
- Lives at `%OMD_HOME%\one_tick\bin\python` (Windows) / equivalent on Linux/macOS.
- Requires the environment setup described below.

### `onetick.py`
- Higher-level, **Pandas-like** API. Released on a faster cadence than core OneTick.
- Lets you express things in native Python expressions and math on tick fields.
- Depends on **either** `onetick.query` **or** `onetick.query_webapi` underneath.

---

## 2. Environment setup (only for `onetick.query` / `onetick.py`)

`onetick.query_webapi` needs none of this. Everything below is for the local-install path.

### Windows
```bat
set ONE_TICK_CONFIG=C:\OMD\client_data\config\one_tick_config.txt
set PATH=C:\OMD\one_market_data\one_tick\bin;%PATH%
set PYTHONPATH=C:\OMD\one_market_data\one_tick\bin\python;C:\OMD\one_market_data\one_tick\bin
```

### Linux
```bash
export ONE_TICK_CONFIG=/home/onetick/OMD/client_data/config/one_tick_config.txt
export LD_LIBRARY_PATH=/home/onetick/OMD/one_market_data/one_tick/bin:$LD_LIBRARY_PATH
export PYTHONPATH=/home/onetick/OMD/one_market_data/one_tick/bin/python:/home/onetick/OMD/one_market_data/one_tick/bin
```

### macOS
Install Python from python.org (homebrew is fine). The Python build must be recent enough to read `DYLD_LIBRARY_PATH` — older macOS Pythons had a bug where `os.environ['DYLD_LIBRARY_PATH']` raised. Quick test:
```python
import os
print(os.environ['DYLD_LIBRARY_PATH'])
```
If that errors, upgrade Python.

```bash
export ONE_TICK_CONFIG=/Users/onetick/OMD/client_data/config/one_tick_config.txt
export DYLD_LIBRARY_PATH=/Users/onetick/OMD/one_market_data/one_tick/bin:/Users/onetick/homebrew/Cellar/python@3.11/3.11.7/Frameworks/Python.framework/Versions/3.11/lib:$DYLD_LIBRARY_PATH
export PYTHONPATH=/Users/onetick/OMD/one_market_data/one_tick/bin/python:/Users/onetick/OMD/one_market_data/one_tick/bin
```

The extra entry on `DYLD_LIBRARY_PATH` is the directory containing `libpython<version>.dylib` (e.g. `libpython3.11.dylib`). Adjust the path to match your Python install.

For supported Python versions per OS / compiler / bitness, consult `compatibility_matrix.html` in the OneTick docs.

---

## 3. `.py` files instead of `.otq` files

You can pass a Python file anywhere an OTQ is expected (the GUI is the only place this doesn't work):

```
-otq_file my_file.py::my_query
```

### Format rules
- Define one or more **global-scope** functions decorated with `@onetick.query.query_creator`.
- Each decorated function must:
  - return an `onetick.query.GraphQuery`,
  - be callable with **no arguments**,
  - live at module scope (not inside another function/class).
- The function name is the query name, unless you pass an explicit name to the decorator: `@otq.query_creator("pass")`.
- To call another query in the same file, use `THIS::query_name`.
- `PYTHONPATH` must include the `onetick.query` module.
- In multithreaded contexts (e.g. `multi_request_from_otq.exe` with `num_threads > 1`), decorated calls are mutually exclusive.

### Where it works
`tickdb_query.exe -otq_file ...`, `multi_request_from_otq.exe`, `JOIN_WITH_QUERY` EP via `otq_name`, etc.

### Simple passthrough
```python
# my_query.py
import datetime
import onetick.query as otq

lib = otq.OneTickLib(None)
st = datetime.datetime(2003, 7, 10, 12, 50, 8)
et = datetime.datetime(2004, 7, 11, 12, 50, 9)


@otq.query_creator("pass")
def create_graph():
    graph = otq.GraphQuery(otq.Passthrough(fields="PRICE").tick_type("TRD"))
    graph.start_time(st).end_time(et).symbols("FULL_DEMO_L1::A")
    return graph
```
Run with: `tickdb_query.exe -otq_file my_query.py::pass`

### One query calling another via `THIS::`
```python
import datetime
import onetick.query as otq

lib = otq.OneTickLib(None)
st = datetime.datetime(2003, 7, 10, 12, 50, 8)
et = datetime.datetime(2004, 7, 11, 12, 50, 9)


@otq.query_creator("initial")
def create_initial_query():
    graph = otq.GraphQuery(
        otq.Passthrough(fields="PRICE")
        >> otq.JoinWithQuery(
            prefix_for_output_ticks="JOINED",
            otq_query="THIS::called",
            otq_query_params='"db=FULL_DEMO_L1"',
        )
        >> otq.FirstTick(num_ticks=10).tick_type("TRD")
    )
    graph.start_time(st).end_time(et).symbols(["FULL_DEMO_L1::AA"])
    return graph


@otq.query_creator("called")
def create_called_query():
    graph = otq.GraphQuery(
        otq.Passthrough() >> otq.FirstTick(num_ticks=10).tick_type("TRD")
    )
    graph.start_time(st).end_time(et).symbols(["$db::A"])
    return graph
```

---

## 4. API differences at a glance

| Thing                  | `onetick.query` (local)                        | `onetick.query_webapi` (HTTP)                              |
|------------------------|------------------------------------------------|------------------------------------------------------------|
| Install                | OneTick install + env vars                     | `pip install onetick.query_webapi-*.whl`                   |
| Init                   | `lib = otq.OneTickLib(None)` (hold reference)  | `access_token = otq.get_access_token(url, id, secret)`     |
| Graph class            | `otq.GraphQuery(pipeline)`                     | `otq.Graph(pipeline)`                                      |
| Time / symbols set on  | the graph (`graph.start_time(...).symbols(...)`) | passed to `otq.run(...)` (`start=`, `end=`, `symbols=`)  |
| Run                    | `otq.run(graph, context="CLOUD2")`             | `otq.run(query, http_address=..., access_token=..., output_mode="pandas", start=..., end=..., timezone=..., symbols=...)` |
| Result access          | `result[sym]` → DataFrame                      | `result.output(sym).data` → DataFrame                      |

EPs (`Passthrough`, `AddField`, `WhereClause`, `ComputeStats`, `JoinWithQuery`, `FirstTick`, …) and the `>>` chaining operator are the **same** on both sides.

---

## 5. Ready-to-use scripts

Both scripts compute VWAP = `SUM(PRICE*SIZE) / SUM(SIZE)` for a list of symbols.

### 5a. Local install — `onetick.query` against a context (e.g. `CLOUD2`)

5-minute buckets. Set `BUCKET_SECS = 0` for a single VWAP per symbol over the whole window.

```python
"""
VWAP query against a OneTick context using onetick.query.

Prereqs (Windows):
    set ONE_TICK_CONFIG=<OMD_ROOT>\\client_data\\config\\one_tick_config.txt
    set PATH=<OT_INSTALL_DIR>\\bin;%PATH%
    set PYTHONPATH=<OT_INSTALL_DIR>\\bin\\python;<OT_INSTALL_DIR>\\bin
"""

import datetime
import onetick.query as otq

CONTEXT     = "CLOUD2"
DATABASE    = "NYSE_TAQ"          # change to a database that exists in your context
TICK_TYPE   = "TRD"
SYMBOLS     = ["AAPL", "MSFT", "GOOGL"]
START_TIME  = datetime.datetime(2024, 1, 5, 9, 30, 0)
END_TIME    = datetime.datetime(2024, 1, 5, 16, 0, 0)
BUCKET_SECS = 300                 # 0 = one bucket for the whole window


def build_vwap_graph():
    pipeline = (
        otq.Passthrough(fields="PRICE,SIZE").tick_type(TICK_TYPE)
        >> otq.AddField(field="PXVOL", value="PRICE*SIZE")
        >> otq.ComputeStats(
            compute="SUM(PXVOL) PXVOL_SUM,SUM(SIZE) SIZE_SUM",
            bucket_interval=BUCKET_SECS,
        )
        >> otq.AddField(field="VWAP", value="PXVOL_SUM/SIZE_SUM")
        >> otq.Passthrough(fields="VWAP,PXVOL_SUM,SIZE_SUM")
    )
    graph = otq.GraphQuery(pipeline)
    graph.start_time(START_TIME)
    graph.end_time(END_TIME)
    graph.symbols([f"{DATABASE}::{s}" for s in SYMBOLS])
    return graph


def main():
    lib = otq.OneTickLib(None)  # reads ONE_TICK_CONFIG; keep reference alive
    graph = build_vwap_graph()
    result = otq.run(graph, context=CONTEXT)

    if not result:
        print("No data. Check DATABASE, TICK_TYPE, symbols and date range.")
        return

    for sym, df in result.items():
        print(f"\n=== {sym}  ({len(df)} rows) ===")
        print(df.head(10).to_string(index=False))


if __name__ == "__main__":
    main()
```

### 5b. Cloud REST — `onetick.query_webapi` against `rest.cloud.onetick.com`

Single VWAP per symbol over the whole window (no bucketing).

```python
"""
VWAP query against OneTick cloud (REST) using onetick.query_webapi.
"""

from datetime import datetime
import onetick.query_webapi as otq

REST_URL         = "https://rest.cloud.onetick.com"
ACCESS_TOKEN_URL = "https://cloud-auth.parent.onetick.com/realms/OMD/protocol/openid-connect/token"
CLIENT_ID        = "[client_id]"
CLIENT_SECRET    = "[client_secret]"

access_token = otq.get_access_token(ACCESS_TOKEN_URL, CLIENT_ID, CLIENT_SECRET)

DATABASE = "US_COMP_SAMPLE"
SYMBOLS  = ["CSCO", "AAPL", "MSFT"]
START    = datetime(2024, 1, 3, 9, 30, 0)
END      = datetime(2024, 1, 3, 16, 0, 0)
TIMEZONE = "America/New_York"


def vwap_query():
    pt        = otq.Passthrough(fields="PRICE,SIZE").tick_type("TRD")
    add_pxvol = otq.AddField(field="PXVOL", value="PRICE*SIZE")
    agg = otq.ComputeStats(
        compute="SUM(PXVOL) PXVOL_SUM,SUM(SIZE) SIZE_SUM",
        bucket_interval=0,            # one bucket for the entire window
    )
    add_vwap  = otq.AddField(field="VWAP", value="PXVOL_SUM/SIZE_SUM")
    keep_cols = otq.Passthrough(fields="VWAP,PXVOL_SUM,SIZE_SUM")
    return otq.Graph(pt >> add_pxvol >> agg >> add_vwap >> keep_cols)


def main():
    query = vwap_query()
    result = otq.run(
        query,
        http_address=REST_URL,
        access_token=access_token,
        output_mode="pandas",
        start=START,
        end=END,
        timezone=TIMEZONE,
        symbols=[f"{DATABASE}::{s}" for s in SYMBOLS],
    )

    for sym in result:
        df = result.output(sym).data
        print(f"\n=== {sym} ===")
        if df is None or df.empty:
            print("(no ticks in window)")
            continue
        print(df.to_string(index=False))


if __name__ == "__main__":
    main()
```

### 5c. Reference: minimal trades pull (`onetick.query_webapi`)

Pulls trades with a filter, no aggregation. Useful as a connectivity smoke test.

```python
from datetime import datetime
import onetick.query_webapi as otq

rest_url         = "https://rest.cloud.onetick.com"
access_token_url = "https://cloud-auth.parent.onetick.com/realms/OMD/protocol/openid-connect/token"
client_id        = "[client_id]"
client_secret    = "[client_secret]"

access_token = otq.get_access_token(access_token_url, client_id, client_secret)


def trades():
    pt         = otq.Passthrough(fields="PRICE,SIZE,EXCHANGE").tick_type("TRD")
    add_value  = otq.AddField(field="TRADED_VALUE", value="PRICE*SIZE")
    filter_on  = otq.WhereClause(where='EXCHANGE="N" and SIZE > 100')
    return otq.Graph(pt >> add_value >> filter_on)


result = otq.run(
    trades(),
    http_address=rest_url,
    access_token=access_token,
    output_mode="pandas",
    start=datetime(2024, 1, 3, 9, 30, 0),
    end=datetime(2024, 1, 3, 9, 31, 0),
    timezone="America/New_York",
    symbols="US_COMP_SAMPLE::CSCO",
)

for sym in result:
    print(result.output(sym).data)
```

---

## 6. Common gotchas

- **`onetick.query_webapi` needs no env vars.** If a teammate is fighting `PATH` / `PYTHONPATH`, ask whether they actually need the local module — switching to webapi is often the fastest fix.
- **Hold the `OneTickLib` reference.** `lib = otq.OneTickLib(None)` must stay alive for the lifetime of any local query work.
- **Context vs database.** `CLOUD2` (or whatever) is the **context** (a tick-server alias from `one_tick_config.txt`). Inside that context you still need a real **database** name — tools like `list_databases` aren't always exposed, so you may need to ask your admin or check the OneTick GUI.
- **Symbol format is `DATABASE::SYMBOL`.** E.g. `US_COMP_SAMPLE::CSCO`. Forgetting the `DATABASE::` prefix is a common cause of "Empty query list" / no-data results.
- **`bucket_interval=0`** in `ComputeStats` means one bucket spanning the whole window — handy for a single aggregate per symbol.
- **macOS `DYLD_LIBRARY_PATH` quirk:** older Python builds can't read this env var, breaking the local module. Use a recent python.org / homebrew Python.
- **`.py` query files** can do almost everything `.otq` files can — the only call-out is they don't open in the GUI.

---

*Build context: docs sourced from OneTick rel_20260420_initial.*
