#ifndef BOISSON_H
#define BOISSON_H

#define NBBOISSON 5 // Nombre de boisson disponibles ; Temporairement défini à 5 par défaut

typedef struct {
    char nom[30];
    int prix;
    int stock;
    char *illustration[3][4];
} boisson;

void boissonInitialiser(boisson catalogue[]);

int boissonDisponible(const boisson catalogue[], int index);

int boissonRetirerStock(boisson catalogue[], int index, int quantite);

int boissonApprovisionner(boisson catalogue[], int index, int quantite);

int boissonDefinirstock(boisson catalogue[], int index, int quantite);

int boissonDefinirPrix(boisson catalogue[], int index, int prix);

#endif  