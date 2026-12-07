# TD du 7 décembre 2026 – La balle qui rebondit

**Notions :** tableaux 2D, `#define`, `bool`, passage d'un tableau à une fonction, pointeurs pour « retourner » plusieurs valeurs, variables `static`, boucle infinie, `usleep` et sortie de boucle avec `break`

## Objectif

On veut une petite animation dans le terminal : une balle `O` se déplace en diagonale dans un cadre de 30 × 20 cases et rebondit sur les bords. Une cible `X` est placée quelque part dans le cadre, et le programme s'arrête dès que la balle l'atteint.

Le terrain est une grille de booléens : `true` là où se trouve la balle, `false` partout ailleurs. Il n'y a jamais qu'une seule case à `true`.

À chaque tour de boucle, le programme affiche le numéro du tour, la position de la balle (ligne, colonne), puis la grille :

```
loop 0
  3,  7
+------------------------------+
|                              |
|                              |
|                              |
|       O                      |
|                              |
   ...  (20 lignes en tout)
|                              |
+------------------------------+
```

La balle part de la ligne 3, colonne 7, et avance d'une case en diagonale (vers le bas à droite) à chaque tour. Les positions successives sont donc `3,7` puis `4,8`, `5,9`, `6,10`…

Le programme s'arrête tout seul quand la balle arrive sur la cible (étape 6).

---

## Étape 1 – Squelette du programme (≈ 10 min)

1. Créez `main.c` avec les `#include` nécessaires : `stdio.h`, `stdbool.h` et `unistd.h` (pour `usleep`).
2. Définissez les dimensions de la grille avec des constantes symboliques :
   - `GRID_HEIGHT` vaut 20 (nombre de lignes),
   - `GRID_WIDTH` vaut 30 (nombre de colonnes).
3. Définissez aussi la position de départ de la balle : `ROW_START` (3) et `COL_START` (7).
4. Dans `main`, déclarez une grille `bool grid[GRID_HEIGHT][GRID_WIDTH]` **entièrement initialisée à `false`**, puis placez la balle à sa position de départ.

> **Question :** comment initialiser tout un tableau à zéro en une seule ligne, au moment de la déclaration ?

Compilez avec `make`. Il ne doit y avoir aucun warning.

---

## Étape 2 – Afficher la grille (≈ 15 min)

Écrivez la fonction

```c
void display_grid(bool g[GRID_HEIGHT][GRID_WIDTH]);
```

qui affiche :

- une ligne de bordure supérieure : `+`, puis `GRID_WIDTH` fois `-`, puis `+` ;
- pour chaque ligne de la grille : `|`, puis un caractère par case (`O` si la case vaut `true`, une espace sinon), puis `|` ;
- une ligne de bordure inférieure identique à celle du haut.

Contraintes :

- Utilisez uniquement `putchar` et `puts`, pas de `printf`.
- Utilisez l'opérateur ternaire `? :` pour choisir le caractère à afficher.

Appelez `display_grid` depuis `main` et vérifiez que la balle apparaît au bon endroit : 4ᵉ ligne, 8ᵉ colonne du cadre.

> **Questions :**
> - Pourquoi `puts` plutôt que `putchar` pour le dernier `|` de chaque ligne ?
> - Quand on passe `grid` à `display_grid`, la fonction reçoit-elle une copie de la grille ?

---

## Étape 3 – Retrouver la balle (≈ 15 min)

On a besoin de connaître la position de la balle. Une fonction C ne retourne qu'une seule valeur, or ici on en veut trois :

- est-ce qu'on a trouvé une balle (oui/non) ?
- sur quelle ligne ?
- sur quelle colonne ?

Écrivez la fonction

```c
bool find_ball_in_grid(bool g[GRID_HEIGHT][GRID_WIDTH], int *row, int *col);
```

- Elle parcourt la grille ligne par ligne et s'arrête sur la première case qui vaut `true`.
- Elle retourne `true` si elle a trouvé une case, `false` sinon.
- La ligne et la colonne trouvées sont écrites **à travers les pointeurs** `row` et `col`.

Dans `main`, appelez-la et affichez la position au format `%3d,%3d`, ou le message `no true value in grid` si la grille est vide.

> **Questions :**
> - Comment l'appelant doit-il passer ses variables `row` et `col` à la fonction ?
> - Peut-on utiliser directement `*row` et `*col` comme compteurs des boucles `for` ? Que faut-il écrire pour incrémenter `*row` ?
> - Testez avec une grille vide : que se passe-t-il ?

---

## Étape 4 – La boucle d'animation (≈ 10 min)

