# Trio: Soyez le premier à trouver 3 trios!

Ce dépôt contient un programme en ligne de commande `trio`, qui permet de
simuler le jeu de cartes
[Trio](https://boardgamegeek.com/boardgame/352515/trio), créé par Kaya Miyano.

## Prérequis

- [GCC](https://gcc.gnu.org/) (ou tout compilateur C compatible C99 ou
  ultérieur)
- [GNU Make](https://www.gnu.org/software/make/)
- [Git](https://git-scm.com/) (nécessaire pour initialiser les sous-modules
  Bats)

Les bibliothèques de test ([Bats](https://bats-core.readthedocs.io/) et ses
extensions) sont incluses comme sous-modules Git. Après avoir cloné le dépôt,
il faut les initialiser une seule fois:

```sh
git submodule update --init --recursive
```

## Compilation

Le projet se compile avec `make`:

```sh
make build
```

L'exécutable est alors généré dans `bin/trio`.

## Tests

Les tests sont écrits avec [Bats](https://bats-core.readthedocs.io/) et se
lancent avec:

```sh
make test
```

(`make test-ci` produit une sortie plus compacte, utilisée par l'intégration
continue.)

## Fonctionnement général

Le programme `trio` lit un *flux* (un texte structuré) sur l'entrée standard,
effectue une action et écrit le résultat sur la sortie standard:

```sh
trio <sous-commande> [<arguments>] < flux_entrée
```

Si aucune sous-commande n'est fournie, ou si `help` est utilisé, l'aide est
affichée:

```sh
trio help
```

Cette approche permet d'enchaîner les sous-commandes en redirigeant la sortie
de l'une vers l'entrée de la suivante. Par exemple, pour qu'Alice demande à Bob
de révéler sa plus petite carte, puis afficher le nouvel état du tour:

```sh
trio ask b lowest < partie.trio | trio turn
```

## Sous-commandes

### Initialisation de l'état du jeu

Cette sous-commande initialise l'état du jeu à partir d'une spécification INIT.

| Sous-commande    | Description                                                         |
| ---------------- | ------------------------------------------------------------------- |
| `init`           | Initialiser un flux TRIO à partir d'un flux INIT                    |

### Lecture de l'état du jeu

Ces sous-commandes lisent un flux TRIO sur l'entrée standard et affichent une
information sur la sortie standard.

| Sous-commande    | Description                                                 |
| ---------------- | ----------------------------------------------------------- |
| `board`          | Afficher les valeurs des cartes du plateau                  |
| `current`        | Afficher le nom du joueur courant                           |
| `hand <a\|b\|c>` | Afficher la main d'un joueur                                |
| `known`          | Afficher les cartes publiquement connues de chaque joueur   |
| `players`        | Afficher le nom des joueurs                                 |
| `score`          | Afficher le score de chaque joueur                          |
| `trios`          | Afficher les trios collectés par chaque joueur              |
| `turn`           | Afficher les actions effectuées pendant le tour courant     |
| `validate`       | Valider un flux TRIO et signaler la première erreur trouvée |
| `view <a\|b\|c>` | Générer un flux VIEW représentant ce qu'un joueur peut voir |
| `winner`         | Afficher le nom du gagnant, s'il y en a un                  |

### Modification de l'état du jeu

Ces sous-commandes lisent un flux TRIO sur l'entrée standard et produisent un
nouveau flux TRIO sur la sortie standard.

| Sous-commande                     | Description                                                         |
| --------------------------------- | ------------------------------------------------------------------- |
| `ask <a\|b\|c> <lowest\|highest>` | Demander à un joueur de révéler sa plus petite ou plus grande carte |
| `flip <1-9>`                      | Retourner une carte du plateau                                      |
| `show <lowest\|highest>`          | Révéler sa propre plus petite ou plus grande carte                  |

### Déroulement d'un tour

Au début d'un tour, le joueur courant effectue deux actions parmi:

- `flip <1-9>`: retourner une carte cachée du plateau ;
- `ask <a|b|c> <lowest|highest>`: demander à un *autre* joueur (un joueur ne
  peut pas se demander à lui-même) de révéler sa plus petite ou sa plus grande
  carte encore en main ;
- `show <lowest|highest>`: révéler volontairement sa propre plus petite ou plus
  grande carte.

Si la valeur de la carte révélée par la deuxième action ne correspond pas
à celle révélée par la première action, alors le tour se termine immédiatement
et passe au joueur suivant. Sinon, une troisième action est permise: si sa
valeur correspond à celle des deux premières, un trio est formé (les trois
cartes sont retirées du jeu et ajoutées aux trios du joueur courant) ; sinon,
le tour se termine simplement.

## Formats de flux

Le programme manipule trois formats de flux texte. Le répertoire `examples/`
contient de nombreux exemples de chacun.

### Flux INIT (`.init`)

Décrit la configuration initiale d'une partie: les joueurs, le joueur de
départ, l'ordre (caché) des cartes du plateau et la main de chaque joueur
(triée en ordre croissant):

```yaml
players:
  a: Alice
  b: Bob
  c: Charlie
current: a
board: 3 7 11 2 8 5 10 1 6
hands:
  a: 1 1 2 4 6 7 9 11 12
  b: 2 3 4 5 8 9 10 12 12
  c: 3 4 5 6 7 8 9 10 11
```

La sous-commande `init` transforme un tel flux en un flux TRIO représentant
l'état initial complet de la partie (plateau caché, aucune carte connue, aucun
trio collecté).

### Flux TRIO (`.trio`)

Représente l'état complet d'une partie en cours, du point de vue de l'arbitre
(toutes les cartes y sont visibles, même celles qui sont cachées aux joueurs):

```yaml
players:
  a: Alice
  b: Bob
  c: Charlie
current: a
turn:
  - b lowest
board_state: ? ? ? ? ? ? ? ? ?
known:
  a:
    lowest: 0
    highest: 0
  b:
    lowest: 1
    highest: 0
  c:
    lowest: 0
    highest: 0
trios:
  a:
  b:
  c:
board: 3 7 11 2 8 5 10 1 6
hands:
  a: 1 1 2 4 6 7 9 11 12
  b: 2 3 4 5 8 9 10 12 12
  c: 3 4 5 6 7 8 9 10 11
```

Les sections ont la signification suivante:

- `turn`: la liste des actions (0, 1 ou 2) déjà effectuées pendant le tour
  courant, sous la forme `<a|b|c> <lowest|highest>` (un joueur révèle sa plus
  petite/grande carte, que ce soit par l'action `ask` ou l'action `show`) ou
  `board <1-9>` (une carte du plateau est retournée) ;
- `board_state`: l'état de chacune des 9 positions du plateau — `?` si la carte
  n'a jamais été retournée, `K` si elle a déjà été retournée, `_` si elle a été
  collectée dans un trio ;
- `known`: pour chaque joueur, le nombre de ses plus petites (`lowest`) et plus
  grandes (`highest`) cartes qui sont devenues publiquement connues ;
- `trios`: les valeurs des trios déjà collectés par chaque joueur, en ordre
  croissant ;
- `board` et `hands`: les valeurs réelles des cartes du plateau et des mains de
  chaque joueur (triées en ordre croissant), indépendamment de ce qui est ou
  non connu des joueurs.

La sous-commande `validate` vérifie qu'un tel flux est cohérent (sections et
champs présents, valeurs dans les bornes attendues, mains et trios triés,
compte de cartes correct, actions du tour valides et compatibles avec les mains
et le plateau, etc.) et signale la première incohérence trouvée sur la sortie
d'erreur.

### Flux VIEW (`.trio.view`)

Représente ce qu'un joueur en particulier peut voir de la partie: sa propre
main est affichée en entier, alors que celles des autres joueurs n'affichent
que les cartes publiquement connues (`known`), le reste étant masqué par des
`?`. De même, seules les cartes du plateau qui ont été retournées (`K`) sont
visibles ; les autres affichent leur symbole d'état:

```yaml
players:
  a: Alice
  b: Bob
  c: Charlie
current: a
turn:
trios:
  a:
  b:
  c:
board: ? ? ? ? ? ? ? ? ?
hands:
  a: 1 1 2 4 6 7 9 11 12
  b: ? ? ? ? ? ? ? ? ?
  c: ? ? ? ? ? ? ? ? ?
```

La sous-commande `view <a|b|c>` génère un tel flux à partir d'un flux TRIO,
pour le joueur indiqué.

## Exemple de partie

On part d'un flux INIT, qu'on transforme en flux TRIO, puis on enchaîne
quelques actions en redirigeant chaque sortie vers l'entrée suivante:

```sh
trio init < examples/game01.init | trio ask b lowest | trio flip 3 > partie.trio
trio score < partie.trio
trio winner < partie.trio
```
