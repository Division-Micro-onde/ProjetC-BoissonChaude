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

int encaissement(int montant, int *montantTotal,
                 int prix, Caisse etatCaisse);

// Verifie si le rendu est possible sans modifier la caisse
int renduPossible(int montantTotal, int prix, Caisse etatCaisse);

// Effectue le remboursement (0 si effectue, 1 sinon)
int remboursement(int montantTotal, int prix, Caisse etatCaisse);

#endif