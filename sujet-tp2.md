# Travail pratique 2: Extension de l'application `trio`

Ce document décrit le travail pratique 2 du cours [INF3135 Construction et
maintenance de logiciels](https://etudier.uqam.ca/cours?sigle=INF3135) au
trimestre d'automne 2026. Le cours est enseigné par Alexandre Blondin Massé,
professeur au [département d'informatique](http://info.uqam.ca/),
à l'[Université du Québec à Montréal](https://uqam.ca/).

Le travail doit être accompli de façon **individuelle**. Il doit être remis au
plus tard le **dimanche 29 novembre 2026 à 23h59**. À partir de minuit, une
pénalité de **2 points** par heure de retard sera appliquée.

## Objectifs pédagogiques

Les principaux objectifs pédagogiques visés sont les suivants:

* Approfondir votre maîtrise du langage de **programmation C**
* Vous familiariser avec un **programme modulaire**, composé de plusieurs
  modules (fichiers `.h` et `.c`) ayant chacun une responsabilité claire, et
  apprendre à le modifier sans en dégrader la structure
* Vous familiariser avec la **compilation séparée** d'un programme modulaire
  à l'aide d'un **Makefile**
* Organiser adéquatement votre développement à l'aide des **branches** d'un
  logiciel de contrôle de versions (Git)
* Utiliser correctement l'**allocation dynamique** de la mémoire, sans
  introduire de fuite
* Traiter des **options** sur la ligne de commande
* Vous habituer à suivre un **style de programmation imposé**
* Rédiger des **tests fonctionnels** couvrant les modifications que vous avez
  apportées à l'application
* Vous assurer de ne pas introduire de **régression** lorsque vous apportez des
  modifications à un programme
* Mettre à jour la **documentation** pour refléter les modifications apportées
  à l'application

## Description du travail

Lors du [travail pratique 1](sujet-tp1.md), vous avez complété la validation
d'une application nommée `trio`, qui permet de simuler le jeu de cartes
[Trio](https://boardgamegeek.com/boardgame/352515/trio). Dans ce deuxième
travail, vous devez apporter différentes modifications à cette application,
que ce soit pour corriger des comportements incorrects, pour lever certaines
limitations ou pour ajouter de nouvelles fonctionnalités.

Afin de s'assurer que tout le monde travaille à partir de la même base et pour
faciliter la correction, nous vous fournissons la solution du premier travail
pratique. Cependant, celle-ci a été **réorganisée en plusieurs modules**:
plutôt que d'être contenu dans un seul fichier `src/trio.c` de plus de 2000
lignes, le code est maintenant réparti dans sept modules, décrits dans la
section [Structure du code source](#structure-du-code-source). Le
comportement de l'application, lui, est exactement le même.

Vous devrez donc dupliquer (*fork*) le dépôt fourni dans votre espace
personnel, le rendre privé (afin d'éviter le plagiat) et donner accès
à l'utilisateur `blondin_al` en mode *Maintainer*, comme pour le premier
travail.

Vous devez accomplir les 4 tâches suivantes:

1. `impossible-actions`: Interdire les actions qui révéleraient de nouveau une
   carte déjà révélée pendant le tour courant
2. `unbounded-names`: Supporter des noms de joueurs de longueur arbitraire
   à l'aide de l'allocation dynamique
3. `actions-subcommand`: Introduire la sous-commande `actions`
4. `actions-type-option`: Introduire l'option `-t|--type` à la sous-commande
   `actions`

Ces tâches sont détaillées dans les sections suivantes. Noter qu'elles doivent
être réparties sur des branches nommées exactement `impossible-actions`,
`unbounded-names`, `actions-subcommand` et `actions-type-option`, en suivant la
syntaxe `kebab-case` pour la nomenclature.

## Organisation des branches

Les branches doivent être organisées de la façon suivante:

* Les branches `impossible-actions` et `unbounded-names` sont créées à partir
  de la branche `master`. Elles sont **indépendantes** l'une de l'autre: aucun
  *commit* de l'une ne doit apparaître dans l'autre.
* La branche `actions-subcommand` est créée à partir de la branche
  `impossible-actions`, une fois la tâche 1 terminée, puisque la tâche 3
  réutilise les règles introduites à la tâche 1.
* La branche `actions-type-option` est créée à partir de la branche
  `actions-subcommand`, une fois la tâche 3 terminée.

Autrement dit, l'historique attendu ressemble à ceci:

```
      o---o---o  unbounded-names
     /
o---o  master
     \
      o---o  impossible-actions
           \
            o---o---o---o  actions-subcommand
                         \
                          o---o---o  actions-type-option
```

Il est demandé de ne pas fusionner vos branches dans `master`.

## Tâches préliminaires à accomplir

Dans un premier temps, vous devez accomplir les actions suivantes:

1. Lisez le sujet du travail jusqu'à la fin
2. Créez un clone (*fork*) du [dépôt du
   projet](https://gitlab.info.uqam.ca/inf31351/20263/inf3135-263-tp2)
3. Assurez-vous que le dépôt soit privé, pour éviter le plagiat
4. Donnez accès à votre dépôt à l'utilisateur `blondin_al` en mode
   *Maintainer* (pour la correction)
5. Familiarisez-vous avec le contenu du dépôt, en étudiant chacun des fichiers
   présents (`id.md`, `README.md`, `sujet-tp1.md`, `sujet-tp2.md`, répertoires
   `src`, `bats`, `examples` et `doc`, `.gitlab-ci.yml`, etc.). Lisez en particulier
   la section « Structure du projet » du fichier `README.md`.
6. Complétez le fichier `id.md` (identification et utilisation de l'IA
   générative, comme au travail pratique 1), directement sur la branche
   `master`
7. Testez les différentes cibles du Makefile, notamment `make build`, `make
   test` et `make clean`

Vous êtes maintenant prêt ou prête à commencer les tâches demandées!

## Structure du code source

Le code source est découpé en modules, chacun étant formé d'un fichier
d'en-tête (`.h`), qui déclare son interface publique, et d'un fichier
d'implémentation (`.c`):

| Module        | Type             | Responsabilité                                                                                                |
| ------------- | ---------------- | ------------------------------------------------------------------------------------------------------------- |
| `report`      |                  | Signalement des erreurs: chaque fonction affiche un message sur `stderr` et termine le programme              |
| `player`      | `struct Player`  | Un joueur: nom, main, trios collectés et cartes connues                                                       |
| `board`       | `struct Board`   | Le plateau: valeur et état (caché, connu ou collecté) de chacune des 9 positions                              |
| `turn`        | `struct Turn`    | Les actions effectuées pendant le tour courant et leur format texte (`b lowest`, `board 5`)                   |
| `game`        | `struct Game`    | Une partie: joueurs, joueur courant, plateau et tour; règles du jeu et validation de la cohérence d'une partie |
| `stream`      |                  | Lecture et écriture des flux INIT, TRIO et VIEW; validation de la structure d'un flux TRIO                    |
| `subcommands` |                  | Exécution de chacune des sous-commandes                                                                       |

Le fichier `trio.c` contient la fonction `main`, la validation des arguments
de la ligne de commande, l'aiguillage vers la bonne sous-commande et l'aide.

Les dépendances entre les modules sont organisées en couches, sans dépendance
circulaire (voir le diagramme dans le fichier `README.md`). Toutes vos
modifications doivent respecter les conventions décrites dans la section
« Structure du projet » du fichier `README.md`. En particulier:

* Chaque morceau de code doit être placé dans le module dont il relève. Par
  exemple, une fonction qui détermine si une carte du plateau peut être
  retournée relève des règles du jeu, et non de l'affichage ou de la lecture
  d'un flux.
* Toutes les fonctions d'un module, publiques ou non, sont préfixées par le
  nom du module.
* Les fonctions qui ne sont utilisées qu'à l'intérieur d'un module sont
  déclarées `static` et n'apparaissent pas dans son fichier d'en-tête.
* La *docstring* d'une fonction publique se trouve dans le fichier d'en-tête;
  celle d'une fonction `static` se trouve dans le fichier `.c`. Le format des
  *docstrings* demeure celui du travail pratique 1 (`@param`, `@effect`,
  `@return`).
* Les déclarations sont regroupées en sections, qui apparaissent toujours
  dans l'ordre suivant, en omettant celles qui sont inutiles: `Constants`,
  `Types`, `Initialization`, `Queries`, `Actions`, `Reading`, `Writing` (ou
  `Printing`) et `Validation`. Une nouvelle fonction doit donc être placée
  dans la section qui correspond à son rôle.
* Dans un fichier `.c`, les fonctions publiques apparaissent dans le même
  ordre que dans le fichier d'en-tête, et une fonction `static` est définie
  juste avant la première fonction qui l'utilise.
* Les champs d'une structure ne sont modifiés que par les fonctions du module
  qui la définit.
* Les modules `player`, `board` et `turn` ne signalent aucune erreur: ce sont
  les modules qui les utilisent qui appellent les fonctions `report_*`.
* Il ne doit pas y avoir de dépendance circulaire entre les modules, et
  chaque fichier n'inclut que les en-têtes dont il a réellement besoin.

Si vous ajoutez un module, ou si la responsabilité d'un module change, vous
devez mettre à jour la section « Structure du projet » du fichier `README.md`.

Le Makefile effectue une compilation séparée de tous les fichiers `src/*.c`:
vous n'avez donc pas besoin de le modifier si vous ajoutez un module.

## Tâche 1: `impossible-actions`

Dans le jeu Trio, une carte qui a déjà été révélée pendant un tour reste
visible jusqu'à la fin de ce tour: il est donc impossible de la révéler une
deuxième fois. Or, l'application `trio` permet actuellement deux actions qui
violent cette règle:

* Retourner une carte du plateau qui a déjà été retournée pendant le tour
  courant. Par exemple, dans le flux `examples/game01_after_flip_5.trio`,
  Alice vient de retourner la carte à la position 5, et pourtant la commande
  `bin/trio flip 5 < examples/game01_after_flip_5.trio` est acceptée. Notez
  que cette restriction ne concerne que le tour courant: comme dans le jeu
  réel, les cartes retournées sont remises face cachée à la fin de chaque
  tour. L'état `K` de `board_state` indique seulement que la valeur d'une
  carte est déjà connue, et non qu'elle est face visible. Il demeure donc
  permis de retourner une carte `K` qui a été retournée lors d'un tour
  précédent.
* Demander à un joueur (`ask`) ou à soi-même (`show`) de révéler une carte
  alors que toutes les cartes de sa main ont déjà été révélées pendant le tour
  courant. Par exemple, si Bob n'a plus que 2 cartes en main et que les
  actions `b lowest` et `b highest` ont déjà été effectuées pendant le tour,
  il ne lui reste aucune carte à révéler.

Plus précisément, un joueur `X` n'a plus de carte à révéler lorsque le nombre
d'actions de la forme `X lowest` ou `X highest` dans le tour courant est
supérieur ou égal au nombre de cartes de sa main.

Vous devez détecter ces deux situations, après la validation du flux TRIO et
après les vérifications d'actions impossibles déjà existantes, en affichant
le message correspondant sur la sortie d'erreur et en retournant le code `1`:

| Sous-commande | Vérifications (dans l'ordre)                                                                                                                                     |
| ------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `flip P`      | 1. position collectée (existant): `error: board position P is already taken`<br>2. position déjà retournée pendant le tour: `error: board position P was already flipped this turn` |
| `ask X D`     | 1. joueur courant (existant): `error: player 'X' cannot ask themselves`<br>2. aucune carte à révéler: `error: player 'X' has no card left to reveal` |
| `show D`      | 1. aucune carte à révéler: `error: player 'X' has no card left to reveal`, où `X` est la clé du joueur courant |

Par exemple:

```
$ bin/trio flip 5 < examples/game01_after_flip_5.trio
error: board position 5 was already flipped this turn
$ echo $?
1
```

Plus spécifiquement, vous devez minimalement apporter les modifications
suivantes, en plaçant tous vos *commits* sur la branche `impossible-actions`:

1. Ajouter les deux vérifications et les messages d'erreur demandés, en
   plaçant chaque morceau de code dans le module approprié (par exemple, les
   messages d'erreur dans le module `report` et la détermination de ce qui est
   permis dans les modules `game` ou `turn`)
2. Ajouter au moins un fichier d'exemple dans lequel un joueur n'a plus de
   carte à révéler, ainsi que des tests Bats qui couvrent chacun des cas
   d'erreur
3. Ne pas introduire de régression dans les tests Bats existants
4. Mettre à jour la documentation (les *docstrings* des fonctions impactées ou
   ajoutées, le fichier `README.md`) pour refléter les changements apportés
5. Vous assurer de respecter le style de programmation et les conventions de
   la structure modulaire
6. Répartir vos modifications en *commits* atomiques, en formatant vos
   messages selon le style demandé dans le cadre du travail pratique 1

## Tâche 2: `unbounded-names`

Actuellement, le nom d'un joueur est stocké dans un tableau de taille fixe
(voir `src/player.h`):

```c
// The maximum length of a player's name
#define MAX_PLAYER_NAME 30

// The state of a single player
struct Player {
  // The player's name
  char name[MAX_PLAYER_NAME + 1];
  ...
};
```

Ainsi, un nom de plus de 30 caractères est silencieusement tronqué. De plus,
puisque le module `stream` lit les lignes dans un tableau de `MAX_LINE`
caractères, une ligne trop longue est découpée en plusieurs morceaux, ce qui
produit un comportement imprévisible. Par exemple, si le fichier
`examples/long_names.trio` contient l'entrée suivante dans sa section
`players`:

```yaml
players:
  a: Alice
  b: Maximilienne-Gabrielle de La Rochefoucauld-Montmorency
  c: Charlie
```

alors on s'attend au comportement suivant:

```
$ bin/trio players < examples/long_names.trio
Alice
Maximilienne-Gabrielle de La Rochefoucauld-Montmorency
Charlie
```

Pour corriger la situation, vous devez supprimer la constante
`MAX_PLAYER_NAME` et remplacer la déclaration du nom par un pointeur vers une
chaîne allouée dynamiquement, dont la taille correspond exactement à la
longueur du nom:

```c
// The state of a single player
struct Player {
  // The player's name
  char *name;
  ...
};
```

Vous devez également faire en sorte que la lecture d'un flux (INIT ou TRIO)
supporte des lignes de longueur arbitraire, par exemple en lisant chaque ligne
dans un tampon (*buffer*) dont la taille est augmentée au besoin à l'aide de
`realloc`. Pour simplifier, vous pouvez supposer que seules les lignes de la
section `players` peuvent dépasser 49 caractères.

Toute la mémoire allouée dynamiquement doit être libérée avant la fin normale
du programme. Pour cela, ajoutez aux modules `player` et `game` des fonctions
qui libèrent les ressources d'un joueur et d'une partie, et appelez-les aux
bons endroits. Prenez garde au cas où le nom d'un joueur serait modifié plus
d'une fois. Vous pouvez vérifier l'absence de fuite à l'aide de
[Valgrind](https://valgrind.org/):

```sh
$ valgrind --leak-check=full bin/trio players < examples/long_names.trio
...
==12345== All heap blocks were freed -- no leaks are possible
```

Lorsque le programme se termine sur une erreur (fonctions `report_*`), il est
acceptable que de la mémoire soit encore accessible (*still reachable*) au
moment de l'appel à `exit`, mais aucun bloc ne doit être perdu (*definitely
lost* ou *indirectly lost*).

Finalement, vous devez gérer le cas hypothétique où on manquerait de mémoire
(c'est-à-dire qu'un appel à `malloc` ou à `realloc` échoue). Dans ce cas, vous
devez afficher le message `error: out of memory` sur la sortie d'erreur et
arrêter l'exécution du programme avec le code d'erreur `2`. Puisque le module
`player` ne doit signaler aucune erreur, la fonction qui modifie le nom d'un
joueur doit plutôt indiquer à l'appelant que l'allocation a échoué (par
exemple, en retournant un booléen), et c'est l'appelant qui signale l'erreur.

Plus spécifiquement, vous devez minimalement apporter les modifications
suivantes, en plaçant tous vos *commits* sur la branche `unbounded-names`:

1. Supprimer la constante `MAX_PLAYER_NAME` et allouer dynamiquement le nom de
   chaque joueur
2. Supporter la lecture de lignes de longueur arbitraire
3. Libérer toute la mémoire allouée dynamiquement
4. Afficher le message `error: out of memory` et retourner le code `2` si une
   allocation échoue
5. Ajouter au moins un fichier d'exemple TRIO et un fichier d'exemple INIT
   dont les noms de joueurs dépassent 49 caractères, ainsi que des tests Bats
   qui vérifient que les sous-commandes concernées (`players`, `current`,
   `init`, `view`, `known`, etc.) affichent correctement les noms complets
6. Ne pas introduire de régression dans les tests Bats existants (les
   validations des noms vides et des noms en double doivent continuer de
   fonctionner)
7. Mettre à jour la documentation (les *docstrings* des fonctions impactées ou
   ajoutées, le fichier `README.md`) pour refléter les changements apportés
8. Vous assurer de respecter le style de programmation et les conventions de
   la structure modulaire
9. Répartir vos modifications en *commits* atomiques

## Tâche 3: `actions-subcommand`

Votre troisième tâche consiste à introduire une nouvelle sous-commande
`actions`, qui lit un flux TRIO sur l'entrée standard et affiche sur la sortie
standard la liste de toutes les actions que le **joueur courant** peut
effectuer, une par ligne, dans la syntaxe des sous-commandes correspondantes.

Une action est considérée comme possible si elle n'entraîne aucune erreur,
selon les règles de la tâche 1:

* `flip P` (pour `P` de `1` à `9`) est possible si la carte à la position `P`
  n'a pas été collectée dans un trio **et** si elle n'a pas déjà été retournée
  pendant le tour courant
* `ask X D` (pour `X` dans `a`, `b`, `c` et `D` dans `lowest`, `highest`) est
  possible si `X` n'est pas le joueur courant **et** si le joueur `X` a encore
  au moins une carte à révéler
* `show D` (pour `D` dans `lowest`, `highest`) est possible si le joueur
  courant a encore au moins une carte à révéler

Vous devez réutiliser les fonctions écrites à la tâche 1 plutôt que de
dupliquer ces règles.

Les actions sont affichées dans l'ordre suivant: d'abord les `flip`, par
position croissante, puis les `ask`, par joueur (`a`, `b`, `c`) puis par
direction (`lowest` avant `highest`), et finalement les `show` (`lowest` avant
`highest`).

Par exemple, dans le flux `examples/game02.trio`, c'est au tour de Charlie
(`c`), la carte à la position 3 a été collectée et Alice a déjà révélé sa plus
petite carte pendant le tour. On s'attend donc au comportement suivant:

```
$ bin/trio actions < examples/game02.trio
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

De même, dans le flux `examples/game01_after_flip_5.trio`, la position 5 vient
d'être retournée pendant le tour d'Alice (`a`):

```
$ bin/trio actions < examples/game01_after_flip_5.trio
flip 1
flip 2
flip 3
flip 4
flip 6
flip 7
flip 8
flip 9
ask b lowest
ask b highest
ask c lowest
ask c highest
show lowest
show highest
```

Comme les autres sous-commandes qui lisent un flux TRIO, `actions` doit valider
son flux avant de s'exécuter et retourner la même erreur que `validate` si
celui-ci est invalide. De plus, elle ne prend aucun argument: si un argument
supplémentaire est fourni, le message `error: too many arguments` est affiché,
comme pour les autres sous-commandes sans argument.

Plus spécifiquement, vous devez minimalement apporter les modifications
suivantes, en plaçant tous vos *commits* sur la branche
`actions-subcommand`:

1. Étendre la base de code afin de supporter cette nouvelle sous-commande, en
   plaçant chaque morceau de code dans le module approprié
2. Ne pas introduire de problème de mémoire
3. Mettre à jour les tests fonctionnels (tests Bats) existants s'il y a lieu
4. Ajouter de nouveaux tests fonctionnels reflétant les modifications
   apportées, en couvrant notamment les cas où une carte du plateau est
   collectée ou déjà retournée pendant le tour, ainsi que le cas où un joueur
   n'a plus de carte à révéler
5. Ne pas introduire de régression dans les tests Bats existants
6. Mettre à jour la documentation (l'aide `trio help`, les *docstrings* des
   fonctions impactées ou ajoutées, le fichier `README.md`) pour refléter les
   changements apportés
7. Vous assurer de respecter le style de programmation et les conventions de
   la structure modulaire
8. Répartir vos modifications en *commits* atomiques

## Tâche 4: `actions-type-option`

Finalement, la quatrième tâche consiste à étendre la sous-commande `actions`
afin de pouvoir n'afficher que certains types d'actions, en supportant
l'option `-t|--type`. La valeur de l'option est une liste de types séparés par
des virgules, choisis parmi `flip`, `ask` et `show`.

Par exemple, si on reprend le flux `examples/game02.trio`:

```
$ bin/trio actions -t ask < examples/game02.trio
ask a lowest
ask a highest
ask b lowest
ask b highest
$ bin/trio actions --type show,ask < examples/game02.trio
ask a lowest
ask a highest
ask b lowest
ask b highest
show lowest
show highest
```

Plus précisément:

* Si l'option `-t|--type` n'apparaît pas, tous les types d'actions sont
  affichés (comportement de la tâche 3)
* L'ordre d'affichage des actions demeure celui décrit à la tâche 3, peu
  importe l'ordre dans lequel les types sont donnés
* Un même type peut apparaître plus d'une fois dans la liste (il est alors
  simplement ignoré)
* L'option peut apparaître plusieurs fois: les types de chaque occurrence
  s'additionnent (par exemple, `-t flip -t show` est équivalent à `-t
  flip,show`)
* Si aucune action du type demandé n'est possible, rien n'est affiché et le
  code de retour est `0`

Les erreurs d'utilisation suivantes doivent être détectées **avant** la
lecture de l'entrée standard, en affichant le message correspondant sur la
sortie d'erreur et en retournant le code `1`. Les arguments sont examinés de
gauche à droite et seule la première erreur rencontrée est signalée:

| Situation                                                     | Message                                  |
| ------------------------------------------------------------- | ---------------------------------------- |
| L'option `-t` ou `--type` n'est suivie d'aucune valeur        | `error: missing value for option 'type'` |
| La liste contient un type autre que `flip`, `ask` ou `show` (incluant un type vide, comme dans `flip,,ask`) | `error: invalid action type 'X'` |
| Une option inconnue est fournie (par exemple `-x` ou `--foo`) | `error: unknown option 'X'`              |
| Un argument qui n'est pas une option est fourni               | `error: too many arguments`              |

où `X` est la valeur fautive telle qu'elle a été fournie (pour une option
inconnue, incluant ses tirets, par exemple `error: unknown option '--foo'`).

Vous êtes libres de traiter les options comme vous le souhaitez, par exemple
en parcourant `argv` vous-mêmes. Une autre possibilité est d'utiliser la
fonction
[`getopt_long`](https://man7.org/linux/man-pages/man3/getopt_long.3.html) de
la bibliothèque C GNU (en-tête `getopt.h`). Si vous choisissez cette
option, il faudra désactiver ses messages d'erreur par défaut (variable
`opterr`), et noter qu'elle s'attend à recevoir les options à partir de
`argv[1]`: il faut alors lui passer `argc - 1` et `argv + 1`, pour que le
nom de la sous-commande joue le rôle du nom du programme.

Plus spécifiquement, vous devez minimalement apporter les modifications
suivantes, en plaçant tous vos *commits* sur la branche
`actions-type-option`:

1. Étendre la base de code afin de supporter cette nouvelle option, en
   plaçant chaque morceau de code dans le module approprié
2. Ne pas introduire de problème de mémoire
3. Mettre à jour les tests fonctionnels (tests Bats) existants s'il y a lieu
4. Ajouter de nouveaux tests fonctionnels reflétant les modifications
   apportées, incluant chacun des cas d'erreur
5. Ne pas introduire de régression dans les tests Bats existants
6. Mettre à jour la documentation (l'aide `trio help`, les *docstrings* des
   fonctions impactées ou ajoutées, le fichier `README.md`) pour refléter les
   changements apportés
7. Vous assurer de respecter le style de programmation et les conventions de
   la structure modulaire
8. Répartir vos modifications en *commits* atomiques

## Clone et création du dépôt

Comme pour le travail pratique 1, vous devez cloner le dépôt fourni et
l'héberger sur la plateforme [Gitlab du
département](https://gitlab.info.uqam.ca/). Votre dépôt devra se nommer
**exactement** `inf3135-263-tp2` et l'URL devra être **exactement**
`https://gitlab.info.uqam.ca/<utilisateur>/inf3135-263-tp2`, où `<utilisateur>`
doit être remplacé par votre nom d'utilisateur. Il devra être **privé** et
accessible seulement par vous et par l'utilisateur `blondin_al`.

## Git

Il est important de continuer à utiliser correctement Git pour suivre
l'évolution de votre projet. N'oubliez pas de bien configurer votre fichier
`.gitconfig` qui permet de vous identifier comme auteur de *commits*, en y
indiquant vos **véritables** prénom, nom et courriel. Comme pour le travail
pratique 1, les messages de *commit* doivent suivre [la convention de Chris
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

Vous pouvez vous inspirer des messages de *commit* déjà existants dans
l'historique, en particulier ceux qui décrivent la réorganisation en modules.
N'oubliez pas de pousser **toutes** vos branches sur GitLab (`git push -u
origin <branche>`), et pas seulement `master`. Aussi, mettez à jour le fichier
`.gitignore` du dépôt si nécessaire en fonction de votre environnement de
développement. Assurez-vous de ne pas versionner de fichiers inutiles (les
fichiers binaires et les fichiers objets, entre autres, mais pas seulement).

## Langue

Les règles du travail pratique 1 s'appliquent toujours:

* Tous les messages de *commit* doivent être rédigés en français
* Le fichier `README.md` doit être rédigé en français
* Les commentaires et la documentation du code source (fichiers `.c`, `.h`,
  `.bats`, `Makefile`, etc.) doivent être rédigés en anglais

## Barème

Les points sont répartis selon la grille suivante:

| Élément             |  Points |
|:--------------------|--------:|
| Tâche 1             |     /10 |
| Tâche 2             |     /20 |
| Tâche 3             |     /30 |
| Tâche 4             |     /20 |
| Utilisation de Git  |     /20 |
| Total               |    /100 |

Plus précisément, les éléments suivants seront pris en compte:

- **Tâche 1 (10 points)**: L'application compile sans erreur et sans
  avertissement. Elle refuse de retourner une carte déjà retournée pendant le
  tour et de révéler une carte d'un joueur qui n'en a plus à révéler, avec les
  messages et le code de retour demandés. Le nouveau code est placé dans les
  modules appropriés. Des exemples et des tests fonctionnels ont été ajoutés.
  Les *docstrings* et le fichier `README.md` ont été mis à jour. Le style de
  programmation et les conventions de la structure modulaire sont respectés.

- **Tâche 2 (20 points)**: L'application compile sans erreur et sans
  avertissement. Les noms de joueurs sont alloués dynamiquement et les lignes
  de longueur arbitraire sont supportées. La mémoire est gérée correctement
  (aucune fuite détectée par Valgrind lors d'une exécution normale). En cas de
  manque de mémoire, un message d'erreur est affiché sur la sortie d'erreur et
  l'application retourne le code approprié, sans que le module `player`
  signale lui-même l'erreur. Les modifications n'introduisent pas de
  régression. Des exemples et des tests fonctionnels ont été ajoutés. Les
  *docstrings* et le fichier `README.md` ont été mis à jour. Le style de
  programmation et les conventions de la structure modulaire sont respectés.

- **Tâche 3 (30 points)**: L'application compile sans erreur et sans
  avertissement. La mémoire est gérée correctement. Elle introduit la nouvelle
  sous-commande `actions`, qui rapporte correctement les actions possibles,
  dans l'ordre demandé. Les règles de la tâche 1 sont réutilisées plutôt que
  dupliquées, et le nouveau code est placé dans les modules appropriés. Les
  tests fonctionnels existants ont été mis à jour pour refléter les
  modifications, s'il y a lieu. Des nouveaux tests ont été ajoutés pour
  couvrir la nouvelle sous-commande. Les *docstrings* du code source ont été
  mises à jour ou ajoutées aux nouvelles fonctions. Le fichier `README.md` et
  l'aide (`trio help`) ont été mis à jour. Le style de programmation et les
  conventions de la structure modulaire sont respectés.

- **Tâche 4 (20 points)**: L'application compile sans erreur et sans
  avertissement. La mémoire est gérée correctement. Elle introduit l'option
  `-t|--type` à la sous-commande `actions`. Elle filtre correctement les types
  d'actions, incluant les listes de plusieurs types et les occurrences
  multiples de l'option. Elle gère les cas de mauvaise utilisation de l'option
  avec les messages demandés. Les tests fonctionnels existants ont été mis
  à jour pour refléter les modifications. Des nouveaux tests ont été ajoutés
  pour refléter l'ajout de la nouvelle option. Les *docstrings* du code source
  ont été mises à jour ou ajoutées aux nouvelles fonctions. Le fichier
  `README.md` et l'aide (`trio help`) ont été mis à jour. Le style de
  programmation et les conventions de la structure modulaire sont respectés.

- **Utilisation de Git (20 points)**: Les modifications sont réparties en
  *commits* atomiques. Le fichier `.gitignore` est complet. Les messages de
  *commit* sont significatifs, uniformes et suivent la convention suggérée. Les
  *commits* sont répartis sur des branches nommées respectivement
  `impossible-actions`, `unbounded-names`, `actions-subcommand` et
  `actions-type-option`. Chaque *commit* est pertinent pour la branche sur
  laquelle il se trouve. L'historique respecte l'organisation décrite dans la
  section [Organisation des branches](#organisation-des-branches): les
  branches `impossible-actions` et `unbounded-names` partent de `master` et
  sont indépendantes, la branche `actions-subcommand` apparaît à la suite de
  `impossible-actions`, et la branche `actions-type-option` apparaît à la
  suite de `actions-subcommand`. Noter que si vous n'avez pas beaucoup avancé
  dans certaines des tâches demandées, vous ne pourrez pas obtenir beaucoup de
  points sur ce critère.

## Pénalités

Si votre programme ne compile pas pour une tâche donnée, une pénalité pouvant
aller jusqu'à **100%** pourra être appliquée pour la tâche en question.

En outre, si vous ne respectez pas les critères suivants, une pénalité pouvant
aller jusqu'à **50%** pourra être appliquée:

- Votre dépôt doit se nommer **exactement** `inf3135-263-tp2`
- L'URL de votre dépôt doit être **exactement**
  `https://gitlab.info.uqam.ca/<utilisateur>/inf3135-263-tp2` où
  `<utilisateur>` doit être remplacé par votre identifiant
- L'utilisateur `blondin_al` doit avoir accès à votre projet en mode
  *Maintainer*
- Votre dépôt doit être un *fork* du [gabarit
  fourni](https://gitlab.info.uqam.ca/inf31351/20263/inf3135-263-tp2)
- Votre dépôt doit être **privé**
- Votre nom, votre prénom et votre code permanent doivent être indiqués dans
  le fichier `id.md`
- Votre autodéclaration d'utilisation de l'IA générative (fichier `id.md`)
  doit sembler cohérente avec la réalité

## Remise

La remise se fait automatiquement en ajoutant l'utilisateur `blondin_al` en
mode *Maintainer*, vous n'avez rien de plus à faire. À moins d'indication
contraire de votre part, ce sera le dernier *commit* disponible sur chacune de
vos branches (`master`, `impossible-actions`, `unbounded-names`,
`actions-subcommand` et `actions-type-option`) qui sera considéré pour la
correction.

Le travail doit être remis au plus tard le **dimanche 29 novembre 2026
à 23h59**. À partir de minuit, une pénalité de **2 points** par heure de
retard sera appliquée.
