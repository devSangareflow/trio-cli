# Trio — moteur de jeu de cartes en ligne de commande, en C

![CI](https://github.com/devSangareflow/trio-cli/actions/workflows/ci.yml/badge.svg)

`trio` simule le jeu de cartes [Trio](https://boardgamegeek.com/boardgame/352515/trio)
(Kaya Miyano) dans le style des outils Unix. Chaque sous-commande lit l'état d'une partie sur
l'entrée standard, applique une action ou une requête, puis écrit le résultat sur la sortie
standard. On enchaîne donc les coups avec des pipes :

```sh
$ trio init < examples/game01.init | trio ask b lowest | trio flip 3 > partie.trio
$ trio known < partie.trio      # Bob a révélé un 2, Alice a retourné un 11 : le tour passe
Alice: no known card
Bob: lowest card is 2
Charlie: no known card
$ trio current < partie.trio
Bob

$ trio actions -t ask,show < examples/game02.trio
ask a lowest
ask a highest
ask b lowest
ask b highest
show lowest
show highest
```

## Ce que j'ai réalisé

Ce projet part d'une **base de code C existante** : environ 3 000 lignes réparties en 7 modules,
fournies dans le cadre d'un cours (voir [Crédits](#crédits)). Mon travail a été de la faire évoluer
comme on le ferait en entreprise. J'ai ajouté des fonctionnalités et corrigé des règles du jeu
sans casser l'architecture ni les tests existants. Chaque tâche a été développée sur sa propre
branche Git, puis fusionnée.

| Branche | Ce que j'ai fait |
|---|---|
| `impossible-actions` | Correction de règles : interdire de retourner deux fois la même carte dans un tour, et de demander une carte à un joueur qui n'en a plus à révéler. Nouvelles requêtes dans les modules `turn` et `game`, nouveaux messages d'erreur. |
| `unbounded-names` | **Allocation dynamique** : noms de joueurs de longueur arbitraire (`malloc`), lecture de lignes de longueur arbitraire avec un tampon qui grandit (`realloc`), libération de la mémoire dans toutes les sous-commandes et gestion du manque de mémoire (code de retour 2). |
| `actions-subcommand` | Nouvelle sous-commande `actions` : liste tous les coups légaux du joueur courant, dans un ordre déterministe. |
| `actions-type-option` | Option `-t` / `--type` avec analyse manuelle des options (`-t ask`, `-task`, `--type=ask`, listes séparées par des virgules, occurrences multiples) et messages d'erreur précis. |

Au total : environ 500 lignes de C, **64 nouveaux tests fonctionnels** (Bats), de nouveaux
exemples, ainsi que la documentation et le diagramme de dépendances mis à jour. Les 216 tests
passent, et l'exécution est propre sous AddressSanitizer / LeakSanitizer.

**Compétences mises en pratique :** C11, gestion mémoire manuelle, compilation séparée avec
Makefile (dépendances générées par `-MMD -MP`), architecture modulaire en couches sans dépendance
circulaire, tests de non-régression, workflow Git par branches, style de code imposé.

## Compilation et tests

Prérequis : `gcc` (C11), `make` et `git`.

```sh
git clone --recursive https://github.com/devSangareflow/trio-cli.git
cd trio-cli
make build      # produit bin/trio
make test       # lance les 216 tests Bats
```

## Architecture

Le code est découpé en modules (un `.h` pour l'interface publique, un `.c` pour
l'implémentation), organisés en couches :

| Module | Responsabilité |
|---|---|
| `report` | Messages d'erreur et codes de retour |
| `player` | Un joueur : nom, main, trios collectés, cartes connues |
| `board` | Le plateau de 9 cartes et leur état (caché, connu, collecté) |
| `turn` | Les actions du tour courant |
| `game` | Les règles du jeu et la validation d'une partie |
| `stream` | Lecture et écriture des flux INIT, TRIO et VIEW |
| `subcommands` | Exécution des sous-commandes |

![Dépendances entre les modules](doc/dependencies.svg)

La documentation complète (formats de flux, chaque sous-commande, messages d'erreur) est dans
[`doc/reference.md`](doc/reference.md).

## Crédits

La base du programme (modules, Makefile, tests et exemples d'origine, documentation de
référence) a été écrite par **Alexandre Blondin Massé** pour un cours de construction et
maintenance de logiciels (automne 2026). Ses commits sont conservés dans l'historique.
Les fonctionnalités décrites dans la section *Ce que j'ai réalisé* sont les miennes.
