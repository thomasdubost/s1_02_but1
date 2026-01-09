# Architecture et Conception

## 3.1 Vue d'ensemble de l'architecture

L'architecture du projet Crazy Circus Game repose sur une conception modulaire où chaque composant a une responsabilité claire et définie. Cette approche facilite la maintenance, les tests et l'évolution du code.

### Principes de Conception
- **Single Responsibility Principle** : Chaque module a une seule raison de changer
- **Loose Coupling** : Minimisation des dépendances entre modules
- **High Cohesion** : Fonctionnalités regroupées logiquement
- **Information Hiding** : Encapsulation des détails d'implémentation

## 3.2 Graphe de Dépendance des Fichiers Sources

```
┌─────────────────┐    ┌─────────────────┐
│     main.c      │    │  test_unitaire.c│
└─────────┬───────┘    └─────────┬───────┘
          │                      │
          ▼                      ▼
┌─────────────────┐    ┌─────────────────┐
│     jeu.c       │    │                 │
│     jeu.h       │    │                 │
└─────────┬───────┘    │                 │
          │            │                 │
    ┌─────┼─────┐      │                 │
    │     │     │      │                 │
    ▼     ▼     ▼      │                 │
┌───────┬───────┬───────┐│                 │
│podium │cartes │joueur││                 │
│ .c/.h │ .c/.h │ .c/.h││                 │
└───┬───┴───┬───┴───┬───┘│                 │
    │       │       │    │                 │
    ▼       ▼       ▼    │                 │
┌─────────────────┐    │                 │
│   partie.c/h   │    │                 │
└─────────┬───────┘    │                 │
          │            │                 │
          ▼            │                 │
┌─────────────────┐    │                 │
│   ordres.c/h    │    │                 │
└─────────┬───────┘    │                 │
          │            │                 │
          ▼            │                 │
┌─────────────────┐    │                 │
│dynamic_array.c/h│    │                 │
└─────────────────┘    │                 │
                       │                 │
    ┌─────────────────┼─────────────────┐ │
    │                 │                 │ │
    ▼                 ▼                 ▼ ▼
┌─────────┐    ┌─────────────────┐ ┌─────────┐
│stdio.h  │    │   stdlib.h      │ │string.h │
└─────────┘    └─────────────────┘ └─────────┘
```

### Analyse des Dépendances

#### Niveau 0 - Bibliothèques Standard
- **stdio.h** : Entrées/sorties (printf, fgets, fopen, etc.)
- **stdlib.h** : Gestion mémoire (malloc, free, realloc, etc.)
- **string.h** : Manipulation chaînes (strcpy, strcmp, strtok, etc.)
- **ctype.h** : Tests caractères (isupper, etc.)

#### Niveau 1 - Infrastructure
- **dynamic_array.c/h** : Structure de données générique
  - Dépendances : stdlib.h, string.h
  - Rôle : Foundation pour toutes les collections

#### Niveau 2 - Modules Métier de Base
- **podium.c/h** : Gestion des podiums d'animaux
  - Dépendances : dynamic_array.h, stdio.h, string.h
  - Rôle : Manipulation des configurations d'animaux

- **joueur.c/h** : Gestion des joueurs et scores
  - Dépendances : dynamic_array.h, stdlib.h, string.h, stdio.h
  - Rôle : Gestion entités joueurs

- **cartes.c/h** : Génération et gestion des cartes
  - Dépendances : podium.h, dynamic_array.h, stdio.h, stdlib.h, string.h, time.h
  - Rôle : Création permutations et gestion cartes

- **ordres.c/h** : Validation des ordres autorisés
  - Dépendances : dynamic_array.h, stdio.h, string.h
  - Rôle : Contrôle des actions valides

#### Niveau 3 - Logique de Jeu
- **partie.c/h** : Gestion des tours et validation
  - Dépendances : joueur.h, podium.h, ordres.h, string.h, stdio.h
  - Rôle : Logique métier du jeu

#### Niveau 4 - Orchestration
- **jeu.c/h** : Module principal et coordination
  - Dépendances : Tous les modules métier + stdio.h, string.h, ctype.h
  - Rôle : Point d'entrée et orchestration globale

#### Niveau 5 - Points d'Entrée
- **main.c** : Programme principal
  - Dépendances : jeu.h
  - Rôle : Lancement application

- **test_unitaire.c** : Suite de tests
  - Dépendances : Tous les modules + assert.h
  - Rôle : Validation et qualité

## 3.3 Description des Modules

### Module Dynamic Array
**Responsabilité** : Fournir une structure de tableau dynamique générique
**Fonctionnalités clés** :
- Création avec capacité initiale
- Ajout d'éléments avec redimensionnement automatique
- Accès par index
- Suppression du dernier élément
- Gestion mémoire sécurisée

### Module Podium
**Responsabilité** : Gérer les configurations d'animaux sur les podiums
**Fonctionnalités clés** :
- Initialisation de podium vide
- Ajout d'animaux (pile LIFO)
- Manipulations (déplacement, échange, rotation)
- Comparaison de configurations
- Affichage formaté

### Module Joueur
**Responsabilité** : Gérer les entités joueurs et leurs scores
**Fonctionnalités clés** :
- Collection dynamique de joueurs
- Validation des noms (2 lettres majuscules)
- Gestion des scores
- Identification unique par ID

### Module Cartes
**Responsabilité** : Générer et gérer toutes les configurations possibles
**Fonctionnalités clés** :
- Génération algorithmique des permutations
- Gestion de la pioche et défausse
- Mélange aléatoire
- Chargement configuration depuis fichier

### Module Ordres
**Responsabilité** : Valider et gérer les ordres autorisés
**Fonctionnalités clés** :
- Chargement depuis fichier de configuration
- Validation des ordres
- Affichage des ordres disponibles
- Gestion des erreurs

### Module Partie
**Responsabilité** : Implémenter la logique de jeu et validation
**Fonctionnalités clés** :
- Parsing des commandes utilisateur
- Validation des tours de jeu
- Exécution des séquences d'ordres
- Gestion des erreurs utilisateur

### Module Jeu
**Responsabilité** : Orchestration globale du déroulement du jeu
**Fonctionnalités clés** :
- Initialisation complète du jeu
- Gestion des tours de jeu
- Coordination entre tous les modules
- Interface utilisateur principale

## 3.4 Choix Techniques et Algorithmiques

### Structure de Données
- **Dynamic Array** : Choix pour la flexibilité et performance
  - Avantages : Redimensionnement automatique, accès O(1), mémoire contiguë
  - Inconvénients : Coût de réallocation (mitigé par stratégie de doublement)

### Algorithmes de Génération
- **Heap Permute Algorithm** : Pour la génération des permutations
  - Complexité : O(n!) - optimal pour le problème
  - Avantages : Sans récursion profonde, économique en mémoire

### Gestion Mémoire
- **Stratégie d'allocation** : Allocation initiale conservatrice avec doublement
- **Libération** : Libération explicite dans tous les cas d'erreur
- **Validation** : Systématique des pointeurs NULL

### Conception Modulaire
- **Interface claire** : Séparation stricte .h/.c
- **Encapsulation** : Détails d'implémentation cachés
- **Réutilisabilité** : Modules génériques (dynamic_array)

### Gestion des Erreurs
- **Stratégie** : Retours codes d'erreur + messages informatifs
- **Robustesse** : Validation systématique des entrées
- **Récupération** : Tentatives de continuation en cas d'erreur

Cette architecture permet une évolutivité facile et une maintenance simplifiée, tout en respectant les contraintes pédagogiques du projet.