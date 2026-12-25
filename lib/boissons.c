#include "../headers/boissons.h"

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

void boissons_initialiser(Boisson catalogue[])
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

int boissons_disponible(const Boisson catalogue[], int index)
{
    if (index < 0 || index >= NB_BOISSONS) {
        return 0;
    }

    if (catalogue[index].stock > 0) {
        return 1;
    }

    return 0;
}

int boissons_retirer_stock(Boisson catalogue[], int index)
{
    if (!boissons_disponible(catalogue, index)) {
        return 0;
    }

    catalogue[index].stock = catalogue[index].stock - 1;
    return 1;
}

int boissons_approvisionner(Boisson catalogue[], int index, int quantite)
{
    if (index < 0 || index >= NB_BOISSONS || quantite <= 0) {
        return 0;
    }

    catalogue[index].stock = catalogue[index].stock + quantite;
    return 1;
}