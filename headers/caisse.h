#ifndef CAISSE_H
#define CAISSE_H

// Quantite de chacune des 6 pieces : 200, 100, 50, 20, 10 et 5 centimes
typedef int Caisse[6];

// Initialise la quantite d'une piece dans la caisse
void caisse(Caisse etatCaisse, int i, int quantiteInit);

// Verifie si une piece est disponible dans la caisse
int estDisponible(int montant, Caisse etatCaisse);

int estValide(int montant);

// Ajoute une piece dans la caisse (0 si reussi, 1 si erreur)
int ajouterCaisse(int montant, Caisse etatCaisse);

// Retire une piece de la caisse (0 si reussi, 1 si erreur)
int enleverCaisse(int montant, Caisse etatCaisse);

// Encaisse un montant et met a jour le total deja recu
// montant et prix en euros, montantTotal en centimes
// Retourne 0 si le prix est atteint, 1 s'il ne l'est pas ou si la piece est refusee
int encaissement(int montant, int *montantTotal,
                 int prix, Caisse etatCaisse);

// Verifie si le rendu est possible sans modifier la caisse
int renduPossible(int montantTotal, int prix, Caisse etatCaisse);

// Effectue le remboursement (1 si effectue, 0 sinon)
int remboursement(int montantTotal, int prix, Caisse etatCaisse);

#endif