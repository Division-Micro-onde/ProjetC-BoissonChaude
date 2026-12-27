#include "../headers/boisson.h"

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

void boissonInitialiser(boisson catalogue[])
{
    catalogue[0] = (boisson)
    {
        .nom = "Cappuccino",
        .prix = 80,
        .stock = 0,
        .illustration = {
            { "█", "█", "█", "█" },
            { "█", "█", "█", "█" },
            { "█", "█", "█", "█" }
        }
    };

    catalogue[1] = (boisson)
    {
        .nom = "Expresso",
        .prix = 70,
        .stock = 0,
        .illustration = {
            { "█", "█", "█", "█" },
            { "█", "█", "█", "█" },
            { "█", "█", "█", "█" }
        }
    };

    catalogue[2] = (boisson)
    {
        .nom = "Chocolat",
        .prix = 120,
        .stock = 0,
        .illustration = {
            { "█", "█", "█", "█" },
            { "█", "█", "█", "█" },
            { "█", "█", "█", "█" }
        }
    };

    catalogue[3] = (boisson)
    {
        .nom = "The citron",
        .prix = 110,
        .stock = 0,
        .illustration = {
            { "█", "█", "█", "█" },
            { "█", "█", "█", "█" },
            { "█", "█", "█", "█" }
        }
    };

    catalogue[4] = (boisson)
    {
        .nom = "Potage",
        .prix = 180,
        .stock = 0,
        .illustration = {
            { "█", "█", "█", "█" },
            { "█", "█", "█", "█" },
            { "█", "█", "█", "█" }
        }
    };
}

int boissonDisponible(const boisson catalogue[], int index)
{
    if (index < 0 || index >= NBBOISSON)
    {
        return 1;
    }

    if (catalogue[index].stock > 0)
    {
        return 0;
    }

    return 1;
}

int boissonRetirerStock(boisson catalogue[], int index, int quantite)
{
    if (boissonDisponible(catalogue, index))
    {
        return 1;
    }

    if (catalogue[index].stock >= quantite)
    {
        catalogue[index].stock = catalogue[index].stock - quantite;
        return 0;
    }

    return 1;
}

int boissonApprovisionner(boisson catalogue[], int index, int quantite)
{
    if (index < 0 || index >= NBBOISSON || quantite <= 0)
    {
        return 1;
    }

    catalogue[index].stock = catalogue[index].stock + quantite;
    
    return 0;
}

int boissonDefinirStock(boisson catalogue[], int index, int quantite)
{
    if (index < 0 || index >= NBBOISSON || quantite < 0)
    {
        return 1;
    }

    catalogue[index].stock = quantite;

    return 0;
}

int boissonDefinirPrix(boisson catalogue[], int index, int prix)
{
    if (index < 0 || index >= NBBOISSON || prix < 0)
    {
        return 1;
    }

    catalogue[index].prix = prix;

    return 0;
}