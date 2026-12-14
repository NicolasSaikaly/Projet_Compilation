#!/bin/bash
# Usage : ./test.sh [nom1 nom2 ...] ; R=tests/perso ./test.sh
R=${R:-tests/commun}
if [ ! -x ./compilateur ] || [ ! -x ./msm/msm ]; then
    echo "ERREUR : compiler le compilateur et la MSM (make, make -C msm)." >&2
    exit 1
fi
if [ ! -d "$R/c-files" ]; then
    echo "ERREUR : dossier de tests introuvable : $R/c-files" >&2
    exit 1
fi
shopt -s nullglob
if [ "$#" -eq 0 ]; then
    for f in "$R"/c-files/*.c; do
        t=${f##*/}
        set -- "$@" "${t%.c}"
    done
fi
if [ "$#" -eq 0 ]; then
    echo "ERREUR : aucun test trouve." >&2
    exit 1
fi
tmp=$(mktemp -d "${TMPDIR:-/tmp}/compil-tests.XXXXXX") || exit 1
trap 'rm -rf -- "$tmp"' EXIT
trap 'exit 130' INT
trap 'exit 143' TERM
# Ignore uniquement l'absence de retour a la ligne final (portable macOS/Linux).
compare() {
    awk '{print}' "$1" > "$tmp/a" &&
    awk '{print}' "$2" > "$tmp/b" &&
    diff -q "$tmp/a" "$tmp/b" > /dev/null
}
nb=0
ok=0
for t in "$@"; do
    nb=$((nb+1))
    source="$R/c-files/$t.c"
    asm="$R/results/$t.txt"
    sortie="$R/outputs/$t.log"
    if [ ! -f "$source" ] || [ ! -r "$source" ]; then
        echo "ECHEC (source introuvable) : $t"
        continue
    fi
    if [ ! -f "$sortie" ] || [ ! -r "$sortie" ]; then
        echo "ECHEC (sortie de reference manquante) : $t"
        continue
    fi
    if ! ./compilateur "$source" > "$tmp/programme.msm" 2> "$tmp/erreur"; then
        echo "ECHEC (compilation) : $t"
        cat "$tmp/erreur" >&2
        continue
    fi
    if [ -f "$asm" ] && ! compare "$tmp/programme.msm" "$asm"; then
        echo "ECHEC (assembleur) : $t"
        continue
    fi
    if ! ./msm/msm "$tmp/programme.msm" < /dev/null > "$tmp/sortie" 2> "$tmp/erreur"; then
        echo "ECHEC (execution MSM) : $t"
        cat "$tmp/erreur" >&2
        continue
    fi
    if ! compare "$tmp/sortie" "$sortie"; then
        echo "ECHEC (sortie msm) : $t"
        continue
    fi
    ok=$((ok+1))
done
echo "$ok / $nb tests passent"
[ "$ok" -eq "$nb" ]
