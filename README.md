# Arcade

## Description
Ce projet est une implémentation de la borne d'Arcade. L'objectif est de créer un programme principal (Core) en C++ capable de charger dynamiquement des jeux et des bibliothèques d'affichage au moment de l'exécution grâce aux librairies dynamiques (`.so`).

## Collaboration & Architecture
Conformément aux consignes du projet, l'interface commune utilisée pour faire communiquer le Core, les jeux et les bibliothèques graphiques a été conçue en collaboration avec un autre groupe.

**Contact du leader du groupe partenaire (Interface commune) :**
- Email : gabin.wilson@epitech.eu

- ## Compilation

Pour compiler l'intégralité du projet (Core, Jeux et Librairies Graphiques), utilisez les commandes suivantes à la racine du projet :

```bash
cmake -B build
cmake --build build -j
