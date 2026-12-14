#!/bin/sh
# Expected values below were worked out by hand from c17.bench
# (edge weight = fan-out of the source signal).
BIN=./iscas
pass=0; fail=0

check() {
  desc="$1"; expected="$2"; shift 2
  actual=$("$BIN" "$@" 2>&1)
  if [ "$actual" = "$expected" ]; then
    pass=$((pass + 1))
  else
    fail=$((fail + 1))
    printf 'FAIL: %s\n  expected: %s\n  actual:   %s\n' "$desc" "$expected" "$actual"
  fi
}

nl='
'
check "min 1->22" "Minimum delay from 1 to 22 is: 2${nl}Path: 1 -> 10 -> 22" c17.bench 1 22
check "min 3->23" "Minimum delay from 3 to 23 is: 5${nl}Path: 3 -> 11 -> 19 -> 23" c17.bench 3 23
check "min 3->22" "Minimum delay from 3 to 22 is: 3${nl}Path: 3 -> 10 -> 22" c17.bench 3 22
check "critical 3->23" "Critical (maximum) delay from 3 to 23 is: 6${nl}Path: 3 -> 11 -> 16 -> 23" c17.bench 3 23 --critical
check "critical 3->22" "Critical (maximum) delay from 3 to 22 is: 6${nl}Path: 3 -> 11 -> 16 -> 22" c17.bench 3 22 --critical
check "critical 1->22 (single path)" "Critical (maximum) delay from 1 to 22 is: 2${nl}Path: 1 -> 10 -> 22" c17.bench 1 22 --critical
check "no path 1->23" "No path found from 1 to 23" c17.bench 1 23
check "no path 1->23 critical" "No path found from 1 to 23" c17.bench 1 23 --critical
check "start not an input" "Signal 10 is not an input pin" c17.bench 10 22
check "end not an output" "Signal 10 is not an output pin" c17.bench 1 10
check "combinational loop rejected" "Netlist has a combinational loop; critical path is undefined" tests/loop.bench a z --critical
check "missing file" "Wrong file name" missing.bench 1 22

echo "$pass passed, $fail failed"
[ "$fail" -eq 0 ]
