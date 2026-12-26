# Changelog


## 2026-12-24 / V0.01

### Ajouts

- Creation de la structure `Boisson` contenant le nom, le prix en centimes et le stock.
- Ajout du catalogue des cinq boissons du projet : Cappuccino, Expresso, Chocolat, The citron et Potage.
- Initialisation du catalogue avec les prix imposes par le sujet.
- Initialisation du stock de chaque boisson a zero.
- Ajout de la verification de disponibilite d'une boisson.
- Ajout du retrait d'une unite lors d'une vente.
- Ajout de l'approvisionnement du stock par quantite.

## 2026-12-26 / V0.1.2

### Ajouts

- Ajout des illustrations du catalogue des boissons.
- Ajout de la gestion quantitative du retrait de stock.
- Ajout des validations d'index et de quantite pour les operations sur les boissons.
- Ajout d'une convention cohérente des retours : `0` pour une reussite et `1` pour une erreur.

### Modifications

- Passage des noms du module, des fonctions et du type `Boisson` au format camelCase.
- Renommage des fonctions du module en `boissonInitialiser`, `boissonDisponible`, `boissonRetirerStock` et `boissonApprovisionner`.
- Déplacement et correction du module vers les fichiers `lib/boisson.c` et `headers/boisson.h`.
- Correction de la compilation et de l'indentation du module boisson.

## 2026-12-26 / V0.1.3

### Ajouts

- Ajout d'un Makefile Linux avec les cibles `all` et `clean`.
- Compilation des fichiers `.o` dans le dossier `bin/`.
- Placement de l'executable dans le dossier `bin/`.
- Compilation avec les options GCC `-Wall -Wextra`.

## 2026-12-26 / V0.1.4

### Ajouts

- Ajout de la fonction `boissonDefinirstock` et `boissonDefinirPrix`.
- Ajout du module `interface`.
- Ajout des fonctions `gotoxy` et `clear` pour positionner le curseur et effacer l'affichage du terminal.
- Ajout de `listDrinks` pour afficher les boissons, leurs prix, leur stock et leur identifiant.
- Ajout de `printRow` et `displayDrinks` pour preparer l'affichage du catalogue sur plusieurs colonnes.
- Ajout de `getCode` pour demander le code du proprietaire.
- Ajout de `getFDC` pour saisir les quantites de pieces du fond de caisse.
- Ajout de `getStock` pour selectionner une boisson et saisir son nouveau stock.
- Ajout de `pickDrinks` pour afficher le catalogue et saisir le choix de la boisson.

## Modification
- Amélioration et optimisation de `Makefile`.


