#!/bin/sh
set -e
g++ -O2 -o verify verify.cpp
./verify
g++ -O2 -o check_clauses check_clauses.cpp
./check_clauses
python3 verify2.py
echo "run.sh PASS (prove_unsat.py is separate: needs python-sat, ~3-5 min)"
