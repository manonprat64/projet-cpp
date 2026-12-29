# Projet-cpp
**Projet : Game Ball Escape**

Ce projet est réalisé dans le cadre du cours _Approfondissement C++_ donné par **Daphné Giorgi** en M2 Ingénierie mathématique de Sorbonne Université. 

Voici le lien vers le cours : https://daphnegiorgi.github.io/mu5mai04/index.html. 

L’objectif du projet est de créer une animation musicale et graphique d'une balle qui échappe à une suite d'obstacles, qui sont représentés par des cercles multicolores. A chaque rebond, la note de musique change. 

Cette animation est créée par Santisouk SISOMSEUN et Manon PRAT. 

![Aperçu de l'animation](assets/apercu.png)

## Prérequis

- Un compilateur C++17 (sur Mac : `xcode-select --install`)
- CMake 3.22 ou plus récent
- SFML 3 (le code ne compile pas avec SFML 2)
- Catch2 version 3, pour les tests unitaires
- Doxygen, pour la documentation

Sur Mac, avec [Homebrew](https://brew.sh) :

```
brew install cmake sfml catch2 doxygen
```

## Compilation

Depuis la racine du projet, là où se trouve `CMakeLists.txt` :

```
cmake -B build
cmake --build build
```

Si SFML 3 ou Catch2 n'est pas installée, CMake la télécharge et la compile : la première compilation est alors plus longue.

## Exécution

```
./build/app
```

## Tests

Les tests unitaires utilisent [Catch2](https://github.com/catchorg/Catch2). Après la compilation :

```
./build/test_ballescape
```

Ils sont aussi lancés par GitHub Actions à chaque push ou pull request vers `main`.

## Documentation

Les commentaires du code sont écrits pour [Doxygen](https://www.doxygen.nl). Pour créer la documentation, depuis la racine du projet :

```
doxygen doxygenfile
```

Ouvrir ensuite `doc/html/index.html` dans un navigateur. Le dossier `doc/` est recréé par cette commande, il n'est donc pas suivi par Git.

## Structure du projet

| Fichiers | Rôle |
|---|---|
| `include/Vect2D.hpp` | Vecteur du plan : opérations, produit scalaire, norme |
| `include/Ball.hpp`, `src/Ball.cpp` | La balle : gravité, déplacement, rebond, traînée |
| `include/Ring.hpp`, `src/Ring.cpp` | Un anneau : rotation, ouverture, collision, disparition |
| `include/NotePlayer.hpp`, `src/NotePlayer.cpp` | La musique : fabrication des notes et mélodie |
| `include/Animation.hpp`, `src/Animation.cpp` | L'ensemble : règles, compteurs, textes |
| `src/main.cpp` | La fenêtre, le clavier et la boucle principale |
| `tests/` | Les tests unitaires de `Vect2D`, `Ball` et `Ring` |
| `.github/workflows/` | L'intégration continue avec GitHub Actions |
| `CMakeLists.txt` | La compilation du programme et des tests |
| `doxygenfile` | Les réglages de la documentation Doxygen |
| `assets/` | La police DejaVu Sans Bold, sa licence et l'aperçu |

### Principe

- **Mouvement** : schéma d'Euler semi-implicite, avec un pas d'au plus 1/480 s pour que la balle ne traverse pas un anneau.
- **Rebond** : si `n` est la normale à l'obstacle, la nouvelle vitesse est `v - 2 (v.n) n`. Si le choc est trop rasant, on augmente la composante normale sans changer la norme de la vitesse, pour que la balle ne glisse pas le long de l'anneau.
- **Ouverture** : on compare l'angle de la balle à celui de l'ouverture. Face à l'ouverture, la balle peut encore cogner les extrémités de l'arc.
- **Musique** : chaque rebond joue la note suivante du début de la « Lettre à Élise » de Beethoven. Les sons sont calculés (une sinusoïde et deux harmoniques, amorties par une exponentielle).

## Utilisation

L'animation démarre toute seule. Quand la balle sort par l'ouverture d'un anneau, il s'efface. Elle est libre après le dixième.

| Touche | Action |
|---|---|
| `Espace` | Pause / reprise |
| `R` | Nouvelle partie |
| `Échap` | Quitter |

## Contact

mailto:manonprat64@gmail.com
mailto:santisouk.sisomseun@gmail.com