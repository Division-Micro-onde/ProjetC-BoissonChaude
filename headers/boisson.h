#ifndef BOISSON_H
#define BOISSON_H

#define NBBOISSON 5 // Nombre de boissons disponibles ; Temporairement défini à 5 par défaut

typedef struct {
    char nom[30];
    int prix;
    int stock;
    char *illustration[3][4];
} Boisson;

void boissonInitialiser(Boisson catalogue[]);

int boissonDisponible(const Boisson catalogue[], int index);

int boissonRetirerStock(Boisson catalogue[], int index, int quantite);

int boissonApprovisionner(Boisson catalogue[], int index, int quantite);

#endif  