#!/bin/bash
# usage : ./test.sh                  tous les tests de du dossier commun
#         ./test.sh nom1 nom2        seulement ceux-la
#         R=tests/perso ./test.sh    un autre dossier
R=${R:-../compil-tests-resources}
if [ $# -eq 0 ]; then
    set -- $(ls $R/c-files | sed 's/\.c$//')
fi
nb=0
ok=0
for t in "$@"; do
    nb=$((nb+1))
    ./compilateur $R/c-files/$t.c > out.txt 2> /dev/null
    if [ -f $R/results/$t.txt ] && ! diff -q <(sed -e '$a\' out.txt) <(sed -e '$a\' $R/results/$t.txt) > /dev/null; then
        echo "ECHEC (assembleur) : $t"
    elif [ -f $R/outputs/$t.log ] && ! diff -q <(./msm/msm out.txt | sed -e '$a\') <(sed -e '$a\' $R/outputs/$t.log) > /dev/null; then
        echo "ECHEC (sortie msm) : $t"
    else
        ok=$((ok+1))
    fi
done
echo "$ok / $nb tests passent"