#!/bin/bash
# chaque programme de tests/erreurs doit etre refuse (code de sortie 1)
nb=0
ok=0
for f in tests/erreurs/*.c tests/erreurs_commun/*.c; do
    nb=$((nb+1))
    ./compilateur $f > /dev/null 2>&1
    code=$?
    if [ $code -eq 1 ]; then
        ok=$((ok+1))
    else
        echo "NON REFUSE (code $code) : $f"
    fi
done
echo "$ok / $nb erreurs detectees"
