# Normalization (normconfig) — where everything is

**Rule:** read the spec before writing DSL. Specs: `normalizationformat.html` and `datamodeling.html`
(official OneTick docs: https://docs.cloud.onetick.com/omd_docs/resources/docs_latest/docs/index.html; see
"Normalization Specification Format, v.1" in `kb\ep\ONETICK_DOCS_REFERENCE.md` line ~317). Cite them and flag inferences.

## Docs we wrote (read in this order)
| File | What | Size |
|---|---|---|
| `.claude\skills\onetick-normconfig-builder\SKILL.md` | `onetick-normconfig-builder` skill (auto-loads; DSL cheat sheet in its `references\`): step-by-step build workflow for a feed spec | 12 KB |
| `.claude\skills\onetick-normconfig-builder\references\onetick-normconfig-guide_1.md` | Building guide: workflow §2, DSL syntax §3, data modeling + PRL/positional books §4, FAQ §5 | 37 KB |
| `.claude\skills\onetick-normconfig-builder\references\data_modeling_cheatsheet.md` | Symbols, tick types, field naming, compression groups, corrections vs modifications, TICK_STATUS | 12 KB |
| `.claude\skills\onetick-normconfig-builder\references\NORMALIZATION_KNOWLEDGE_BASE.md` | Full KB (client-facing): syntax, function reference, time formats, stateful norm, PRL/OB, book_diff/book_amd/ctf_orders, corrections, exch_config, transformer, validation, templates, common mistakes. **Grep `^## ` and read one section** | 100 KB |

## Example work files (FINRA TRACE CTF + depth-of-book; not included in this package)
| File | What |
|---|---|
| `exch_config` | dispatch by `ENUM.SRC.ID` → per-source normconfig |
| `field_dictionary.txt` | 141 CTF token aliases, shared by all sources |
| `finra_ctf_common.normconfig` | shared tick-type logic, incl. cancel/correction (TRD MSG.TYPE 0/1/2, TRD_HIST 3/4/5; `findseqnum` + `copy_existing_fields`) |
| `finra_1092_atds.normconfig`, `finra_1332_144a.normconfig` | thin per-source wrappers (1049 BTDS wrapper not found on disk) |
| `finra_spds_1900.normconfig` | SPDS pool-level fields; timestamp from date + colon-delimited sub-second → `nsectime()` `%J`; fid 12012 carry-forward via temp vars |
| `depth_of_book.normconfig`, `depth_of_book_1.normconfig` | positional PRL book from `data_sample.txt` (POSITION key, BOOK_OP 1/2/3 via switch) |

## Lessons
- Unix `seconds.fraction` timestamps → `dtime(frac 16)`, not a `time()` format.
- Positional book: POSITION is the only state key; BUY_SELL_FLAG is a plain value field; BOOK_OP 1=INSERT 2=REPLACE 3=REMOVE.
- `field_dictionary` scope spans dispatch + normconfig files.

## Open questions (unresolved)
- Is `copy_existing_fields` right when corrections send only some fields? What `max_days_look_back` should be used?
- PRL: Z-ticks at session boundaries, BOOK_OP 7 for CHANGE rows, symbol prefix stripping.
- RT normalization: week-anchored Monday timestamp via epoch-day arithmetic. Can an ASCII loader param clamp out-of-day timestamps?