Mettez l'affichage dans une boucle infinie `while (true)`. À chaque tour :

1. affichez `loop N` où `N` est un compteur de tours de type `size_t` qui commence à 0 ;
2. affichez la position de la balle (étape 3) ;
3. affichez la grille (étape 2) ;
4. attendez 100 ms avec `usleep`.

Pour l'instant la balle ne bouge pas : c'est normal.

> **Question :** `usleep` prend une durée en quelle unité ? Quelle valeur faut-il pour 100 ms ?

---

## Étape 5 – Faire bouger la balle (≈ 25 min)

Écrivez la fonction

```c
void update_grid(bool g[GRID_HEIGHT][GRID_WIDTH]);
```

qui déplace la balle d'une case. Elle :

1. retrouve la balle avec `find_ball_in_grid` (et ne fait rien s'il n'y en a pas) ;
2. efface la balle de sa position actuelle ;
3. calcule la nouvelle position en ajoutant une direction `delta_row` et `delta_col` (chacune vaut `+1` ou `-1`) ;
4. place la balle à la nouvelle position.

**Rebond :** si la balle est sur le bord du haut ou du bas, on inverse `delta_row`. Si elle est sur le bord de gauche ou de droite, on inverse `delta_col`. Ce test se fait **avant** de déplacer la balle.

**Mémoire de la direction :** la direction doit être conservée d'un appel à l'autre, mais on ne veut ni variable globale, ni paramètre supplémentaire. Utilisez des variables locales `static`, initialisées à `1`.

Appelez `update_grid` dans la boucle de `main`, après l'affichage.

> **Questions :**
> - Que se passerait-il si `delta_row` et `delta_col` étaient de simples variables locales, sans `static` ?
> - Pourquoi faut-il tester le bord **avant** de déplacer la balle ? Que risque-t-on sinon ?
> - Pourquoi doit-on effacer l'ancienne position avant d'écrire la nouvelle ?

**Vérification :** la balle doit faire le tour du cadre sans jamais sortir, ni « coller » à un bord. Lancez le programme, regardez-la rebondir dans un coin, puis arrêtez avec `Ctrl+C`.

**Effet d'animation :** chaque tour affiche exactement 24 lignes : `loop N`, la position, puis les 22 lignes de la grille avec son cadre. Réglez la hauteur de la fenêtre du terminal pour qu'elle montre ces 24 lignes et rien d'autre. Chaque nouveau tour remplace alors exactement le précédent à l'écran, et on voit une balle qui rebondit dans un cadre fixe au lieu d'une suite de grilles qui défilent.

> **Question :** d'où vient ce nombre de 24 lignes ? Que faut-il changer si on modifie `GRID_HEIGHT` ?

---

## Étape 6 – Atteindre la cible (≈ 15 min)

On place une cible dans le cadre, et le programme s'arrête quand la balle l'atteint.

1. Définissez la position de la cible avec deux constantes : `TARGET_ROW` (14) et `TARGET_COL` (16).
2. La cible **ne fait pas partie de la grille** : elle n'est jamais `true` dans `grid`. Modifiez `display_grid` pour qu'elle affiche un `X` à la position de la cible, sauf si la balle s'y trouve (`O` reste prioritaire). Le ternaire de l'étape 2 ne suffit plus : utilisez un `if` / `else if` / `else`.
3. Dans la boucle de `main`, après l'affichage, testez si la position de la balle est celle de la cible. Si oui, affichez `target reached after N moves`, sortez de la boucle avec `break`, puis terminez `main` avec `return 0`.

Avec le départ en `3,7`, la balle atteint la cible au tour 125, soit environ 12 secondes d'animation :

```
target reached after 125 moves
```

> **Questions :**
> - Pourquoi ne pas mettre la cible à `true` dans la grille ? Qu'arriverait-il à `find_ball_in_grid` ?
> - Pourquoi faut-il faire le test **après** l'affichage, et pas juste après `update_grid` ?
> - Essayez avec la cible en `14,17`. Que se passe-t-il ? Combien de cases de la grille la balle peut-elle atteindre ? *(Indice : regardez la parité de `ligne + colonne` à chaque déplacement.)*

---

## Pour aller plus loin (si le temps le permet)

- Pour ne plus dépendre de la hauteur du terminal, effacez l'écran au début de chaque tour : `printf("\033[2J\033[H");`.
- Changez la position de départ et les dimensions. Que se passe-t-il avec une grille de 1 ligne ?
- Ajoutez une deuxième balle. Pourquoi `find_ball_in_grid` ne suffit plus ? Quelle autre représentation de la balle serait plus simple qu'une grille de booléens ?
