#include <stdio.h>
#include <stdlib.h>
#include "caisse.h"

// valeurs des pieces en centimes
static const int valeurPieces[6] = {200, 100, 50, 20, 10, 5};

// convertir un montant en euros en centimes (le + 0.5f evite les erreurs d'arrondi)
static int enCentimes(float montant) {
    return (int)(montant * 100 + 0.5f);
}

void caisse(Caisse etatCaisse, int i, int quantitéInit) {
    // Structure de la caisse avec leur quantite respectives rangees dans un tableau
    if (i >= 0 && i < 6 && quantitéInit >= 0) {
        etatCaisse[i] = quantitéInit; // initialisation de la caisse avec la quantite initiale pour chaque piece
    }
}

int estDisponible(float montant, Caisse etatCaisse) {
    // verifie si le montant est present dans le tableau pieces
    int montantCentimes = enCentimes(montant); // convertir le montant en centimes pour eviter les erreurs d'arrondi
    switch(montantCentimes) {
        case 200:
            if (etatCaisse[0] > 0) {
                return 1; // disponible
            }
            break;
        case 100:
            if (etatCaisse[1] > 0) {
                return 1; // disponible
            }
            break;
        case 50:
            if (etatCaisse[2] > 0) {
                return 1; // disponible
            }
            break;
        case 20:
            if (etatCaisse[3] > 0) {
                return 1; // disponible
            }
            break;
        case 10:
            if (etatCaisse[4] > 0) {
                return 1; // disponible
            }
            break;
        case 5:
            if (etatCaisse[5] > 0) {
                return 1; // disponible
            }
            break;
        default:
            return 0; // absent
    }
    return 0; // piece connue mais plus en stock
}

int ajouterCaisse(float montant, Caisse etatCaisse) {
    // mise a jour de la caisse avec le montant donne
    int montantCentimes = enCentimes(montant); // convertir le montant en centimes pour eviter les erreurs d'arrondi
    switch(montantCentimes) {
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

int enleverCaisse(float montant, Caisse etatCaisse) {
    // retirer de la caisse la piece donnee
    if (!estDisponible(montant, etatCaisse)) {
        return 1; // erreur : piece inexistante ou plus en stock
    }
    int montantCentimes = enCentimes(montant); // convertir le montant en centimes pour eviter les erreurs d'arrondi
    switch(montantCentimes) {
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

int encaissement(float montant, int *montantTotal, float prix, Caisse etatCaisse) {
    // encaissement d'une piece : montant et prix en euros, montantTotal en centimes
    int montantCentimes = enCentimes(montant); // convertir le montant en centimes pour eviter les erreurs d'arrondi
    int prixCentimes = enCentimes(prix); // convertir le prix en centimes pour eviter les erreurs d'arrondi
    if (ajouterCaisse(montant, etatCaisse) != 0) { // mise a jour de la caisse avec le montant donne
        return 1; // erreur : piece refusee
    }
    *montantTotal += montantCentimes;
    if (*montantTotal < prixCentimes) {
        // si le total est inferieur au prix, on donne le montant restant a encaisser
        int prixRestant = prixCentimes - *montantTotal;
        printf("Reste a payer : %d centimes\n", prixRestant);
        return 1;
    } else if (*montantTotal > prixCentimes) {
        // si le montant est superieur au prix, on affiche le montant a rendre
        int monnaie = *montantTotal - prixCentimes;
        printf("A rendre : %d centimes\n", monnaie);
        return 0; // remboursement a faire
    }
    return 0; // pas de remboursement a faire
}

// essaie de rendre la monnaie avec les pieces a partir de l'indice i
// en cas d'echec, la caisse reste intacte
static int essayerRendu(int monaie, Caisse etatCaisse, int i) {
    if (monaie == 0) {
        return 1; // rendu possible
    }
    if (i >= 6) {
        return 0; // rendu impossible
    }
    float piece = valeurPieces[i] / 100.0f; // piece en euros
    if (monaie >= valeurPieces[i] && estDisponible(piece, etatCaisse)) {
        enleverCaisse(piece, etatCaisse); // retirer la piece de la caisse
        if (essayerRendu(monaie - valeurPieces[i], etatCaisse, i)) {
            return 1;
        }
        ajouterCaisse(piece, etatCaisse); // essai rate : on remet la piece
    }
    return essayerRendu(monaie, etatCaisse, i + 1); // on passe a la piece suivante
}

int renduPossible(int montantTotal, float prix, Caisse etatCaisse) {
    // verifie si le rendu est possible avec les pieces disponibles dans la caisse
    int monaie = montantTotal - enCentimes(prix); // montant a rendre en centimes
    if (monaie < 0 || monaie % 5 != 0) {
        return 0;
    }
    // on utilise une copie de la caisse pour ne pas modifier l'etat de la caisse originale
    Caisse copieEtatCaisse;
    for (int i = 0; i < 6; i++) {
        copieEtatCaisse[i] = etatCaisse[i];
    }
    return essayerRendu(monaie, copieEtatCaisse, 0);
}

int remboursement(int montantTotal, float prix, Caisse etatCaisse) {
    // remboursement d'un montant donne en utilisant les pieces disponibles dans la caisse
    int monaie = montantTotal - enCentimes(prix); // montant a rendre en centimes
    if (!renduPossible(montantTotal, prix, etatCaisse)) {
        return 0; // remboursement impossible
    }
    return essayerRendu(monaie, etatCaisse, 0); // 1 : remboursement effectue
}