#ifndef BOISSON_H
#define BOISSON_H

typedef struct
{
	char nom[30];
	int prix;
	int stock;
	char *illustration[3][4];
} boisson;

typedef struct
{
	boisson *boissons;
	int nombre;
	int capacite;
} catalogue;

int boissonInitialiser(catalogue *index);

void boissonCatalogueLiberer(catalogue *index);

int boissonNombre(const catalogue *index);

int boissonAjouter(catalogue *index, const char nom[], int prix, int quantite);

int boissonDisponible(const catalogue *index, int position);

int boissonRetirerStock(catalogue *index, int position, int quantite);

int boissonApprovisionner(catalogue *index, int position, int quantite);

int boissonDefinirStock(catalogue *index, int position, int quantite);

int boissonDefinirPrix(catalogue *index, int position, int prix);

#endif
