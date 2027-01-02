#include <stdio.h>
#include <stdlib.h>
#include "caisse.h"

// valeurs des pieces en centimes
const int valeurPieces[6] = {200, 100, 50, 20, 10, 5};


void caisse(Caisse etatCaisse, int i, int quantiteInit) {
    // Structure de la caisse avec leur quantite respectives rangees dans un tableau
    if (i >= 0 && i < 6 && quantiteInit >= 0) {
        etatCaisse[i] = quantiteInit; // initialisation de la caisse avec la quantite initiale pour chaque piece
    }
}

int estDisponible(int montant, Caisse etatCaisse) {
    // verifie si le montant est present dans le tableau pieces
    switch(montant) {
        case 200:
            if (etatCaisse[0] > 0) {
                return 0; // disponible
            }
            break;
        case 100:
            if (etatCaisse[1] > 0) {
                return 0; // disponible
            }
            break;
        case 50:
            if (etatCaisse[2] > 0) {
                return 0; // disponible
            }
            break;
        case 20:
            if (etatCaisse[3] > 0) {
                return 0; // disponible
            }
            break;
        case 10:
            if (etatCaisse[4] > 0) {
                return 0; // disponible
            }
            break;
        case 5:
            if (etatCaisse[5] > 0) {
                return 0; // disponible
            }
            break;
        default:
            return 1; // piece incorrecte
    return 1; // piece correcte mais non disponible
    }
}

int estValide(int montant) {
    // verifie si le montant est valide (5, 10, 20, 50, 100, 200 centimes)
    switch(montant) {
        case 200:
            break;
        case 100:
            break;
        case 50:
            break;
        case 20:
            break;
        case 10:
            break;
        case 5:
            break;
        default:
            return 1; // invalide
    return 0; // valide
    }
}

int ajouterCaisse(int montant, Caisse etatCaisse) {
    // mise a jour de la caisse avec le montant donne
    switch(montant) {
        case 200:
            etatCaisse[0]++;
            break;
        case 100:
            etatCaisse[1]++;
            break;
        case 50:
            etatCaisse[2]++;
            break;
        case 20:
            etatCaisse[3]++;
            break;
        case 10:
            etatCaisse[4]++;
            break;
        case 5:
            etatCaisse[5]++;
            break;
        default:
            return 1; // erreur
    }
    return 0;
}

int enleverCaisse(int montant, Caisse etatCaisse) {
    // retirer de la caisse la piece donnee
    if (estDisponible(montant, etatCaisse)) { // si ce n'est pas disponible
        return 1; // erreur : plus en stock
    }
    switch(montant) {
        case 200:
            etatCaisse[0]--;
            break;
        case 100:
            etatCaisse[1]--;
            break;
        case 50:
            etatCaisse[2]--;
            break;
        case 20:
            etatCaisse[3]--;
            break;
        case 10:
            etatCaisse[4]--;
            break;
        case 5:
            etatCaisse[5]--;
            break;
        default:
            return 1; // erreur
    }
    return 0;
}

int encaissement(int montant, int *montantTotal, int prix, Caisse etatCaisse) {
    if (montantTotal == NULL || *montantTotal < 0 || *montantTotal%5 !=0) {
        return 1; // erreur
    }
    if (ajouterCaisse(montant, etatCaisse) != 0) { // on ajoute la piece a la caisse
        return 1; // erreur : piece refusee
    }
    *montantTotal += montant;
    if (*montantTotal < prix) {
        // si le total est inferieur au prix, on donne le montant restant a encaisser
        int prixRestant = prix - *montantTotal;
        return 0;
    } else {
        // si le montant est superieur ou egal au prix, on affiche le montant a rendre
        int monnaie = *montantTotal - prix;
        return 0; // remboursement a faire
    }
}

// essaie de rendre la monnaie avec les pieces a partir de l'indice i
// en cas d'echec, la caisse reste intacte
int essayerRendu(int monaie, Caisse etatCaisse, int i) {
    if (monaie == 0) {
        return 0; // rendu possible
    }
    if (i >= 6) {
        return 1; // rendu impossible
    }
    int piece = valeurPieces[i]; // piece en centimes
    if (monaie >= piece && estDisponible(piece, etatCaisse) == 0) {
        enleverCaisse(piece, etatCaisse); // on retire la piece de la caisse
        if (essayerRendu(monaie - piece, etatCaisse, i) == 0) {
            return 0; // rendu reussi
        }
        ajouterCaisse(piece, etatCaisse); // essai rate : on remet la piece
    }
    return essayerRendu(monaie, etatCaisse, i + 1); // on passe a la piece suivante
}

int renduPossible(int montantTotal, int prix, Caisse etatCaisse) {
    // verifie si le rendu est possible avec les pieces disponibles dans la caisse
    int monaie = montantTotal - prix; // montant a rendre en centimes
    if (monaie < 0 || monaie % 5 != 0) {
        return 1; // rendu impossible
    }
    // on utilise une copie de la caisse pour ne pas modifier l'etat de la caisse originale
    Caisse copieEtatCaisse;
    for (int i = 0; i < 6; i++) {
        copieEtatCaisse[i] = etatCaisse[i];
    }
    return essayerRendu(monaie, copieEtatCaisse, 0);
}
 
int remboursement(int montantTotal, int prix, Caisse etatCaisse) {
    // remboursement d'un montant donne en utilisant les pieces disponibles dans la caisse
    int monaie = montantTotal - prix; // montant a rendre en centimes
    if (renduPossible(montantTotal, prix, etatCaisse) != 0) {
        return 1; // remboursement impossible
    }
    return essayerRendu(monaie, etatCaisse, 0);
}