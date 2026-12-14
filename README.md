## Christine Njiwa et Nicolas Saikaly 

# Projet de compilation C--

Ce compilateur écrit en C++ traduit un programme du langage C-- en instructions pour la Mini Stack Machine (MSM). Le code assembleur est écrit sur la sortie standard et les diagnostics sur la sortie d'erreur.

## Prérequis

- Un environnement Linux ou macOS avec un terminal Bash.
- `make`, un compilateur C++ (`g++`) et un compilateur C (`cc`).
- Les commandes standard `awk`, `diff`, `grep` et `mktemp`.

La MSM est fournie sous forme de code source dans `msm/` (avec sa licence et sa documentation). Aucun binaire précompilé n'est nécessaire.

## Compilation et utilisation

Depuis la racine du projet :

```sh
make
make -C msm
```

Compiler un programme puis exécuter le code produit :

```sh
./compilateur tests/commun/c-files/01_constantes.c > programme.msm
./msm/msm programme.msm
```

Le compilateur renvoie le code 0 en cas de succès et 1 pour les erreurs qu'il détecte. L'instruction C-- `debug` affiche une valeur entière via l'instruction MSM `dbg`.

## Architecture

| Fichier | Rôle |
| --- | --- |
| `src/main.cpp` | Lecture du programme et enchaînement des phases |
| `src/lexer.cpp`, `include/token.hpp` | Analyse lexicale et tokens |
| `src/parser.cpp` | Analyse syntaxique descendante et construction de l'AST |
| `src/node.cpp`, `include/node.hpp` | Représentation de l'AST |
| `src/semantic.cpp` | Analyse sémantique, résolution des identifiants, contrôle des appels et des `break` |
| `src/symbol.cpp` | Table des symboles, portées et index des variables |
| `src/gen.cpp` | Génération d'instructions MSM |
| `msm/` | Machine virtuelle et documentation |

## Fonctionnalités

- Expressions entières, opérateurs arithmétiques, comparaisons et opérateurs logiques ; priorités et associativité.
- Déclarations, affectations (dont les affectations chaînées), variables locales, portées imbriquées et masquage.
- Conditions `if`, `else` et conditions imbriquées.
- Boucles `while`, `do while`, `for` (trois expressions), boucles imbriquées et `break`.
- Fonctions entières, paramètres, passage par valeur, variables locales, appels, récursivité et `return`. Le point d'entrée doit être `int main()` sans paramètre.

Les labels internes de la MSM sont protégés : un nom de fonction qui risque de les masquer est préfixé par `@` dans l'assembleur. Ce caractère n'est pas autorisé dans les identifiants C--. Les noms ordinaires restent inchangés.

## Tests

Lancer toutes les suites (compile automatiquement le compilateur et la MSM si nécessaire) :

```sh
make test
```

Organisation :

| Dossier | Contenu |
| --- | --- |
| `tests/commun/` | 56 tests de programmes valides, issus de la suite commune de la classe |
| `tests/perso/` | 12 tests de programmes valides complémentaires |
| `tests/erreurs/` et `tests/erreurs_commun/` | 65 programmes invalides, au total |

Dans chaque suite de programmes valides, `c-files/` contient les sources, `results/` l'assembleur attendu lorsqu'il est disponible et `outputs/` les sorties attendues de la MSM. Un test valide doit compiler sans erreur, produire l'assembleur de référence si celui-ci existe, s'exécuter sans erreur et produire la sortie de référence. Une sortie de référence manquante constitue un échec. La comparaison ignore uniquement l'absence de retour à la ligne final.

Les tests négatifs vérifient que le compilateur refuse chaque programme avec un code de retour 1, un diagnostic sur stderr et aucune production d'assembleur. Ils ne comparent pas le texte exact du diagnostic. Chaque script retourne un code non nul si au moins un test échoue ; `make test` s'arrête alors. Les scripts ne limitent pas la durée d'exécution des programmes : interrompre manuellement un test qui ne termine pas.

Exécuter séparément une suite ou un test (après compilation des deux exécutables) :

```sh
./test.sh
./test.sh 01_constantes 15_affectation
R=tests/perso ./test.sh
R=tests/perso ./test.sh 12_collision_labels
./test_erreurs.sh
```

Pour ajouter un test valide, créer un fichier `.c` dans `c-files/` et un fichier `.log` de même nom dans `outputs/`, avec le résultat attendu calculé indépendamment ; ajouter éventuellement l'assembleur attendu dans `results/`. Pour un test invalide, ajouter un fichier `.c` dans `tests/erreurs/`.

`tests/test_symbol.cpp` permet aussi d'observer manuellement le comportement de la table des symboles (ce test n'est pas compté dans `make test`) :

```sh
g++ -Wall -Wextra -Iinclude tests/test_symbol.cpp src/symbol.cpp -o build/test_symbol
./build/test_symbol
```

Résultat de validation obtenu sous Linux : 56/56 tests communs, 12/12 tests personnels, 65/65 rejets attendus, soit 133/133 vérifications.

## Limites actuelles

Le langage implémenté est un sous-ensemble de C. Le parser ne prend pas en charge les fonctions `void`, `continue`, les instructions vides ni les clauses vides de `for`. Une fonction doit être connue avant son appel (la récursivité directe est acceptée). Les deux opérandes de `&&` et `||` sont évalués, sans court-circuit. Le dépassement de capacité à la lecture des constantes entières n'est pas contrôlé. La déclaration d'une variable du bloc principal portant le même nom qu'un paramètre est actuellement acceptée, car le bloc crée une nouvelle portée.

Ces points décrivent le comportement actuel ; leur caractère obligatoire dépend de la spécification du langage donnée en cours. Les tests ne constituent pas une preuve exhaustive de correction.

## Nettoyage

```sh
make clean
rm -f msm/msm programme.msm
```

Le code source, les références de tests et la documentation doivent être conservés. Les binaires, fichiers objets et dossiers `.git` ne sont pas nécessaires dans une archive de rendu. Conserver le dépôt Git local pour poursuivre le développement.
