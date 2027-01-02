
#include "boisson.h"

#include <string.h>
#include <stdlib.h>
#include <limits.h>
#include <stdint.h>

int catalogueValide(const catalogue *index)
{
	if (index == NULL ||
		index->nombre < 0 ||
		index->capacite < 0 ||
		index->nombre > index->capacite)
	{
		return 0;
	}

	if (index->nombre > 0 && index->boissons == NULL)
	{
		return 0;
	}

	if (index->capacite > 0 && index->boissons == NULL)
	{
		return 0;
	}

	if (index->capacite == 0 && index->boissons != NULL)
	{
		return 0;
	}

	return 1;
}

int boissonNombre(const catalogue *index)
{
	if (!catalogueValide(index))
	{
		return 0;
	}

	return index->nombre;
}

int boissonAjouter(catalogue *index, const char nom[], int prix, int quantite)
{
	if (!catalogueValide(index) || nom == NULL || nom[0] == '\0' || prix < 0 || quantite < 0)
	{
		return 1;
	}

	if (strlen(nom) >= sizeof(index->boissons[0].nom))
	{
		return 1;
	}

	if (index->nombre == index->capacite)
	{
		if (index->capacite > INT_MAX / 2)
		{
			return 1;
		}

		int nouvelleCapacite = index->capacite == 0 ? 4 : index->capacite * 2;

		if ((size_t)nouvelleCapacite > SIZE_MAX / sizeof(boisson))
		{
			return 1;
		}

		boisson *nouveauCatalogue = realloc(
			index->boissons,
			(size_t)nouvelleCapacite * sizeof(boisson)
		);

		if (nouveauCatalogue == NULL)
		{
			return 1;
		}

		index->boissons = nouveauCatalogue;
		index->capacite = nouvelleCapacite;
	}

	int position = index->nombre;

index->boissons[position] = (boisson)
{
	.nom = "",
	.prix = prix,
	.stock = quantite,
	.illustration = {
		{ "█", "█", "█", "█" },
		{ "█", "█", "█", "█" },
		{ "█", "█", "█", "█" }
	}
};

strcpy(index->boissons[position].nom, nom);

	index->nombre++;

	return 0;
}

int boissonInitialiser(catalogue *index)
{
	if (index == NULL)
	{
		return 1;
	}

	if (index->boissons != NULL || index->nombre != 0 || index->capacite != 0)
	{
		return 1;
	}

	index->boissons = NULL;
	index->nombre = 0;
	index->capacite = 0;

	if (boissonAjouter(index, "Cappuccino", 80, 0) != 0 ||
		boissonAjouter(index, "Expresso", 70, 0) != 0 ||
		boissonAjouter(index, "Chocolat", 120, 0) != 0 ||
		boissonAjouter(index, "The citron", 110, 0) != 0 ||
		boissonAjouter(index, "Potage", 180, 0) != 0)
	{
		boissonCatalogueLiberer(index);
		return 1;
	}

	return 0;
}

void boissonCatalogueLiberer(catalogue *index)
{
	if (index == NULL)
	{
		return;
	}

	free(index->boissons);

	index->boissons = NULL;
	index->nombre = 0;
	index->capacite = 0;
}

int boissonDisponible(const catalogue *index, int position)
{
	if (!catalogueValide(index) || position < 0 || position >= index->nombre)
	{
		return 1;
	}

	if (index->boissons[position].stock > 0)
	{
		return 0;
	}

	return 1;
}

int boissonRetirerStock(catalogue *index, int position, int quantite)
{
	if (!catalogueValide(index) || position < 0 || position >= index->nombre || quantite <= 0)
	{
		return 1;
	}

	if (index->boissons[position].stock < quantite)
	{
		return 1;
	}

	index->boissons[position].stock -= quantite;

	return 0;
}

int boissonApprovisionner(catalogue *index, int position, int quantite)
{
	if (!catalogueValide(index) || position < 0 || position >= index->nombre || quantite <= 0)
	{
		return 1;
	}

	if (index->boissons[position].stock > INT_MAX - quantite)
	{
		return 1;
	}

	index->boissons[position].stock += quantite;

	return 0;
}

int boissonDefinirStock(catalogue *index, int position, int quantite)
{
	if (!catalogueValide(index) || position < 0 || position >= index->nombre || quantite < 0)
	{
		return 1;
	}

	index->boissons[position].stock = quantite;

	return 0;
}

int boissonDefinirPrix(catalogue *index, int position, int prix)
{
	if (!catalogueValide(index) || position < 0 || position >= index->nombre || prix < 0)
	{
		return 1;
	}

	index->boissons[position].prix = prix;

	return 0;
}
