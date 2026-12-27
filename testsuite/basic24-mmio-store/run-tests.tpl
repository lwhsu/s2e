#!/bin/bash

{% include 'common-run.sh.tpl' %}

s2e run -n {{ project_name }}

# errexit ignores a command that is inverted with "!", so this needs an explicit exit.
if grep -q "FAILED" $S2E_LAST/debug.txt; then
    exit 1
fi

for VALUE in 0 1 2 3; do
    grep -q "Stored value $VALUE" $S2E_LAST/debug.txt
done
