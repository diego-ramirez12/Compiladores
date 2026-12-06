#!/usr/bin/env bash
# Run with bash; no executable bit required after extracting ZIP.
set -u
script_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
exec python3 "$script_dir/ejecutar_pruebas.py" "$@"
