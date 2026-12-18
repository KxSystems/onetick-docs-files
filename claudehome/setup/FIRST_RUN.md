# First-run setup (for Claude Code)

Do this once, when `docs/environment.md` still starts with `STATUS: NOT CONFIGURED`.
Do it before any other work, then continue with the user's request.

## 1. Ask the user (one message, suggest defaults)
1. **OneTick install folder (OT_INSTALL_DIR)**: the folder that has `bin\tickdb_query.exe`.
   Example: `C:/OMD/one_market_data/one_tick`. If you can, check that `bin/tickdb_query.exe` exists there.
2. **OMD root folder** (optional): the folder with `log/` and `client_data/config/one_tick_config.txt`,
   e.g. `C:/OMD`. If the user doesn't give it, leave `-OmdRoot` out: the script then uses the
   `ONE_TICK_CONFIG` environment variable (path to `one_tick_config.txt`) instead.
3. **Working folder for queries**: where new `.otq` files, generators and scratch output should go
   (e.g. `C:/onetick_work/otq`). It is created if missing.
4. **Contexts**: the local context name (usually `DEFAULT`) and any remote/shared contexts.
   Optional. If unsure, read `<OMD_ROOT>/client_data/config/one_tick_config.txt` or `locator`/context files with the user's OK.

## 2. Record and replace
On Windows, from the workspace root:

```
powershell -ExecutionPolicy Bypass -File setup\configure.ps1 -OtInstallDir "<answer 1>" [-OmdRoot "<answer 2>"] -WorkDir "<answer 3>" -LocalContext "<ctx>" -RemoteContexts "<ctx1,ctx2>"
```

The script:
- writes the values into `docs/environment.md` and sets `STATUS: configured <date>`;
- replaces the `<OT_INSTALL_DIR>`, `<OMD_ROOT>` and `<WORK_DIR>` placeholders in every text file
  (skills, scripts, KB, `CLAUDE.md`), using forward slashes;
- creates the working folder.

If PowerShell is not available (Linux/macOS), do the same by hand: replace those three placeholders
in all text files except `setup/` and `docs/environment.md`, then fill `docs/environment.md`.

## 3. Check
- `grep -r "<OT_INSTALL_DIR>\|<OMD_ROOT>\|<WORK_DIR>" .` outside `setup/` should return nothing.
- Run one quick query on the local context, e.g. `examples/otq/SHOW_DB_LIST.otq`.
- List the databases you see in the **Databases** table of `docs/environment.md` (ask the user before querying a shared server).
