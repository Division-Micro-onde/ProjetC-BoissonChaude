
#include "boisson.h"

#include <string.h>
#include <stdlib.h>
#include <limits.h>
#include <stdint.h>

int boissonNombre(const Catalogue *catalogue)
{
	if (catalogue == NULL)
	{
		return 0;
	}

	return catalogue->nombre;
}

int boissonAjouter(Catalogue *catalogue, const char nom[], int prix, int quantite)
{
	if (catalogue == NULL || nom == NULL || nom[0] == '\0' || prix < 0 || quantite < 0)
	{
		return 1;
	}

	if (strlen(nom) >= sizeof(catalogue->boissons[0].nom))
	{
		return 1;
	}

	if (catalogue->nombre < 0 || catalogue->capacite < 0 || catalogue->nombre > catalogue->capacite)
	{
		return 1;
	}

	if (catalogue->nombre == catalogue->capacite)
	{
		if (catalogue->capacite > INT_MAX / 2)
		{
			return 1;
		}

		int nouvelleCapacite = catalogue->capacite == 0 ? 4 : catalogue->capacite * 2;

		if ((size_t)nouvelleCapacite > SIZE_MAX / sizeof(boisson))
		{
			return 1;
		}

		boisson *nouveauCatalogue = realloc(
			catalogue->boissons,
			(size_t)nouvelleCapacite * sizeof(boisson)
		);

		if (nouveauCatalogue == NULL)
		{
			return 1;
		}

		catalogue->boissons = nouveauCatalogue;
		catalogue->capacite = nouvelleCapacite;
	}

	int index = catalogue->nombre;

	strcpy(catalogue->boissons[index].nom, nom);
	catalogue->boissons[index].prix = prix;
	catalogue->boissons[index].stock = quantite;

	catalogue->boissons[index].illustration[0][0] = "█";
	catalogue->boissons[index].illustration[0][1] = "█";
	catalogue->boissons[index].illustration[0][2] = "█";
	catalogue->boissons[index].illustration[0][3] = "█";

	catalogue->boissons[index].illustration[1][0] = "█";
	catalogue->boissons[index].illustration[1][1] = "█";
	catalogue->boissons[index].illustration[1][2] = "█";
	catalogue->boissons[index].illustration[1][3] = "█";

	catalogue->boissons[index].illustration[2][0] = "█";
	catalogue->boissons[index].illustration[2][1] = "█";
	catalogue->boissons[index].illustration[2][2] = "█";
	catalogue->boissons[index].illustration[2][3] = "█";

	catalogue->nombre++;

	return 0;
}

int boissonInitialiser(Catalogue *catalogue)
{
	if (catalogue == NULL)
	{
		return 1;
	}

	catalogue->boissons = NULL;
	catalogue->nombre = 0;
	catalogue->capacite = 0;

	if (boissonAjouter(catalogue, "Cappuccino", 80, 0) != 0 ||
		boissonAjouter(catalogue, "Expresso", 70, 0) != 0 ||
		boissonAjouter(catalogue, "Chocolat", 120, 0) != 0 ||
		boissonAjouter(catalogue, "The citron", 110, 0) != 0 ||
		boissonAjouter(catalogue, "Potage", 180, 0) != 0)
	{
		boissonCatalogueLiberer(catalogue);
		return 1;
	}

	return 0;
}

void boissonCatalogueLiberer(Catalogue *catalogue)
{
	if (catalogue == NULL)
	{
		return;
	}

	free(catalogue->boissons);

	catalogue->boissons = NULL;
	catalogue->nombre = 0;
	catalogue->capacite = 0;
}

int boissonDisponible(const Catalogue *catalogue, int index)
{
	if (catalogue == NULL || index < 0 || index >= catalogue->nombre)
	{
		return 1;
	}

	if (catalogue->boissons[index].stock > 0)
	{
		return 0;
	}

	return 1;
}

int boissonRetirerStock(Catalogue *catalogue, int index, int quantite)
{
	if (catalogue == NULL || index < 0 || index >= catalogue->nombre || quantite <= 0)
	{
		return 1;
	}

	if (catalogue->boissons[index].stock < quantite)
	{
		return 1;
	}

	catalogue->boissons[index].stock -= quantite;

	return 0;
}

int boissonApprovisionner(Catalogue *catalogue, int index, int quantite)
{
	if (catalogue == NULL || index < 0 || index >= catalogue->nombre || quantite <= 0)
	{
		return 1;
	}

	if (catalogue->boissons[index].stock > INT_MAX - quantite)
	{
		return 1;
	}

	catalogue->boissons[index].stock += quantite;

	return 0;
}

int boissonDefinirStock(Catalogue *catalogue, int index, int quantite)
{
	if (catalogue == NULL || index < 0 || index >= catalogue->nombre || quantite < 0)
	{
		return 1;
	}

	catalogue->boissons[index].stock = quantite;

	return 0;
}

int boissonDefinirPrix(Catalogue *catalogue, int index, int prix)
{
	if (catalogue == NULL || index < 0 || index >= catalogue->nombre || prix < 0)
	{
		return 1;
	}

	catalogue->boissons[index].prix = prix;

	return 0;
}
