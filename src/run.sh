#!/bin/sh
export LC_ALL=C.UTF-8
fail=0
for in in tests/t*.in; do
    name=${in%.in}
    if ./cw < "$in" 2>/dev/null | cmp -s - "$name.dat"; then
        echo "PASS $name"
    else
        echo "FAIL $name"
        fail=1
    fi
done
exit $fail
