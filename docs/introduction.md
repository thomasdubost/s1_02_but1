# Introduction du Projet

## 2.1 Contexte et Objectifs

### Contexte Pédagogique
Ce projet s'inscrit dans le cadre du cours de Programmation C du premier semestre (S1) à l'IUT Informatique. L'objectif principal est de mettre en pratique les concepts fondamentaux du langage C abordés en cours, notamment :

- La programmation modulaire et la gestion des dépendances
- L'utilisation de structures de données complexes
- La gestion dynamique de la mémoire
- La conception et l'implémentation d'algorithmes
- L'écriture de tests unitaires et la validation

### Objectifs du Projet
Les objectifs techniques et pédagogiques de ce projet sont :

1. **Maîtriser le langage C** à travers une application complète
2. **Concevoir une architecture modulaire** avec une séparation claire des responsabilités
3. **Implémenter des algorithmes de permutation** pour la génération de cartes
4. **Développer des tests unitaires** pour valider chaque composant
5. **Documenter rigoureusement** le code et l'architecture

## 2.2 Présentation du Jeu Crazy Circus

### Concept du Jeu
Crazy Circus est un jeu de stratégie et de logique où les joueurs doivent manipuler des animaux sur deux podiums (rouge et bleu) pour reproduire une configuration cible affichée sur une carte.

### Règles Principales
- **Configuration initiale** : Chaque podium contient des animaux dans un ordre spécifique
- **Objectif** : Reproduire exactement la configuration montrée sur la carte piochée
- **Actions possibles** : Les joueurs peuvent exécuter une séquence d'ordres prédéfinis
- **Validation** : La séquence doit correspondre parfaitement à la configuration cible
- **Points** : Un tour réussi rapporte 1 point au joueur

### Ordres Disponibles
| Ordre | Action | Description |
|-------|--------|-------------|
| KI    | B → R  | Déplace un animal du podium bleu vers le podium rouge |
| LO    | B ← R  | Déplace un animal du podium rouge vers le podium bleu |
| SO    | B ↔ R  | Échange les animaux du sommet des deux podiums |
| NI    | B ↑   | Rotation sur le podium bleu (sommet vers base) |
| MA    | R ↑   | Rotation sur le podium rouge (sommet vers base) |

### Déroulement d'une Partie
1. **Initialisation** : Lecture des noms des joueurs et configuration des podiums
2. **Génération** : Création algorithmique de toutes les combinaisons possibles
3. **Boucle de jeu** :
   - Pioche d'une carte cible
   - Le joueur actuel propose une séquence d'ordres
   - Validation de la séquence
   - Attribution des points et passage au joueur suivant
4. **Fin de partie** : Affichage des scores et du vainqueur

## 2.3 Contraintes et Exigences

### Contraintes Techniques
- **Langage** : Implémentation exclusive en C (pas de C++)
- **Modularité** : Chaque fichier .c doit inclure uniquement son .h correspondant
- **Gestion mémoire** : Allocation dynamique obligatoire pour les collections
- **Configuration** : Paramètres chargés depuis un fichier externe (crazy.cfg)
- **Portabilité** : Code compatible avec les compilateurs standards (gcc, clang)

### Exigences Fonctionnelles
- **Génération automatique** : Toutes les permutations de cartes doivent être générées
- **Validation stricte** : Contrôle rigoureux des séquences d'ordres
- **Gestion d'erreurs** : Messages clairs pour les entrées invalides
- **Interface console** : Affichage lisible et informatif en mode texte

### Exigences Qualité
- **Tests unitaires** : Couverture complète de tous les modules
- **Documentation** : Commentaires Doxygen pour toutes les fonctions
- **Code style** : Respect des conventions de codage établies
- **Robustesse** : Gestion des cas limites et des erreurs

### Contraintes de Performance
- **Complexité algorithmique** : Génération efficace des permutations (factorielle)
- **Utilisation mémoire** : Optimisation des allocations dynamiques
- **Temps de réponse** : Réactivité acceptable pour les interactions utilisateur

## 2.4 Enjeux Pédagogiques

Ce projet représente une étape importante dans la formation des étudiants car il permet de :

- **Synthétiser les connaissances** acquises durant le semestre
- **Développer l'autonomie** dans la conception et l'implémentation
- **Pratiquer l'ingénierie logicielle** (tests, documentation, maintenance)
- **Préparer aux projets plus complexes** des semestres suivants

Le choix du jeu Crazy Circus comme sujet permet d'allier **aspect ludique** et **complexité technique**, rendant l'apprentissage plus motivant tout en respectant les objectifs pédagogiques du programme.