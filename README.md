# Trio: Soyez le premier à trouver 3 trios!

Ce dépôt contient un programme en ligne de commande `trio`, qui permet de
simuler le jeu de cartes
[Trio](https://boardgamegeek.com/boardgame/352515/trio), créé par Kaya Miyano.

## Prérequis

- [GCC](https://gcc.gnu.org/) (ou tout compilateur C compatible C11)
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

L'exécutable est alors généré dans `bin/trio`. Le programme est compilé avec
le standard C11 (`-std=c11`), avec les options `-Wall -Wextra -Wpedantic`.

La compilation est *séparée*: chaque fichier `src/*.c` est d'abord compilé en
un fichier objet dans le répertoire `build`, puis les fichiers objets sont
liés pour produire l'exécutable. Les dépendances envers les fichiers d'en-tête
sont générées automatiquement par le compilateur (options `-MMD -MP`), de sorte
que seuls les fichiers touchés par une modification sont recompilés. La
commande `make clean` supprime les répertoires `bin` et `build`.

## Tests

Les tests sont écrits avec [Bats](https://bats-core.readthedocs.io/) et se
lancent avec:

```sh
make test
```

(`make test-ci` produit une sortie plus compacte, utilisée par l'intégration
continue.)

Le test qui simule un manque de mémoire limite la mémoire virtuelle avec
`ulimit -v`, qui n'est appliqué que sous Linux: il est donc ignoré (*skipped*)
sur les autres systèmes, comme macOS.

### Gestion de la mémoire

Toute la mémoire allouée dynamiquement (le nom des joueurs et le tampon de
lecture des lignes) est libérée avant la fin normale du programme. On peut le
vérifier avec [Valgrind](https://valgrind.org/), par exemple:

```sh
valgrind --leak-check=full bin/trio players < examples/long_names.trio
```

qui doit afficher `All heap blocks were freed -- no leaks are possible`.
Lorsque le programme se termine sur une erreur, de la mémoire peut encore être
accessible (*still reachable*) au moment de l'appel à `exit`, mais aucun bloc
n'est perdu (*definitely lost* ou *indirectly lost*).

## Structure du projet

Le code source, dans le répertoire `src`, est découpé en *modules*. Chaque
module est formé d'un fichier d'en-tête (`.h`), qui déclare son interface
publique, et d'un fichier d'implémentation (`.c`). La plupart des modules sont
organisés autour d'un type de données, accompagné des fonctions qui le
manipulent:

| Module        | Type             | Responsabilité                                                                                                    |
| ------------- | ---------------- | ----------------------------------------------------------------------------------------------------------------- |
| `report`      |                  | Signalement des erreurs: chaque fonction affiche un message sur `stderr` et termine le programme                  |
| `player`      | `struct Player`  | Un joueur: nom (alloué dynamiquement), main, trios collectés et cartes connues                                    |
| `board`       | `struct Board`   | Le plateau: valeur et état (caché, connu ou collecté) de chacune des 9 positions                                  |
| `turn`        | `struct Turn`    | Les actions effectuées pendant le tour courant et leur format texte (`b lowest`, `board 5`)                       |
| `game`        | `struct Game`    | Une partie: joueurs, joueur courant, plateau et tour; règles du jeu et validation de la cohérence d'une partie     |
| `stream`      |                  | Lecture (lignes de toute longueur) et écriture des flux INIT, TRIO et VIEW; validation des flux TRIO              |
| `subcommands` |                  | Exécution de chacune des sous-commandes                                                                           |

Le fichier `trio.c`, qui n'a pas de fichier d'en-tête, contient la fonction
`main`, la validation des arguments de la ligne de commande, l'aiguillage vers
la bonne sous-commande et l'aide.

Les dépendances entre les modules sont organisées en couches, sans dépendance
circulaire: un module ne dépend que de modules situés plus haut dans le
diagramme suivant, où une flèche `A → B` indique que `A` inclut le fichier
d'en-tête de `B`:

![Dépendances entre les modules](doc/dependencies.svg)

Ce diagramme est généré avec [Graphviz](https://graphviz.org/) à partir du
fichier `doc/dependencies.dot`. Si vous modifiez les dépendances entre les
modules, mettez à jour ce fichier, puis régénérez l'image:

```sh
dot -Tsvg doc/dependencies.dot -o doc/dependencies.svg
```

Les conventions suivantes sont respectées dans tous les modules:

- Chaque fichier d'en-tête est protégé contre les inclusions multiples
  (`#ifndef`/`#define`/`#endif`).
- Toutes les fonctions d'un module, publiques ou non, sont préfixées par le
  nom du module (par exemple `player_print_hand` ou `board_flip`).
- Les fonctions qui ne sont utilisées qu'à l'intérieur d'un module sont
  déclarées `static` et n'apparaissent pas dans son fichier d'en-tête.
- La *docstring* d'une fonction publique se trouve dans le fichier d'en-tête,
  au-dessus de son prototype. Celle d'une fonction `static` se trouve dans le
  fichier `.c`, au-dessus de sa définition.
- Les déclarations sont regroupées en sections (`// Constants`, `// Types`,
  etc.), qui apparaissent toujours dans l'ordre suivant, en omettant celles qui
  sont inutiles: `Constants`, `Types`, `Initialization`, `Queries`, `Actions`,
  `Reading`, `Writing` (ou `Printing`) et `Validation`. Le module `report`, qui
  ne contient qu'une seule catégorie de fonctions, n'a pas de sections.
- Dans un fichier `.c`, les fonctions publiques apparaissent dans le même ordre
  que dans le fichier d'en-tête. Une fonction `static` est définie juste avant
  la première fonction qui l'utilise, dans la même section. Lorsqu'un groupe
  de fonctions `static` est utilisé par une section, il peut aussi former sa
  propre section, placée juste avant (par exemple, les sections `Parsing` et
  `Structure validation` du module `stream`, qui précèdent la section
  `Reading`).
- Les champs d'une structure peuvent être lus par n'importe quel module, mais
  ne sont modifiés que par les fonctions du module qui la définit (par exemple,
  le module `stream` utilise `player_set_hand` pour remplir la main d'un
  joueur).
- Les modules `player`, `board` et `turn` ne signalent aucune erreur: ils
  offrent des fonctions de requête (par exemple `player_is_hand_sorted`), et ce
  sont les modules `game` et `stream` qui signalent les incohérences trouvées.
  De même, lorsqu'une allocation échoue dans le module `player`, la fonction
  concernée l'indique à l'appelant (par exemple, `player_set_name` retourne
  `false`), qui signale alors l'erreur avec `report_out_of_memory`.
- Les ressources allouées dynamiquement sont libérées par une fonction
  `<module>_free` (`player_free`, `game_free`): chaque sous-commande libère la
  partie qu'elle a lue avant de se terminer.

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

## Résumé des sous-commandes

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
| `actions [-t]`   | Afficher les actions possibles du joueur courant, par type  |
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

- `flip <1-9>`: retourner une carte du plateau qui n'a pas été collectée dans
  un trio et qui n'a pas déjà été retournée pendant le tour ;
- `ask <a|b|c> <lowest|highest>`: demander à un *autre* joueur (un joueur ne
  peut pas se demander à lui-même) de révéler sa plus petite ou sa plus grande
  carte encore en main ;
- `show <lowest|highest>`: révéler volontairement sa propre plus petite ou plus
  grande carte.

Une carte révélée reste visible jusqu'à la fin du tour: il est donc impossible
de la révéler une deuxième fois pendant ce même tour. Ainsi, un joueur n'a plus
de carte à révéler lorsque le nombre d'actions `<joueur> lowest` ou `<joueur>
highest` du tour courant est supérieur ou égal au nombre de cartes de sa main;
on ne peut alors plus lui demander de carte (`ask`), et il ne peut plus en
révéler lui-même (`show`).

La sous-commande `actions` permet d'obtenir la liste de toutes les actions que
le joueur courant peut effectuer, compte tenu de ces règles.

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
(triée en ordre croissant). Les noms des joueurs peuvent être de longueur
arbitraire (voir par exemple `examples/long_names.init`), mais ne doivent être
ni vides, ni identiques:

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
`?`. De même, seules les cartes du plateau qui ont déjà été retournées (`K`),
dont la valeur est donc connue, sont affichées ; les autres affichent leur
symbole d'état:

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

## Description détaillée des sous-commandes

Dans les exemples ci-dessous, `a`, `b` et `c` désignent les trois joueurs (dans
l'ordre où ils apparaissent dans le flux, soit Alice, Bob et Charlie dans les
fichiers d'`examples/`). Toutes les sous-commandes lisent leur flux sur l'entrée
standard. Si les arguments sont invalides ou si le flux est incohérent, un
message `error: ...` est écrit sur la sortie d'erreur et le programme se
termine avec le code 1. Si la mémoire vient à manquer (échec d'une allocation
dynamique), le message `error: out of memory` est écrit sur la sortie d'erreur
et le programme se termine avec le code 2.

### `actions [-t|--type <types>]`

Affiche toutes les actions que le joueur courant peut effectuer, une par
ligne, dans la syntaxe des sous-commandes correspondantes. Une action est
possible si elle n'entraîne aucune erreur (voir [Déroulement d'un
tour](#déroulement-dun-tour)):

- `flip <1-9>`, si la carte n'a pas été collectée dans un trio et n'a pas déjà
  été retournée pendant le tour courant ;
- `ask <a|b|c> <lowest|highest>`, si le joueur interrogé n'est pas le joueur
  courant et qu'il lui reste au moins une carte à révéler ;
- `show <lowest|highest>`, s'il reste au joueur courant au moins une carte
  à révéler.

Les actions sont affichées dans l'ordre suivant: d'abord les `flip`, par
position croissante, puis les `ask`, par joueur (`a`, `b`, `c`) puis par
direction (`lowest` avant `highest`), et finalement les `show` (`lowest` avant
`highest`). Par exemple, dans `examples/game02.trio`, c'est au tour de Charlie
(`c`), la carte à la position 3 a été collectée et Alice a déjà révélé sa plus
petite carte pendant le tour:

```sh
trio actions < examples/game02.trio
```

```
flip 1
flip 2
flip 4
flip 5
flip 6
flip 7
flip 8
flip 9
ask a lowest
ask a highest
ask b lowest
ask b highest
show lowest
show highest
```

L'option `-t|--type` permet de n'afficher que certains types d'actions. Sa
valeur est une liste de types séparés par des virgules, choisis parmi `flip`,
`ask` et `show`. Elle peut être donnée comme argument séparé (`-t ask`,
`--type ask`) ou accolée à l'option (`-task`, `--type=ask`). Plus
précisément:

- si l'option n'apparaît pas, tous les types d'actions sont affichés ;
- l'ordre d'affichage des actions demeure celui décrit ci-dessus, peu importe
  l'ordre dans lequel les types sont donnés ;
- un même type peut apparaître plus d'une fois dans la liste ;
- l'option peut apparaître plusieurs fois: les types de chaque occurrence
  s'additionnent (`-t flip -t show` est équivalent à `-t flip,show`) ;
- si aucune action du type demandé n'est possible, rien n'est affiché et le
  code de retour est 0.

```sh
trio actions -t ask < examples/game02.trio
```

```
ask a lowest
ask a highest
ask b lowest
ask b highest
```

```sh
trio actions --type show,ask < examples/game02.trio
```

```
ask a lowest
ask a highest
ask b lowest
ask b highest
show lowest
show highest
```

Les erreurs d'utilisation suivantes sont détectées avant la lecture de l'entrée
standard. Les arguments sont examinés de gauche à droite et seule la première
erreur rencontrée est signalée (code de retour 1):

| Situation                                                       | Message                                  |
| --------------------------------------------------------------- | ---------------------------------------- |
| L'option `-t` ou `--type` n'est suivie d'aucune valeur          | `error: missing value for option 'type'` |
| Un type autre que `flip`, `ask` ou `show`, ou un type vide      | `error: invalid action type 'X'`         |
| Une option inconnue (par exemple `-x` ou `--foo`)               | `error: unknown option 'X'`              |
| Un argument qui n'est pas une option                            | `error: too many arguments`              |

où `X` est la valeur fautive telle qu'elle a été fournie (incluant les tirets
pour une option inconnue). Par exemple:

```sh
trio actions -t flip,,ask < examples/game02.trio   # error: invalid action type ''
trio actions --foo < examples/game02.trio          # error: unknown option '--foo'
```

### `ask <a|b|c> <lowest|highest>`

Demande au joueur indiqué de révéler sa plus petite (`lowest`) ou sa plus
grande (`highest`) carte encore en main, et écrit le flux TRIO mis à jour.
L'action `<joueur> <lowest|highest>` est ajoutée au tour et la carte révélée
devient publiquement connue (le compteur de cartes connues du joueur interrogé
augmente de 1). Si l'action complète un trio, les trois cartes sont plutôt
retirées du jeu: les cartes du joueur qui faisaient partie du trio ne sont plus
comptées comme connues. Un joueur ne peut pas s'interroger lui-même, et on ne
peut pas interroger un joueur qui n'a plus de carte à révéler pendant le tour
(voir [Déroulement d'un tour](#déroulement-dun-tour)):

```sh
trio ask b lowest < examples/game01.trio | trio turn   # Bob's lowest
trio ask a lowest < examples/game01.trio               # error: player 'a' cannot ask themselves
trio ask b lowest < examples/game13.trio               # error: player 'b' has no card left to reveal
```

### `board`

Affiche l'état public du plateau sur une ligne de 9 symboles: la valeur de la
carte si elle a été retournée, `?` si elle n'a jamais été retournée et `_` si
elle a été collectée dans un trio. Par exemple, après `flip 3` sur
`examples/game01.trio`:

```
? ? 11 ? ? ? ? ? ?
```

### `current`

Affiche le nom du joueur dont c'est le tour (par exemple `Alice`).

### `flip <1-9>`

Retourne la carte à la position indiquée du plateau (les positions sont
numérotées de 1 à 9, de gauche à droite dans l'affichage de `board`) et
écrit le flux TRIO mis à jour. La valeur de la carte devient publiquement
connue (`K`) et l'action `board <pos>` est ajoutée au tour. Il est une erreur
de retourner une carte déjà collectée dans un trio (`_`), ainsi qu'une carte
déjà retournée pendant le tour courant, puisqu'elle est encore face visible.
En revanche, une carte connue (`K`) peut être retournée à nouveau lors d'un
tour ultérieur, puisque, comme dans le jeu réel, les cartes retournées sont
remises face cachée à la fin de chaque tour. Si c'est la deuxième ou la troisième
action du tour, elle est résolue comme décrit dans [Déroulement d'un
tour](#déroulement-dun-tour).

```sh
trio flip 3 < examples/game01.trio | trio board   # ? ? 11 ? ? ? ? ? ?
trio flip 5 < examples/game01_after_flip_5.trio   # error: board position 5 was already flipped this turn
```

### `hand <a|b|c>`

Affiche la main complète du joueur indiqué, en ordre croissant, sur une seule
ligne (par exemple `2 3 4 5 8 9 10 12 12`). Contrairement à `view`, cette
sous-commande révèle toutes les cartes, qu'elles soient connues ou non.

### `help`

Affiche l'aide (la liste des sous-commandes). C'est également le comportement
lorsqu'aucune sous-commande n'est fournie. Ne lit pas l'entrée standard.

### `init`

Lit un flux INIT et écrit le flux TRIO correspondant à l'état initial de la
partie: aucune carte du plateau retournée (`board_state` ne contient que des
`?`), aucune carte connue, aucun trio et aucune action dans le tour.

```sh
trio init < examples/game01.init > partie.trio
```

### `known`

Affiche, pour chaque joueur, les cartes de sa main qui sont devenues
publiquement connues (voir la section `known` du flux TRIO). Les plus petites
cartes connues sont affichées avant les plus grandes:

```
Alice: no known card
Bob: lowest card is 2
Charlie: lowest cards are 3 4, highest card is 11
```

### `players`

Affiche le nom des trois joueurs, un par ligne, dans l'ordre `a`, `b`, `c`.
Les noms sont affichés au complet, peu importe leur longueur:

```sh
trio players < examples/long_names.trio
```

```
Alice
Maximilienne-Gabrielle de La Rochefoucauld-Montmorency
Charlie
```

### `score`

Affiche le score (le nombre de trios collectés) de chaque joueur, un par ligne:

```
Alice: 1
Bob: 0
Charlie: 0
```

### `show <lowest|highest>`

Équivalent de `ask`, mais pour le joueur courant: il révèle sa propre plus
petite ou plus grande carte. Il n'est donc pas nécessaire (ni possible) de
spécifier le joueur. Comme pour `ask`, c'est une erreur si le joueur courant
n'a plus de carte à révéler pendant le tour.

```sh
trio show highest < examples/game01.trio | trio known   # Alice: highest card is 12
trio show lowest < examples/game12.trio                 # error: player 'c' has no card left to reveal
```

### `trios`

Affiche la valeur des trios collectés par chaque joueur, en ordre croissant,
ou `none` si le joueur n'en a collecté aucun:

```
Alice: 1
Bob: none
Charlie: none
```

### `turn`

Affiche les actions déjà effectuées pendant le tour courant, une par ligne, ou
`none` si le tour n'a pas encore commencé. Une révélation de carte est affichée
sous la forme `<nom>'s <lowest|highest>` et un retournement de carte du plateau
sous la forme `board <1-9>`:

```
Bob's lowest
board 3
```

### `validate`

Lit un flux TRIO et vérifie sa cohérence. Si le flux est valide, affiche
`valid` et termine avec le code 0. Sinon, signale sur la sortie d'erreur la
*première* incohérence rencontrée (par exemple `error: invalid board value 13`)
et termine avec le code 1.

```sh
trio validate < examples/game01.trio                        # valid
trio validate < examples/invalid/board_invalid_value.invalid  # error: invalid board value 13
```

### `view <a|b|c>`

Lit un flux TRIO et génère le flux VIEW correspondant à ce que le joueur
indiqué peut voir (voir la section [Flux VIEW](#flux-view-trioview)). Sa main
est affichée en entier, alors que celles des autres joueurs ne montrent que
leurs cartes connues. C'est ce flux qu'on transmet à un joueur pour qu'il
décide de sa prochaine action sans connaître les cartes des autres.

```sh
trio view b < examples/game01.trio > bob.view
```

### `winner`

Affiche le nom du joueur qui a collecté le plus de trios, ou `none` si aucun
trio n'a encore été collecté. En cas d'égalité, le premier joueur (dans
l'ordre `a`, `b`, `c`) parmi les ex æquo est affiché.

## Exemple de partie

On part d'un flux INIT, qu'on transforme en flux TRIO, puis on enchaîne
quelques actions en redirigeant chaque sortie vers l'entrée suivante:

```sh
trio init < examples/game01.init | trio ask b lowest | trio flip 3 > partie.trio
trio actions < partie.trio
trio score < partie.trio
trio winner < partie.trio
```
