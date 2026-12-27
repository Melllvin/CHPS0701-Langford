#!/usr/bin/env bash
# Mesure le temps de calcul de L(2,n), sortie au format CSV.
# Usage : scripts/bench.sh [n_min] [n_max] [repetitions]
set -eu
cd "$(dirname "$0")/.."

N_MIN=${1:-7}
N_MAX=${2:-11}
REP=${3:-3}

echo "n,resultat,repetition,temps_s"
for ((n = N_MIN; n <= N_MAX; n++)); do
    for ((r = 1; r <= REP; r++)); do
        ./langford "$n" | awk -v n="$n" -v r="$r" '
            /^L\(2,/  {res = $3}
            /^Temps/  {t = $3}
            END       {print n "," res "," r "," t}'
    done
done
