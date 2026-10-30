# Travail pratique 1: Validation des entrées de l'application `trio`

Ce document décrit le travail pratique 1 du cours [INF3135 Construction et
maintenance de logiciels](https://etudier.uqam.ca/cours?sigle=INF3135) au
trimestre d'automne 2026. Le cours est enseigné par Alexandre Blondin Massé,
professeur au [département d'informatique](http://info.uqam.ca/),
à l'[Université du Québec à Montréal](https://uqam.ca/).

Le travail doit être réalisé de façon individuelle et doit être remis au plus
tard le **18 octobre 2026 à 23h59**. À partir de minuit, une pénalité de **2
points** par heure de retard sera appliquée.

## Objectifs pédagogiques

Les principaux objectifs pédagogiques visés sont les suivants:

- Vous initier au langage de **programmation C**
- Vous habituer à **lire et à comprendre un programme existant** avant de le
  modifier
- Utiliser adéquatement le logiciel de contrôle de versions **Git** pour
  développer une application
- Vous familiariser à la compilation d'un programme à l'aide d'un **Makefile**
  simple
- Vous habituer à décomposer un programme en **petites fonctions**
- Vous familiariser avec le passage d'arguments par **adresse**
- Vous familiariser avec l'utilisation de l'**entrée standard** (`stdin`) et de
  la **sortie standard** (`stdout`)
- Vous familiariser avec le traitement des **arguments** d'un programme et des
  **codes de retour**
- Vous familiariser avec les **tests fonctionnels** écrits avec Bats

## Description du travail

Le dépôt fourni contient une application nommée `trio`, qui permet de simuler
le jeu de cartes [Trio](https://boardgamegeek.com/boardgame/352515/trio), créé
par Kaya Miyano. Cette application lit un *flux* (un texte structuré) sur
l'entrée standard (`stdin`), effectue une action et écrit le résultat sur la
sortie standard (`stdout`):

```sh
trio <sous-commande> [<arguments>] < flux_entrée
```

L'application vous est livrée **presque complète**: toutes les sous-commandes
décrites plus bas fonctionnent correctement, **à condition que les arguments et
les flux fournis soient valides**. Une partie de la validation est déjà écrite
(les valeurs des cartes, le tour, le joueur courant, etc.), mais le programme ne
vérifie ni ses arguments ni la structure du flux: si on lui fournit un argument
invalide ou un flux dont la structure est incorrecte, son comportement est
imprévisible (résultat absurde, plantage, etc.).

Votre travail consiste à **compléter la validation** de ce programme. Plus
précisément, vous devez:

1. Détecter les **erreurs d'utilisation** du programme (sous-commande inconnue,
   argument manquant ou invalide, trop d'arguments)
2. Détecter les **erreurs de structure** d'un flux TRIO fourni sur l'entrée
   standard (section ou clé manquante ou dupliquée, mauvais nombre d'entrées,
   mauvaises clés, section `known` incorrecte)

Les autres vérifications, ainsi que la sous-commande `validate`, sont fournies.

Votre programme devra avoir un comportement très précis vérifié par des tests
fonctionnels. Vous devrez donc vous assurer de ne pas écrire de messages
superflus sur `stdout` ou `stderr` et de bien écrire **tels quels** les
messages d'erreurs.

## Le jeu et le déroulement d'un tour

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

## Validation

### Ce qui est fourni et ce qui reste à faire

Les vérifications décrites dans cette section se répartissent comme suit:

| Vérification | Statut |
| --- | --- |
| [Erreurs d'utilisation](#erreurs-dutilisation) | **à écrire** |
| [Sous-commande `validate`](#la-sous-commande-validate) | fournie |
| Flux TRIO, vérification 1 (champs obligatoires) | **à écrire** |
| Flux TRIO, vérification 2 (nombre d'entrées) | **à écrire** |
| Flux TRIO, vérification 3 (noms des joueurs) | fournie |
| Flux TRIO, vérification 4 (clés des entrées) | **à écrire** |
| Flux TRIO, vérification 5 (section `known`) | **à écrire** |
| Flux TRIO, vérifications 6 à 11 (valeurs, tour, joueur courant, positions collectées, nombre de cartes) | fournies |
| [Actions impossibles](#actions-impossibles) | fournies |

Les vérifications fournies se trouvent dans la section `Validation` de
`src/trio.c`. Vous pouvez vous en inspirer pour écrire les autres. Les
vérifications à écrire doivent s'insérer aux bons endroits dans l'ordre des
vérifications décrit ci-dessous.

### Règles générales

* Lorsque le programme s'exécute de façon normale (sans erreur), le code `0`
  doit être retourné.
* En cas d'erreur (d'utilisation ou de données), le code `1` doit être
  retourné.
* Dans chaque cas d'erreur, **un seul** message est affiché sur le canal
  d'erreur (`stderr`), sur une seule ligne et débutant par `error: `. Rien ne
  doit être écrit sur `stdout`.
* Seule la **première** erreur rencontrée est signalée. L'ordre des
  vérifications décrit plus bas est donc important.
* Les vérifications se font dans l'ordre suivant:
    1. Les arguments de la ligne de commande (avant même de lire `stdin`)
    2. Le flux TRIO lu sur `stdin` (avant d'exécuter la sous-commande)
    3. Les actions impossibles (`ask` et `flip`)
* Le flux INIT lu par la sous-commande `init` n'est **pas** validé dans ce
  travail.

### Erreurs d'utilisation

Les vérifications sont faites dans l'ordre indiqué pour chaque sous-commande.
Dans les messages, `X` représente l'argument fautif tel qu'il a été fourni.

| Sous-commande | Vérifications (dans l'ordre) |
| --- | --- |
| `hand`, `view` | 1. clé absente: `error: missing player key`<br>2. trop d'arguments: `error: too many arguments`<br>3. clé qui n'est pas exactement `a`, `b` ou `c`: `error: invalid player key 'X'` |
| `flip` | 1. position absente: `error: missing board position`<br>2. trop d'arguments: `error: too many arguments`<br>3. position qui n'est pas exactement un chiffre de `1` à `9`: `error: invalid board position 'X'` |
| `ask` | 1. clé absente: `error: missing player key`<br>2. clé invalide: `error: invalid player key 'X'`<br>3. direction absente: `error: missing direction`<br>4. trop d'arguments: `error: too many arguments`<br>5. direction qui n'est pas `lowest` ou `highest`: `error: invalid direction 'X'` |
| `show` | 1. direction absente: `error: missing direction`<br>2. trop d'arguments: `error: too many arguments`<br>3. direction invalide: `error: invalid direction 'X'` |
| toute autre sous-commande, reconnue ou non (`help`, `board`, `validate`, `foo`, etc.) ou aucune | 1. un argument supplémentaire est fourni: `error: too many arguments`<br>2. sous-commande non reconnue: `error: unknown subcommand 'X'` |

Par exemple:

```
$ bin/trio hand d
error: invalid player key 'd'
$ bin/trio foo
error: unknown subcommand 'foo'
```

### La sous-commande `validate`

La sous-commande `validate` (déjà fournie) lit un flux TRIO sur `stdin` et le
valide selon les règles décrites dans la section suivante. Si le flux est
valide, elle affiche `valid` sur `stdout` et retourne `0`. Sinon, elle affiche
l'erreur correspondante sur `stderr` et retourne `1`.

```
$ bin/trio validate < examples/game01.trio
valid
$ bin/trio validate < examples/invalid/board_invalid_value.invalid
error: invalid board value 13
```

Toutes les autres sous-commandes qui lisent un flux TRIO (`ask`, `board`,
`current`, `flip`, `hand`, `known`, `players`, `score`, `show`, `trios`,
`turn`, `view` et `winner`) doivent également valider leur flux avant de
s'exécuter et retourner la même erreur que `validate` si celui-ci est invalide.

### Erreurs dans un flux TRIO

Les vérifications suivantes doivent être faites **dans cet ordre**. Dans les
messages, les éléments en majuscules (`P`, `N`, `V`, etc.) doivent être
remplacés par les valeurs concernées. Les joueurs sont désignés par leur clé
(`a`, `b` ou `c`) et non par leur nom, sauf indication contraire.

**1. Champs obligatoires.** Les huit champs suivants doivent apparaître
exactement une fois. On les vérifie dans l'ordre où ils sont énumérés et on
signale le premier problème trouvé. Les champs `players`, `turn`, `known`,
`trios` et `hands` sont des *sections* (`section`), alors que `current`,
`board_state` et `board` sont des *clés* (`key`).

| Champ | Champ absent | Champ dupliqué |
| --- | --- | --- |
| `players` | `error: missing section 'players'` | `error: duplicate section 'players'` |
| `current` | `error: missing key 'current'` | `error: duplicate key 'current'` |
| `turn` | `error: missing section 'turn'` | `error: duplicate section 'turn'` |
| `board_state` | `error: missing key 'board_state'` | `error: duplicate key 'board_state'` |
| `known` | `error: missing section 'known'` | `error: duplicate section 'known'` |
| `trios` | `error: missing section 'trios'` | `error: duplicate section 'trios'` |
| `board` | `error: missing key 'board'` | `error: duplicate key 'board'` |
| `hands` | `error: missing section 'hands'` | `error: duplicate section 'hands'` |

**2. Nombre d'entrées.** On vérifie, dans cet ordre:

| Élément | Condition | Message |
| --- | --- | --- |
| section `players` | exactement 3 entrées | `error: players section must have exactly 3 entries` |
| section `trios` | exactement 3 entrées | `error: trios section must have exactly 3 entries` |
| section `hands` | exactement 3 entrées | `error: hands section must have exactly 3 entries` |
| clé `board` | exactement 9 valeurs | `error: board must have exactly 9 values` |
| clé `board_state` | exactement 9 valeurs | `error: board_state must have exactly 9 values` |

**3. Noms des joueurs.** On vérifie d'abord qu'aucun nom n'est vide, puis
qu'aucun nom n'est en double:

* `error: player 'P' has an empty name`, où `P` est la clé du premier joueur
  (`a`, `b`, `c`) dont le nom est vide
* `error: duplicate player name 'NAME'`, où `NAME` est le nom en double (cette
  fois, c'est bien le nom du joueur qui est affiché)

**4. Clés des entrées.** Dans les sections `players`, `trios` puis `hands`
(dans cet ordre), les trois entrées doivent avoir pour clés `a`, `b` et `c`,
dans cet ordre. Pour la première entrée fautive d'une section, on affiche:

* `error: expected key 'E' in SECTION section, got 'G'`

où `E` est la clé attendue, `SECTION` est le nom de la section (`players`,
`trios` ou `hands`) et `G` est la clé trouvée.

**5. Section `known`.** Pour chaque joueur `a`, `b` puis `c`, les clés `lowest`
puis `highest` doivent apparaître exactement une fois. Pour chacune, on vérifie
d'abord si elle est absente, puis si elle est dupliquée:

* `error: missing 'lowest' for player 'P' in known section`
* `error: duplicate 'lowest' for player 'P' in known section`
* `error: missing 'highest' for player 'P' in known section`
* `error: duplicate 'highest' for player 'P' in known section`

**6. Valeurs.** On vérifie, dans cet ordre:

| Vérification | Message |
| --- | --- |
| Chaque valeur de `board_state` doit être `?`, `K` ou `_` | `error: invalid board_state value 'C'` |
| Chaque valeur de `board` doit être entre 1 et 12, sauf pour une position dont l'état est `_` | `error: invalid board value V` |
| Chaque valeur de `trios` doit être entre 1 et 12 | `error: invalid trios value V` |
| Les valeurs de `trios` de chaque joueur doivent être en ordre croissant | `error: trios of player 'P' are not sorted` |
| Chaque valeur de `hands` doit être entre 1 et 12 | `error: invalid hand value V` |
| Chaque main doit être en ordre croissant | `error: hand of player 'P' is not sorted` |
| Chaque valeur `lowest` de `known` doit être entre 0 et 2, puis ne pas dépasser la taille de la main du joueur | `error: invalid known lowest value V`, puis `error: known_lowest of player 'P' (V) exceeds hand size (S)` |
| Chaque valeur `highest` de `known` doit être entre 0 et 2, puis ne pas dépasser la taille de la main du joueur | `error: invalid known highest value V`, puis `error: known_highest of player 'P' (V) exceeds hand size (S)` |

Pour ces deux dernières lignes, les joueurs sont vérifiés dans l'ordre `a`, `b`
puis `c`, et pour chacun on vérifie `lowest` puis `highest`. Les tests sur les
valeurs d'un même type (par exemple les valeurs de `hands`) sont faits dans
l'ordre où elles apparaissent dans le flux.

**7. Actions du tour.** Chaque action de la section `turn` doit avoir la forme
`<a|b|c> <lowest|highest>` ou `board <1-9>`. Sinon, on affiche `error: invalid
turn action 'ACTION'`, où `ACTION` est le texte de l'action fautive (sans le
tiret initial).

**8. Cohérence des actions du tour.** Si la section `turn` contient deux
actions, celles-ci doivent révéler des cartes de même valeur (autrement, le
tour aurait dû se terminer). Sinon, on affiche `error: turn actions reveal
different values (V0 and V1)`, où `V0` et `V1` sont les valeurs révélées par la
première et la seconde action. La fonction `get_action_value` fournie dans
`src/trio.c` permet de calculer la valeur révélée par une action.

**9. Joueur courant.** La clé `current` doit être `a`, `b` ou `c`. Sinon, on
affiche `error: invalid current player key 'C'`.

**10. Positions collectées.** Chaque position de `board_state` dont l'état est
`_` doit avoir une valeur (dans `board`) qui apparaît dans les `trios` d'au
moins un joueur. Sinon, pour la première position fautive (numérotée à partir
de 1), on affiche `error: taken board position POS (value V) is not in any
player's trios`.

**11. Nombre de cartes.** Chacune des valeurs de 1 à 12 doit apparaître
exactement 3 fois dans l'ensemble du jeu. On compte une occurrence pour chaque
apparition dans une main, une occurrence pour chaque position du plateau dont
l'état n'est pas `_`, et **3** occurrences pour chaque apparition dans les
`trios` d'un joueur. Pour la plus petite valeur fautive, on affiche `error:
value V appears N times (expected 3)`.

Des exemples de flux invalides (extension `.invalid`) sont donnés dans le
répertoire [`examples/invalid`](examples/invalid). Les tests fonctionnels du
répertoire [`bats`](bats) montrent le comportement attendu pour chacun d'eux.

### Actions impossibles

Une fois le flux TRIO validé, deux sous-commandes peuvent encore échouer parce
que l'action demandée est impossible dans l'état courant de la partie:

* `ask <a|b|c> <lowest|highest>`: le joueur courant ne peut pas s'interroger
  lui-même. On affiche `error: player 'P' cannot ask themselves`, où `P` est la
  clé du joueur.
* `flip <1-9>`: on ne peut pas retourner une carte déjà collectée dans un trio
  (dont l'état est `_`). On affiche `error: board position POS is already taken`.

Dans les deux cas, le code `1` est retourné et rien n'est écrit sur `stdout`.

## Hypothèses simplificatrices

Vous pouvez faire certaines hypothèses qui réduisent le nombre de cas d'erreur
potentiels à gérer. Plus précisément, vous pouvez supposer, sans le valider,
que:

* Chaque ligne d'un flux TRIO contient au plus 49 caractères
* Les en-têtes de section (`players:`, `turn:`, etc.), les clés (`current:`,
  `board:`, etc.) et l'indentation respectent le format décrit plus haut
* Les seules erreurs présentes dans un flux sont celles décrites dans la
  section [Validation](#validation)

## Tâches à accomplir

Afin de compléter ce travail pratique, vous devrez suivre les étapes suivantes:

1. Créez un clone (*fork*) du [dépôt du
   projet](https://gitlab.info.uqam.ca/inf31351/20263/inf3135-263-tp1)
2. Assurez-vous que le dépôt soit privé, pour éviter le plagiat
3. Donnez accès à votre dépôt à l'utilisateur `blondin_al` en mode *Maintainer*
   (pour la correction)
4. Familiarisez-vous avec le contenu du dépôt, en étudiant chacun des fichiers
   (`id.md`, `README.md`, `sujet-tp1.md`, répertoires `src`, `bats` et
   `examples`, `.gitlab-ci.yml`, etc.)
5. Compilez le programme, lancez la suite de tests et essayez chacune des
   sous-commandes sur les fichiers du répertoire `examples`
6. Commencez votre développement en versionnant fréquemment l'évolution de
   votre projet avec Git. La qualité de votre versionnement sera évaluée, il
   est donc important de sauvegarder (*commit*) chaque fois que vous avez
   terminé une petite tâche.
7. Complétez le fichier `id.md` avec votre nom, votre prénom et votre code
   permanent
8. Complétez le fichier `README.md` en respectant le format Markdown et en
   tenant compte des instructions qui y sont présentes.
9. Complétez le fichier `src/trio.c` afin d'ajouter la validation.

### Clone et création du dépôt

Vous devez cloner le dépôt fourni et l'héberger sur la plateforme [Gitlab du
département](https://gitlab.info.uqam.ca/). Votre dépôt devra se nommer
**exactement** `inf3135-263-tp1` et l'URL devra être **exactement**
`https://gitlab.info.uqam.ca/<utilisateur>/inf3135-263-tp1`, où `<utilisateur>`
doit être remplacé par votre nom d'utilisateur. Il doit être **privé** et
accessible seulement par vous et par l'utilisateur `blondin_al`.

### Fichier `src/trio.c`

Le fichier `src/trio.c` contient tout le programme, à l'exception de la
validation des arguments et de la validation de la structure d'un flux TRIO. Il
est organisé en sections:

* `Constants` et `Types`: les constantes et les structures qui décrivent
  l'état d'une partie (`struct GameState`)
* `Parsing`: la lecture d'un flux sur `stdin` (`read_game_state`)
* `Printing`: l'affichage des résultats, dont l'aide
* `Error reporting` et `Validation`: les messages d'erreur et les vérifications
  déjà fournis (`validate_game_state`)
* `Subcommands`: l'exécution de chacune des sous-commandes (`run_*`)
* `CLI` et `Main`: l'aiguillage vers la bonne sous-commande

Le code de lecture ne conserve que ce dont les sous-commandes ont besoin. Vous
devrez probablement lui faire mémoriser d'autres informations (par exemple, le
nombre de fois qu'un champ est apparu ou le nombre d'entrées d'une section)
afin de pouvoir détecter les erreurs. Il est permis de modifier les structures
et les fonctions existantes, d'en ajouter de nouvelles et de modifier leurs
paramètres. Prenez toutefois soin de ne pas changer le comportement du
programme sur les flux valides, qui est vérifié par les tests fournis.

La fonction `read_trio_stream` est appelée par toutes les sous-commandes qui
lisent un flux TRIO (mais pas par `init`). Elle lit le flux puis appelle
`validate_game_state`, qui enchaîne les vérifications fournies.

Le Makefile ne compile que le fichier `src/trio.c`, avec le standard **C11**
(`-std=c11`) et les options `-Wall -Wextra -Wpedantic`. Il est interdit
d'utiliser l'allocation dynamique (voir la section
[Pénalités](#pénalités)).

### Docstrings

Toutes les fonctions de `src/trio.c`, sans exception, doivent avoir une
*docstring* qui suit le format déjà utilisé dans le fichier: une description
en une ou quelques phrases, suivie, s'il y a lieu, des champs `@param` (un par
paramètre), `@effect` et `@return`, dans cet ordre. Par exemple:

```c
/**
 * Reads and validates a TRIO stream from stdin into the game state
 *
 * @param game  The game state to populate
 * @effect      Reads a stream from `stdin`; terminates the program if it is
 *              invalid (see `validate_game_state`)
 */
void read_trio_stream(struct GameState *game) {
```

Le champ `@effect` documente les effets d'une fonction sur le monde extérieur
au programme: ce qu'elle lit sur `stdin`, ce qu'elle écrit sur `stdout` ou
`stderr`, et si elle peut terminer le programme (`exit`).

### Makefile

Un Makefile est fourni afin d'automatiser certaines tâches (`make build`, `make
test`, `make clean`). Normalement, vous ne devriez pas avoir besoin de le
modifier.

### Tests fonctionnels

Vous pouvez en tout temps lancer les tests fonctionnels à l'aide de la commande

```sh
$ make test
```

Initialement, les 60 tests qui vérifient les fonctionnalités que vous devez
écrire sont désactivés avec la commande `skip`. Au fur et à mesure que vous
progressez dans votre travail, vous pouvez activer les tests en supprimant la
ligne `skip`. Les autres tests passent dès le départ et doivent continuer
à passer.

### Fichier `id.md`

Le fichier `id.md` sert à vous identifier. Remplacez simplement chacune des
trois valeurs (nom, prénom et code permanent) en conservant le format du
fichier, sans ajouter de mise en forme, car il pourrait être lu de façon
automatique. Ce fichier contient également la section « Utilisation de l'IA
générative » décrite plus bas.

### Fichier `README.md`

Le fichier `README.md` livré dans le dépôt documente l'application `trio` telle
qu'elle fonctionne au départ, avant que vous n'y ajoutiez de la validation.
Vous devez le tenir à jour tout au long de votre travail, de façon à ce qu'il
documente fidèlement votre programme final.

Vous devez utiliser la syntaxe Markdown pour écrire une documentation claire et
lisible. Vous pouvez en tout temps vérifier localement le fichier HTML produit
sur votre machine à l'aide de [Pandoc](https://pandoc.org/). Il est aussi
conseillé de vérifier, avant la remise finale, que le résultat produit sur la
page d'accueil de GitLab est celui auquel vous vous attendez.

Il est acceptable de recopier tels quels des passages du fichier
`sujet-tp1.md` dans le fichier `README.md` que vous remettrez.

Plus précisément, vous devez apporter les modifications suivantes au fichier
`README.md`:

- dans la section « Flux TRIO », le paragraphe qui décrit ce que vérifie la
  sous-commande `validate` ;
- la section « `validate` », dans « Description détaillée des sous-commandes
  » ;
- l'introduction de la section « Description détaillée des sous-commandes »,
  à laquelle vous pouvez ajouter une description du comportement du programme
  en cas d'argument invalide ou de flux incohérent.

Évitez d'abuser du gras, de l'italique et du HTML brut dans le fichier
`README.md`. Exploitez au maximum les listes à puces et formatez les noms de
fichier et le code à l'aide des apostrophes inversés. Finalement, soignez la
qualité de la langue, qui sera prise en considération dans le fichier
`README.md`.

### Git

Il est important de suivre l'évolution de votre projet à l'aide de Git. Vous
devez cloner (à l'aide du bouton *fork*) le gabarit du projet fourni et ajouter
vos modifications à l'aide de *commits*. En particulier, il est possible que
des corrections ultérieures soient apportées à l'énoncé que vous pourrez
récupérer facilement s'il y a un historique **commun**.

N'oubliez pas de bien configurer votre fichier `.gitconfig` qui permet de vous
identifier comme auteur de *commits*, en y indiquant vos **véritables** prénom,
nom et courriel.

Les messages de *commit* doivent suivre [la convention de Chris
Beams](https://chris.beams.io/posts/git-commit/), adaptée au français:

1. Séparer le sujet (la première ligne) du corps (le reste du message) par une
   ligne vide
2. Limiter le sujet à 50 caractères
3. Commencer le message par une lettre majuscule
4. Ne pas terminer le sujet avec un point
5. Utiliser un verbe à l'indicatif présent comme premier mot du sujet
6. Limiter les lignes du corps du message à 72 caractères
7. Utiliser le corps pour expliquer *ce que* (*what*) la modification apporte
   et *pourquoi* (*why*) elle apporte cette modification, plutôt que *comment*
   (*how*) elle apporte une modification

Vous pouvez vous inspirer des messages de *commit* utilisés dans tous les
dépôts partagés par l'enseignant dans le cadre du cours.

Finalement, n'oubliez pas d'inclure ou de mettre à jour les fichiers
`.gitignore` en fonction de votre environnement de développement. Aussi,
assurez-vous de ne pas versionner de fichiers inutiles, incluant les artéfacts
produits.

### Langue

Comme vous l'avez constaté, le projet est développé dans deux langues, soit le
français et l'anglais. C'est une réalité avec laquelle vous allez peut-être
devoir composer dans votre future carrière. Dans le cadre de ce travail
pratique, vous devez suivre les règles suivantes:

* Tous les messages de *commit* doivent être rédigés en français
* Le fichier `README.md` doit être rédigé en français
* Les commentaires et la documentation du code source (fichier `.c`, fichier
  `.bats`, etc.) doivent être rédigés en anglais

Cette convention n'est pas universelle, mais elle est souvent employée dans les
milieux bilingues.

### Utilisation de l'IA générative

Le fichier `id.md` contient une section « Utilisation de l'IA générative » dans
laquelle vous devez **autodéclarer** dans quelle mesure vous avez utilisé des
outils d'IA générative pour réaliser ce travail, en cochant le niveau
d'utilisation qui correspond à votre situation (du niveau 0, aucune
utilisation, au niveau 5, génération quasi complète) et, le cas échéant, en
précisant les outils et la façon dont vous les avez utilisés.

Cette déclaration doit refléter honnêtement votre utilisation réelle. Une
**pénalité pourrait être appliquée** si votre autodéclaration ne semble pas
cohérente avec la réalité (voir la section [Pénalités](#pénalités)).

### Correction

L'exécution de votre programme sera vérifiée automatiquement grâce à une suite
de tests rédigée en [Bats](https://github.com/bats-core/bats-core). Vous n'avez
pas à installer Bats, qui est livré dans ce dépôt dans le répertoire `bats`.
Les tests utilisés pour la correction sont ceux du répertoire `bats` (dans les
fichiers de la forme `test*.bats`). Il suffit d'entrer la commande

```sh
$ make test
```

pour lancer la suite de tests.

Cependant, prenez note que la couverture de tests n'est pas **complète**. Si
vous avez un doute sur le comportement attendu d'une certaine situation, c'est
votre responsabilité de poser des questions pour obtenir des précisions.

### Barème

Les critères d'évaluation sont les suivants:

| Critère             |  Points |
|:--------------------|--------:|
| Fonctionnalité      |     /60 |
| Qualité du code     |     /15 |
| Documentation       |     /15 |
| Utilisation de Git  |     /10 |
| Total               |    /100 |

Plus précisément, les éléments suivants seront pris en compte:

- **Fonctionnalité (60 points)**: Le programme passe les 60 tests désactivés au
  départ avec la commande `skip` (1 point par test). Les autres tests, qui sont
  actifs dès le départ, doivent continuer à réussir: une pénalité de **1
  point** est appliquée pour chacun de ces tests qui échoue (la note de
  fonctionnalité ne peut cependant pas être négative).

- **Qualité du code (15 points)**: Les identifiants utilisés sont significatifs
  et ont une syntaxe uniforme, le code est bien indenté, il y a de l'aération
  autour des opérateurs et des parenthèses, le programme est simple et lisible.
  Pas de bout de code en commentaire, de commentaires inutiles ou de
  commentaires paraphrasant le code. Pas de valeur magique répétées. Le code
  doit être bien factorisé (pas de redondance). Il est décomposé en petites
  fonctions qui effectuent des tâches spécifiques. *Note*: si votre style est
  impeccable mais que votre travail est peu avancé, vous aurez peu de points
  pour cette partie.

- **Documentation (15 points)**: Le fichier `README.md` contient toute
  l'information demandée et utilise adéquatement le format Markdown. Toutes les
  fonctions sans exception ont une *docstring* qui suit le format décrit dans
  la section [Docstrings](#docstrings) (`@param`, `@effect` et `@return`,
  selon le cas). La rédaction est soignée et contient peu ou pas de fautes
  (typographiques, d'orthographe et de grammaire).

- **Utilisation de Git (10 points)**: Les modifications sont réparties en
  *commits* atomiques. Seuls les fichiers pertinents sont versionnés et le
  fichier `.gitignore` est complet. Les messages de *commit* sont
  significatifs, uniformes et suivent la convention suggérée plus haut.

### Pénalités

Des pénalités (jusqu'à hauteur de **100%**) pourront être appliquées si les
contraintes suivantes ne sont pas respectées:

* Votre programme doit compiler sans erreur et sans avertissement lorsqu'on
  lance la commande `make`
* Votre nom, votre prénom et votre code permanent doivent être indiqués dans
  le fichier `id.md`
* Votre dépôt doit être un *fork* du [gabarit
  fourni](https://gitlab.info.uqam.ca/inf31351/20263/inf3135-263-tp1).
* Votre dépôt doit être **privé**.
* Votre dépôt doit se nommer **exactement** `inf3135-263-tp1`
* L'URL de votre dépôt doit être **exactement**
  `https://gitlab.info.uqam.ca/<utilisateur>/inf3135-263-tp1` où
  `<utilisateur>` doit être remplacé par votre identifiant
* L'utilisateur `blondin_al` doit avoir accès à votre projet en mode
  *Maintainer*.
* Il est interdit d'utiliser l'**allocation dynamique** dans ce travail
  (fonctions `malloc`, `calloc`, `realloc`, `free`).
* Votre autodéclaration d'utilisation de l'IA générative doit sembler
  cohérente avec la réalité (voir la section [Utilisation de l'IA
  générative](#utilisation-de-lia-générative))

## Remise

La remise se fait automatiquement en ajoutant l'utilisateur `blondin_al` en
mode *Maintainer*, vous n'avez rien de plus à faire. À moins d'indication
contraire de votre part, ce sera le dernier (*commit*) disponible sur votre
branche `master` qui sera considéré pour la correction.

Le travail doit être remis au plus tard le **18 octobre 2026 à 23h59**.
À partir de minuit, une pénalité de **2 points** par heure de retard sera
appliquée.
