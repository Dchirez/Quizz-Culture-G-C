# Quizz de Culture Générale en C

Jeu de questions-réponses interactif en console, écrit en C. Un de mes premiers projets pour maîtriser les bases du langage.

## Fonctionnalités

- Série de questions de culture générale posées en console.
- Saisie et validation des réponses de l'utilisateur.
- Comptage du score et affichage du résultat final.
- Banque de questions externalisée dans `Questions_Reponses.txt`.

## Compétences travaillées

Programmation impérative, entrées/sorties standard, structures de contrôle, manipulation de chaînes et lecture de fichier.

## Compilation & exécution

```bash
gcc -o quizz main.c
./quizz
```

Ou via CMake (projet CLion) :

```bash
cmake -B build && cmake --build build
```
