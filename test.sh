#!/bin/bash
# usage : ./test.sh 02_parentheses 03_addition_soustraction ...
# compile chaque test, compare l'assembleur et la sortie de msm avec ceux attendus
R=../compil-tests-resources
for t in "$@"; do
    ./compilateur $R/c-files/$t.c > out.txt
    if ! diff -q out.txt $R/results/$t.txt > /dev/null; then
        echo "ECHEC (assembleur) : $t"
    elif [ -f $R/outputs/$t.log ] && ! ./msm/msm out.txt | diff -q - $R/outputs/$t.log > /dev/null; then
        echo "ECHEC (sortie msm) : $t"
    else
        echo "OK : $t"
    fi
done