#include <stdio.h>
#include <stdlib.h>

typedef int Caisse[6];
//pieces[6] = {2.0, 1.0, 0.50, 0.20, 0.10, 0.05};  valeurs des pièces en euros

void caisse(Caisse etat, int pieces[6]) {
    // Structure de la caisse avec les pieces et leur quantite respectives rangees dans un tableau 2D
    for(int i = 0; i < 6; i++) {
        printf("Nombrede pieces de %f euros : ", pieces[i]);
        scanf("%d", &etat[i]);
    }
}

int ajouterCaisse(int montant, Caisse etat) {
    // mise a jour de la caisse avec le montant donne
    // a faire : ajouter le montant dans etat a sa place (maj)
    int montantCentimes = montant * 100; // convertir le montant en centimes pour eviter les erreurs d'arrondi
    switch(montantCentimes) {
        case 200:
            etat[0]++;
            break;
        case 100:
            etat[1]++;
            break;
        case 50:
            etat[2]++;
            break;
        case 20:
            etat[3]++;
            break;
        case 10:
            etat[4]++;
            break;
        case 5:
            etat[5]++;
            break;
        default:
            return 1; // erreur
    }
    return 0;
}

int enleverCaisse(int montant, Caisse etat) {
    // mise a jour de la caisse avec le montant donne
    // a faire : ajouter le montant dans etat a sa place (maj)
    int montantCentimes = montant * 100; // convertir le montant en centimes pour eviter les erreurs d'arrondi
    switch(montantCentimes) {
        case 200:
            etat[0]--;
            break;
        case 100:
            etat[1]--;
            break;
        case 50:
            etat[2]--;
            break;
        case 20:
            etat[3]--;
            break;
        case 10:
            etat[4]--;
            break;
        case 5:
            etat[5]--;
            break;
        default:
            return 1; // erreur
    }
    return 0;
}

int encaissement(int montant, int montantTotal, int prix, Caisse etat) {
    // encaissement d'un montant donne en utilisant les pieces disponibles dans la caisse
    int montantCentimes = montant * 100; // convertir le montant en centimes pour eviter les erreurs d'arrondi
    montantTotal += montantCentimes;
    ajouterCaisse(montant, etat); // mise a jour de la caisse avec le montant donne
    if (montantTotal < prix) {
        // si le total est inferieur au prix, on donne le montant restant a encaisser
        int prixRestant = prix - montantTotal;
        return 1;
    } else if (montantTotal > prix) {
        // si le montant est superieur au prix, on affiche le montant a rendre
        int monnaie = montantTotal - prix;
        return 0; // remboursement a faire
    } else if (montantTotal == prix) {
        return 0; // pas de remboursement a faire
    } else {
        return 1; // erreur
    }
}

void remboursement(int montantTotal, int prix, int pieces[6], Caisse etat) {
    // remboursement d'un montant donne en utilisant les pieces disponibles dans la caisse
    int monaie = montantTotal - prix;
    double monaieEuros = monaie / 100.0; // convertir le montant en euros pour l'affichage
    while (monaieEuros > 0) {
        for (int i = 0; i < 6; i++) {
            if (monaieEuros >= pieces[i] && etat[i] > 0) {
                monaieEuros -= pieces[i];
                enleverCaisse(pieces[i], etat);
            }
        }
    }
}

void remboursementImpossible(int montantTotal) {
    int monnaie = montantTotal;
}