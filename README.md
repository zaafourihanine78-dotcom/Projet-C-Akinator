# Akinator en C

Mini-jeu inspiré d'Akinator, écrit en langage C. Le joueur pense à un animal, un personnage ou un objet. Le programme pose des questions (réponses **oui / non**) pour deviner à quoi il pense. S'il se trompe, il **apprend** : il demande la bonne réponse et une question qui la distingue, puis enregistre le tout dans sa base de données.

## Fonctionnalités

- **Chargement de la base** depuis `dataBase.txt` sous forme d'arbre binaire de décision (version récursive `creer_arbre`, version itérative avec pile `creer_arbre2`).
- **Parcours interactif** de l'arbre : `1` = oui (fils gauche), `0` = non (fils droit).
- **Retour en arrière** (`2`) pour annuler une réponse, grâce à une pile. (module complémentaire)
- **Apprentissage** : si la devinette est fausse, ajout d'une nouvelle question et d'une nouvelle réponse (`ajouter`).
- **Correction / suppression** d'une réponse « non adaptable avec les questions » (`parcoursarbreCorriger`, `supprimer`). (module complémentaire)
- **Sauvegarde automatique** de l'arbre mis à jour dans `dataBase.txt` (`sauvgarder`).
- **Rejouer** autant de fois que souhaité, avec libération de la mémoire en fin de programme.

## Organisation du dépôt

```
.
├── proj.c         # programme principal : arbre, parcours, apprentissage, sauvegarde
├── pile.c         # implémentation de la pile (liste chaînée générique)
├── pile.h         # déclarations de la pile
├── dataBase.txt   # jeu de données : arbre de hauteur 10 (55 réponses, 54 questions)
├── arbre.png      # schéma de l'arbre contenu dans dataBase.txt
└── README.md
```

### Structures de données

- `noeud` : une chaîne `valeur` (question ou réponse), un fils `gauche` (oui) et un fils `droite` (non).
  Une **feuille** (deux fils `NULL`) est une réponse ; un nœud interne est une question.
- `pile` / `element` : pile générique (`void *`) avec `newpile`, `empiler`, `depiler`, `pileEstVide`, `freepile`.

### Format de `dataBase.txt`

Parcours **préfixe** de l'arbre (nœud, sous-arbre gauche, sous-arbre droit), un élément par ligne, avec `NULL` pour un fils vide :

```
Etre vivant?
Un animal?
...
Requin
NULL
NULL
```

Chaque question doit avoir **deux** fils non vides. Le fichier fourni respecte cette règle.
Le schéma complet est dans `arbre.png` : hauteur 10, 55 feuilles, profondeur moyenne des feuilles d'environ 6,3.

## Compilation et exécution

Prérequis : un compilateur C (gcc ou équivalent).

```bash
gcc proj.c pile.c -o akinator
./akinator          # Windows : akinator.exe
```

Le programme doit être lancé **dans le dossier contenant `dataBase.txt`**, car il lit et réécrit ce fichier.

## Utilisation

1. Pensez à un animal, un personnage ou un objet, puis appuyez sur Entrée.
2. Répondez aux questions avec `1` (oui) ou `0` (non) ; `2` revient à la question précédente.
3. Le programme propose une réponse :
   - `1` : il a deviné, la base reste inchangée ;
   - `0` : saisissez votre réponse et une question qui la distingue de celle proposée, puis précisez si la réponse à cette question est oui ou non. La base est enregistrée ;
   - `2` : la réponse est « non adaptable avec les questions » : choisissez de la **corriger** (en la replaçant dans l'arbre) ou de la **supprimer**.
4. Choisissez de rejouer (`1`) ou de quitter (`0`).

### Exemple

```
Etre vivant?            -> 1
Un animal?              -> 1
Vit dans l'eau?         -> 1
A des nageoires?        -> 1
Est un mammifere?       -> 1
Est tres grand?         -> 1
Vous pensez a Baleine ? -> 1 (trouvé !)
```

## Remarques

- Les questions ajoutées doivent être formulées comme « Un... ? » ou « A... ? » : le programme affiche « *réponse* + *question* » pour demander la confirmation.
- Pour repartir d'une base propre, restaurez le `dataBase.txt` d'origine depuis le dépôt.

## Auteur(s)

Hanine Zaafouri
Abir Majdoub
Ayoub Khlif