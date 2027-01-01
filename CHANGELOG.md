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


## 2026-12-26 / V0.1.5

### Ajouts

- Ajout du module `caisse` pour gerer les pieces disponibles dans la machine.
- Ajout du type `Caisse` et du header `headers/caisse.h`.
- Ajout des fonctions `caisse`, `estDisponible`, `ajouterCaisse` et `enleverCaisse`.
- Ajout des fonctions `encaissement`, `renduPossible` et `remboursement`.

### Modifications

- Correction du nom de la fonction `boissonDefinirstock` en `boissonDefinirStock`.

## 2026-12-27 / V0.2.0

### Ajouts

- Remplacement du message de demarrage de `main.c` par l'enchainement complet de l'application.
- Initialisation du catalogue des boissons avec `boissonInitialiser`.
- Initialisation de la caisse avec les valeurs saisies pour les six types de pieces.
- Saisie du code proprietaire au demarrage.
- Configuration initiale du stock des boissons via `getStock` jusqu'au choix `-1`.
- Saisie du fond de caisse via `getFDC`.
- Ajout de la boucle principale permettant de choisir une boisson ou une commande speciale.
- Ajout du traitement de la commande `8` pour saisir puis verifier le code proprietaire avant l'ouverture des informations de caisse.
- Ajout du traitement de la commande `9` pour saisir puis verifier le code proprietaire avant l'ouverture du menu proprietaire.
- Ajout du traitement d'une vente : verification de la disponibilite, verification du rendu, retrait du stock, remboursement et ajout de la piece encaissee.

### Modifications

- Modification de `pickDrinks` pour recuperer simultanement l'identifiant de la boisson et l'indice de la piece inseree.
- Conversion dans `pickDrinks` des choix `0` a `5` en montants de 200, 100, 50, 20, 10 et 5 centimes.
- Modification de la signature de `pickDrinks` dans `headers/interface.h` : passage d'un pointeur vers un tableau `int order[]`.
- Limitation de la saisie du code proprietaire a 24 caracteres dans `getCode`.
- Ajout dans `main.c` d'une validation empechant la selection d'un identifiant de boisson negatif.

## 2027-01-01 / V0.2.1

### Ajouts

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
