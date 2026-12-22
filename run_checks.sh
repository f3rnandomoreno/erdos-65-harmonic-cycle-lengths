#!/bin/sh
# Reproduce the finite checks of the manuscript. Needs nauty's geng on PATH (or GENG=/path/to/geng) and a C++17 compiler.
# Usage: sh run_checks.sh > my_output.txt   then compare with logs/expected_output.txt
set -e
GENG=${GENG:-geng}
c++ -O3 -std=c++17 -o spectrum spectrum.cpp
cell() { # n k extra-geng-options
  m=$(( $2 * ($1 - $2) ))
  echo "n=$1 k=$2 edges=$m $3"
  $GENG -q $3 $1 $m:$m | ./spectrum $2
  $GENG -q $3 $1 $m:$m | python3 -B check_cells.py $2
}
for n in 4 5 6 7 8 9; do cell $n 2; done
for n in 6 7 8 9; do cell $n 3; done
for n in 8 9; do cell $n 4; done
cell 9 3 -d4
cell 10 3 -d4
cell 11 3 -d4
cell 11 4 -d5
echo "negative control 1: K_{2,6} tested against B_3 (must be rejected, exit status 1)"
printf 'G??F~w\n' | ./spectrum 3 || echo "spectrum exit status $?"
printf 'G??F~w\n' | python3 -B check_cells.py 3 || echo "check_cells.py exit status $?"
echo "negative control 2: K_{3,5} minus an edge tested against B_3 (attains B_3 but is not K_{3,5}; must be rejected)"
printf 'GBzfF?\n' | ./spectrum 3 || echo "spectrum exit status $?"
printf 'GBzfF?\n' | python3 -B check_cells.py 3 || echo "check_cells.py exit status $?"
