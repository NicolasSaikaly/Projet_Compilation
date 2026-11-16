# Projet de compilation

Compilateur C++ qui lit un programme sur l'entrée standard et écrit le code
assembleur pour la machine à pile MSM sur la sortie standard.

## Organisation

```text
src/                     Sources C++ du compilateur, dont main.cpp
include/                 En-têtes du compilateur
legacy/                  Ancien parser conservé, exclu de la compilation
msm/                     Source C, Makefile d'origine et documentation de MSM
tests/asm/               Exemples assembleur existants
tests/expected/          Sorties attendues pour ces exemples
compil-tests-resources/  Dépôt Git indépendant de ressources communes de tests
build/                   Exécutables, objets et fichiers générés (ignorés par Git)
```

Les sources suivent les étapes du compilateur : `analyse_lex.cpp` pour l'analyse
lexicale, `syntax.cpp` pour l'analyse syntaxique, `semantic.cpp` et `symbol.cpp`
pour l'analyse sémantique et les symboles, `node.cpp` pour l'arbre et
`gencode.cpp` pour la génération de code.

`legacy/parser.cpp` et `legacy/parser.hpp` sont conservés pour référence.
Leurs anciennes fonctions sont déjà présentes dans `analyse_lex.cpp` ; compiler
ce fichier avec les sources actuelles provoque des définitions multiples.

## Compilation et utilisation

Depuis la racine, avec Make et des compilateurs C/C++ installés :

```sh
make
```

Les exécutables sont `build/compilateur` et `build/msm`.
Dans VS Code, `.vscode/c_cpp_properties.json` indique les chemins des en-têtes
à IntelliSense, et la tâche de compilation par défaut lance `make` à la racine.
Après le déplacement des fichiers, fermer les anciens onglets et rouvrir les
fichiers depuis `src/`, `include/` ou `tests/asm/`.

Pour compiler puis exécuter un programme :

```sh
./build/compilateur < mon_programme.c > build/programme.asm
./build/msm build/programme.asm
```

Pour exécuter les exemples assembleur existants :

```sh
./build/msm tests/asm/test_if.asm
./build/msm tests/asm/test_blocs.asm > build/test_blocs.log
diff -u tests/expected/test_blocs.log build/test_blocs.log
```

Les ressources communes fournissent des entrées dans `compil-tests-resources/c-files/`,
du code assembleur de référence dans `results/` et les affichages attendus dans
`outputs/`. Elles couvrent aussi des fonctionnalités que le compilateur actuel
ne gère pas encore.

`make clean` supprime le dossier `build/`. Le Makefile d'origine dans `msm/`
reste utilisable séparément avec `make -C msm` et produit alors `msm/msm`.
