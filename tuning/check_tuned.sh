#!/usr/bin/env bash
# Checks that the tuned parameter table compiled into vrp_experiments (cpp/src/methods.cpp, tunedParams) equals the final irace results
# (tuning/results/<method>/best_config.txt) for the twenty methods of scripts/hpc/methods_main.txt.
# Usage: tuning/check_tuned.sh [path to vrp_experiments]   (from the repository root; exit status 0 = identical)
set -u
BIN=${1:-cpp/build/vrp_experiments}
bad=0; n=0
table=$("$BIN" tuned --methods all) || { echo "cannot run $BIN tuned"; exit 2; }
for m in $(grep -v '^#' scripts/hpc/methods_main.txt); do
  f=tuning/results/$m/best_config.txt
  if [ ! -f "$f" ]; then                                   # msls and rkrs have no parameters
    if echo "$table" | awk -F'\t' -v m="$m" '$1==m' | grep -q .; then echo "DIFF $m: table has values, no best_config.txt"; bad=1; fi
    continue
  fi
  a=$(sed 's/--param //g' "$f" | tr ' ' '\n' | grep = | sort)
  b=$(echo "$table" | awk -F'\t' -v m="$m" '$1==m{printf "%s=%s\n",$2,$3}' | sort)
  if [ "$a" = "$b" ]; then n=$((n + $(echo "$a" | wc -l))); else echo "DIFF $m"; diff <(echo "$a") <(echo "$b"); bad=1; fi
done
[ $bad = 0 ] && echo "tuned table identical to best_config.txt ($n parameters)"
exit $bad
