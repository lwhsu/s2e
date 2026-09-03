#!/bin/sh

set -e

echo "Patching bootstrap.sh..."

# The test needs one huge page, and the guest kernel reserves none at boot. In
# a guest with little memory, the page cache can take every free 2 MB block, so
# the script drops the cache and compacts the memory first.
# The newline in the replacement is escaped with a backslash, which both GNU and BSD sed accept
sed -i.bak 's/^prepare_target "\${TARGET_PATH}"$/sudo sh -c "echo 3 > \/proc\/sys\/vm\/drop_caches; echo 1 > \/proc\/sys\/vm\/compact_memory; echo 1 > \/proc\/sys\/vm\/nr_hugepages"\
&/' "$PROJECT_DIR/bootstrap.sh" && rm -f "$PROJECT_DIR/bootstrap.sh.bak"
grep -q "nr_hugepages" "$PROJECT_DIR/bootstrap.sh"
