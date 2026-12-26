#ifndef BOISSONS_H
#define BOISSONS_H

#define NBBOISSON 5 // Nombre de boissons disponibles ; Temporairement défini à 5 par défaut

typedef struct {
    char nom[30];
    int prix;
    int stock;
    char *illustration[3][4];
} Boisson;

void boissonsInitialiser(Boisson catalogue[]);

int boissonsDisponible(const Boisson catalogue[], int index);

int boissonsRetirerStock(Boisson catalogue[], int index, int quantite);

int boissonsApprovisionner(Boisson catalogue[], int index, int quantite);

#endif  