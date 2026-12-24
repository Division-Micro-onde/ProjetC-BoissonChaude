#ifndef BOISSONS_H
#define BOISSONS_H

#define NB_BOISSONS 5

typedef struct {
    char nom[30];
    int prix;
    int stock;
    char *illustration[3][4];
} Boisson;

void boissons_initialiser(Boisson catalogue[]);

int boissons_disponible(const Boisson catalogue[], int index);

int boissons_retirer_stock(Boisson catalogue[], int index);

int boissons_approvisionner(Boisson catalogue[], int index, int quantite);

#endif  