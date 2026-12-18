#!/bin/bash
# Sourced by run.sh / perf.sh. Sets OT_BIN (OneTick bin folder) and checks the private config.
# OT_BIN comes from ONE_TICK_INSTALL_DIR (the folder that has bin/tickdb_query.exe),
# else from tickdb_query.exe on PATH.
if [ -n "$ONE_TICK_INSTALL_DIR" ]; then
  OT_BIN="${ONE_TICK_INSTALL_DIR%/}/bin"
elif command -v tickdb_query.exe >/dev/null 2>&1; then
  OT_BIN=$(dirname "$(command -v tickdb_query.exe)")
elif command -v tickdb_query >/dev/null 2>&1; then
  OT_BIN=$(dirname "$(command -v tickdb_query)")
else
  echo "Set ONE_TICK_INSTALL_DIR to the OneTick install folder (the one with bin/tickdb_query.exe)" >&2
  exit 2
fi
W=${W:-$PWD}
if [ ! -f "$W/env/one_tick_config.txt" ]; then
  echo "No $W/env/one_tick_config.txt: run make_env.py first, or set W to the work folder" >&2
  exit 2
fi
cd "$W" || exit 2
# always the private config, never the user's shared one
export ONE_TICK_CONFIG="$W/env/one_tick_config.txt"
