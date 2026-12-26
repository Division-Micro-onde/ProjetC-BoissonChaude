#include "../headers/boissons.h"

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

void boissonInitialiser(Boisson catalogue[])
{
    catalogue[0] = (Boisson) {
        .nom = "Cappuccino",
        .prix = 80,
        .stock = 0,
        .illustration = {
            { "█", "█", "█", "█" },
            { "█", "█", "█", "█" },
            { "█", "█", "█", "█" }
        }
    };

    catalogue[1] = (Boisson) {
        .nom = "Expresso",
        .prix = 70,
        .stock = 0,
        .illustration = {
            { "█", "█", "█", "█" },
            { "█", "█", "█", "█" },
            { "█", "█", "█", "█" }
        }
    };

    catalogue[2] = (Boisson) {
        .nom = "Chocolat",
        .prix = 120,
        .stock = 0,
        .illustration = {
            { "█", "█", "█", "█" },
            { "█", "█", "█", "█" },
            { "█", "█", "█", "█" }
        }
    };

    catalogue[3] = (Boisson) {
        .nom = "The citron",
        .prix = 110,
        .stock = 0,
        .illustration = {
            { "█", "█", "█", "█" },
            { "█", "█", "█", "█" },
            { "█", "█", "█", "█" }
        }
    };

    catalogue[4] = (Boisson) {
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

int boissonDisponible(const Boisson catalogue[], int index)
{
    if (index < 0 || index >= NBBOISSON) {
        return 1;
    }

    else if (catalogue[index].stock > 0) {
        return 0;
    }

    return 1;
}

int boissonRetirerStock(Boisson catalogue[], int index, int quantite)
{
    if (boissonDisponible(catalogue, index)) {
        return 1;
    }

    if (catalogue[index].stock >= quantite) {
        catalogue[index].stock = catalogue[index].stock - quantite;
        return 0;
    }

    return 1;
}

int boissonApprovisionner(Boisson catalogue[], int index, int quantite)
{
    if (index < 0 || index >= NBBOISSON || quantite <= 0) {
        return 1;
    }

    catalogue[index].stock = catalogue[index].stock + quantite;
    return 0;
}