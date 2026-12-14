#!/bin/bash
# Chaque programme invalide doit etre refuse avec un diagnostic (code 1).
if [ ! -x ./compilateur ]; then
    echo "ERREUR : compilateur introuvable (make)." >&2
    exit 1
fi
shopt -s nullglob
fichiers=()
for dossier in tests/erreurs tests/erreurs_commun; do
    groupe=("$dossier"/*.c)
    if [ "${#groupe[@]}" -eq 0 ]; then
        echo "ERREUR : aucun test d'erreur dans $dossier." >&2
        exit 1
    fi
    fichiers+=("${groupe[@]}")
done
tmp=$(mktemp -d "${TMPDIR:-/tmp}/compil-erreurs.XXXXXX") || exit 1
trap 'rm -rf -- "$tmp"' EXIT
trap 'exit 130' INT
trap 'exit 143' TERM
nb=0
ok=0
for f in "${fichiers[@]}"; do
    nb=$((nb+1))
    if [ ! -f "$f" ] || [ ! -r "$f" ]; then
        echo "ECHEC (source illisible) : $f"
        continue
    fi
    ./compilateur "$f" > "$tmp/sortie" 2> "$tmp/erreur"
    code=$?
    if [ "$code" -eq 1 ] && grep -q '^Erreur :' "$tmp/erreur" && [ ! -s "$tmp/sortie" ]; then
        ok=$((ok+1))
    else
        echo "NON REFUSE PROPREMENT (code $code) : $f"
        cat "$tmp/erreur" >&2
    fi
done
echo "$ok / $nb erreurs detectees"
[ "$ok" -eq "$nb" ]
