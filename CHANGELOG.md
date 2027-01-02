Mark# Changelog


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

Renommer Catalogue en catalo- Ajout d'un Makefile Linux avec les cibles `all` et `clean`.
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

## 2027-01-01 / V0.2.1

### Ajouts

- Ajout d'un catalogue dynamique de boissons avec gestion de sa capacite.
- Ajout du type `catalogue` regroupant le tableau dynamique de boissons, leur nombre et leur capacite.
- Ajout des fonctions `boissonNombre`, `boissonAjouter` et `boissonCatalogueLiberer`.
- Ajout d'une valeur de retour aux fonctions `boissonInitialiser` et `boissonAjouter` pour signaler une erreur.
- Ajout de l'initialisation automatique des illustrations lors de l'ajout d'une boisson.
- Ajout de la verification des pointeurs nuls et des erreurs d'allocation memoire.
- Ajout de protections contre les debordements lors de l'ajout de boissons et de l'approvisionnement du stock.
- Ajout du module `stats` pour le suivi des ventes sur une semaine glissante.
- Ajout de la structure `Stats` pour stocker les ventes des 7 jours, le nombre de boissons suivies et le jour courant.
- Ajout de `statsInitialiser` pour mettre a zero les ventes et placer `jourActuel` au jour 0.
- Ajout de `statsEnregistrerVente` pour incrementer le compteur de ventes d'une boisson au jour courant.
- Ajout de `statsObtenirVentesJour` pour recuperer le tableau des ventes d'un jour donne.
- Ajout de `statsObtenirVentesSemaine` pour recuperer les ventes des 7 jours.
- Ajout de `statsCalculerRecettesJour` pour calculer le chiffre d'affaires d'un jour en centimes.
- Ajout de `statsCalculerRecettesSemaine` pour calculer le chiffre d'affaires de la semaine en centimes.
- Ajout de `statsNouveauJour` pour faire avancer le jour courant (modulo 7) et remettre a zero le nouveau jour.
- Ajout de `statsObtenirJourActuel` pour recuperer l'indice du jour courant (0=lundi ... 6=dimanche).
- Ajout d'une allocation dynamique des ventes selon le nombre de boissons du catalogue.
- Ajout de `statsLiberer` pour liberer la memoire des statistiques.
- Ajout de `statsSynchroniserCatalogue` pour adapter les statistiques lors de l'ajout de boissons au catalogue.
- Ajout de la conservation des ventes deja enregistrees lors de l'extension du catalogue.
- Ajout de `statsObtenirNombreBoissons` pour recuperer le nombre de boissons suivies.
- Ajout d'une sauvegarde du prix de chaque boisson au moment de l'enregistrement d'une vente.
- Ajout de validations sur les pointeurs, les allocations memoire, les indices et les debordements numeriques dans le module `stats`.


### Modifications

- Remplacement du tableau statique de cinq boissons par une structure `Catalogue` contenant les boissons, leur nombre et leur capacite.
- Adaptation des fonctions du module boisson pour utiliser le catalogue dynamique.
- Amelioration des validations des index, des quantites, des prix et des noms de boissons.
- Remplacement de l'initialisation directe du tableau par l'ajout dynamique des boissons du catalogue.

### Corrections

- Correction de la gestion du stock lors du retrait et de l'approvisionnement.
- Correction des acces hors limites dans les operations sur les boissons.
- Liberation explicite de la memoire allouee au catalogue.
