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
} Catalogue;

int boissonInitialiser(Catalogue *catalogue);

void boissonCatalogueLiberer(Catalogue *catalogue);

int boissonNombre(const Catalogue *catalogue);

int boissonAjouter(Catalogue *catalogue, const char nom[], int prix, int quantite);

int boissonDisponible(const Catalogue *catalogue, int index);

int boissonRetirerStock(Catalogue *catalogue, int index, int quantite);

int boissonApprovisionner(Catalogue *catalogue, int index, int quantite);

int boissonDefinirStock(Catalogue *catalogue, int index, int quantite);

int boissonDefinirPrix(Catalogue *catalogue, int index, int prix);

#endif
