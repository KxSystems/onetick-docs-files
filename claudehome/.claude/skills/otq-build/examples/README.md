# OneTick query examples

Each example is one `.md` file that explains a query, plus the runnable query in [`otq/`](otq/).
Each `.md` file covers: what the query does, the graph, how each node works, how to run it,
how to adapt it, and known gotchas.

Official OneTick documentation:
https://docs.cloud.onetick.com/omd_docs/resources/docs_latest/docs/index.html
EP reference in this package: [`../../../../kb/ep/ep_docs/`](../../../../kb/ep/ep_docs/) (one file per EP).

## Before you run anything

- **Contexts and databases are yours to set up.** The examples use database names such as
  `DEMO_L1`, `US_COMP`, `NASDAQ`, `CME_FEED`, `NYMEX` and `TRAIN_A_PRL_TRD`, plus `<CONTEXT>` as
  a placeholder. You, or your Claude Code session, must create and configure the OneTick
  context(s) and point the examples at databases, symbols, tick types and dates that exist in
  your environment. Start with [01](01_show_db_list.md) and [02](02_find_db_symbols.md) to see
  what you have.
- **There is no sample output.** Each "Sample output" section is a placeholder. Run the query
  against your own data, or let your Claude Code session run it and fill the section in.
- **Command line.** The examples run with `tickdb_query`:
  ```
  tickdb_query -context <CONTEXT> -otq_file "otq/<FILE>.otq::<GRAPH>" \
      -s 20031201093000 -e 20031201160000 -timezone EST5EDT -readable_time true
  ```
  Use the `YYYYMMDDHHMMSS` form for `-s`/`-e`. Without `-timezone`, `-readable_time` prints times
  in the machine's local time zone. Pass `$PARAMETERS` with `-otq_params NAME=value,...`.
- **Queries that call other `.otq` files** (`OTQ_FILES` in SQL, nested queries) use relative
  file names. Run them from the `otq/` folder, or add that folder to `OTQ_FILE_PATH`.
- **[05](05_filter_and_write_to_db.md) writes data** to a database. Point it at a test database.

## Index

### Basics: discovery and filtering
| # | Example | Shows |
|---|---|---|
| 01 | [List databases](01_show_db_list.md) | `SHOW_DB_LIST` |
| 02 | [List symbols in a database](02_find_db_symbols.md) | `FIND_DB_SYMBOLS` |
| 03 | [Last N ticks](03_last_n_ticks.md) | `LAST_TICK` |
| 04 | [Filter one stream and merge with another](04_where_clause_branches.md) | `WHERE_CLAUSE` IF/ELSE branches, `MERGE` |
| 05 | [Filter trades and write to a database](05_filter_and_write_to_db.md) | `WRITE_TO_ONETICK_DB` |

### Bars and buckets
| # | Example | Shows |
|---|---|---|
| 06 | [OHLCV bars](06_ohlcv_bars.md) | `COMPUTE` with `FIRST/HIGH/LOW/LAST/SUM`, `RENAME_FIELDS` |
| 07 | [VWAP and TWAP per minute and per volume bucket](07_vwap_time_and_volume_buckets.md) | `VWAP`, `TW_AVERAGE`, `PER_TICK_SCRIPT` |
| 08 | [Constant-volume buckets](08_constant_volume_buckets.md) | `PER_TICK_SCRIPT` + flexible buckets |

### Multiple symbols
| # | Example | Shows |
|---|---|---|
| 09 | [Merge two symbols into one stream](09_merge_bound_symbols.md) | `MERGE` with bound symbols |
| 10 | [Two-stage query: find symbols, then query them](10_two_stage_bound_unbound_symbols.md) | `eval()` symbol list, bound vs unbound |

### Trade/quote joins
| # | Example | Shows |
|---|---|---|
| 11 | [As-of trade/quote join in SQL](11_sql_asof_trade_quote_join.md) | `SAMETIME_AS_EXISTING` |
| 12 | [Join on exact timestamp](12_trd_qte_exact_time_join.md) | `JOIN` |
| 13 | [Exact-time quote, else prevailing quote](13_prevailing_quote_prefer_exact.md) | `TRD_QUOTE_JOIN`, `COALESCE` |

### Signals and analytics
| # | Example | Shows |
|---|---|---|
| 20 | [Moving-average crossover (simple)](20_ma_crossover_sma.md) | sliding `AVERAGE` |
| 21 | [Moving-average crossover (exponential)](21_ma_crossover_ema.md) | state in `PER_TICK_SCRIPT` |
| 22 | [Next-bar direction from NBBO features](22_nbbo_next_bar_direction.md) | imbalance, microprice, hit rate |
| 23 | [Huge trades](23_huge_trades.md) | `JOIN_WITH_AGGREGATED_WINDOW` for the day's average |
| 24 | [Huge-trade price impact](24_huge_trade_impact.md) | look-ahead join (goes last) |

### Order book
| # | Example | Shows |
|---|---|---|
| 25 | [Top of book every minute](25_cme_top_of_book_1min.md) | `OB_SNAPSHOT` |
| 26 | [Consolidated book over two symbols](26_consolidated_book_two_symbols.md) | `ROOT_BIND_SECURITY` |
| 27 | [Book stats over the 10 s before each trade](27_ob_jwaw_window_stats.md) | `OB_SNAPSHOT_FLAT` + `JOIN_WITH_AGGREGATED_WINDOW` |
| 28 | [Cancelled orders vs trade price](28_cancelled_orders_vs_trade_price.md) | `OB_SUMMARY`, tick sets |

### Real-time simulation (CEP)
| # | Example | Shows |
|---|---|---|
| 29 | [Minimal CEP simulation](29_cep_simulator_basic.md) | `CEP_SIMULATOR` |
| 30 | [Live huge-trade alert](30_huge_trades_cep_alert.md) | CEP without look-ahead |

### Surveillance
| # | Example | Shows |
|---|---|---|
| 31 | [Phantom liquidity (spoofing) screen](31_phantom_liquidity_screen.md) | order lifecycle on an order-level book |
| 32 | [Phantom liquidity in SQL](32_phantom_liquidity_sql.md) | SQL window functions over `OTQ_FILES` |

### OneTick SQL
| # | Example | Shows |
|---|---|---|
| 40 | [SQL vs graph: bars, VWAP, moving average](40_sql_vs_graph_bars_and_vwap.md) | `time_bucket`, `first()/last()` |
| 41 | [SQL vs graph: GROUP BY and top-N](41_sql_vs_graph_group_by_and_top_n.md) | `GROUP BY`, `ORDER BY ... LIMIT` |
| 42 | [SQL basics: select, aggregate, as-of join](42_sql_select_aggregate_asof_join.md) | symbol/time conditions, as-of join |
| 43 | [SQL vs graph: monthly average close](43_sql_vs_graph_monthly_average_close.md) | `YEAR()/MONTH()` grouping |
| 44 | [SQL inside an OTQ](44_sql_in_otq_features.md) | parameters, `LAG/LEAD`, `CASE`, `OTQ_FILES` |
