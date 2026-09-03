#!/bin/sh

set -e

# The program reads an I/O port with ioperm(), which needs root, so the target
# runs with sudo. s2e.so is not preloaded, the test does not use it.
sed -i.bak 's|LD_PRELOAD="${S2E_SO}" "${TARGET}"|sudo "${TARGET}"|' "$PROJECT_DIR/bootstrap.sh" && rm -f "$PROJECT_DIR/bootstrap.sh.bak"
grep -q 'sudo "${TARGET}"' "$PROJECT_DIR/bootstrap.sh"
