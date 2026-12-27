#!/usr/bin/env bash
# Compare L(2,n) aux valeurs de référence (OEIS A014552).
# Usage : tests/test_langford.sh [n_max]   (10 par défaut)
set -u
cd "$(dirname "$0")/.."

BIN=./langford
N_MAX=${1:-10}
REF=(- 0 0 1 1 0 0 26 150 0 0 17792 108144 0 0 39809640 326721800)
echecs=0

if ! [[ $N_MAX =~ ^[1-9][0-9]*$ ]] || ((N_MAX >= ${#REF[@]})); then
    echo "n_max doit être compris entre 1 et $((${#REF[@]} - 1))" >&2
    exit 2
fi

for ((n = 1; n <= N_MAX; n++)); do
    obtenu=$("$BIN" "$n" | awk '/^L\(2,/ {print $3}')
    if [[ $obtenu == "${REF[n]}" ]]; then
        echo "OK     L(2,$n) = $obtenu"
    else
        echo "ECHEC  L(2,$n) = '$obtenu', attendu ${REF[n]}"
        echecs=$((echecs + 1))
    fi
done

# Les arguments invalides doivent être refusés avec le code de sortie 2.
for arg in "" 0 -3 abc 7x 29; do
    "$BIN" "$arg" >/dev/null 2>&1
    code=$?
    if ((code == 2)); then
        echo "OK     argument '$arg' refusé"
    else
        echo "ECHEC  argument '$arg' : code $code, attendu 2"
        echecs=$((echecs + 1))
    fi
done

if ((echecs > 0)); then
    echo "$echecs test(s) en échec"
    exit 1
fi
echo "Tous les tests passent"
