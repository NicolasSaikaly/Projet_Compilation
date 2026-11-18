#!/bin/bash
# usage : ./test.sh nom1 nom2 ...             (tests du dossier commun)
#         R=tests ./test.sh nom1 nom2 ...     (vos tests)
R=${R:-../compil-tests-resources}
for t in "$@"; do
    ./compilateur $R/c-files/$t.c > out.txt
    if [ -f $R/results/$t.txt ] && ! diff -q out.txt $R/results/$t.txt > /dev/null; then
        echo "ECHEC (assembleur) : $t"
    elif [ -f $R/outputs/$t.log ] && ! ./msm/msm out.txt | diff -q - $R/outputs/$t.log > /dev/null; then
        echo "ECHEC (sortie msm) : $t"
    else
        echo "OK : $t"
    fi
done