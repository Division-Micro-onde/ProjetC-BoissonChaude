
#include "stats.h"

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <limits.h>

int statsInitialiser(Stats *stats, const Catalogue *catalogue)
{
    if (stats == NULL)
    {
        return 1;
    }

    stats->ventes = NULL;
    stats->nombreBoissons = 0;
    stats->jourActuel = 0;

    if (catalogue == NULL)
    {
        return 1;
    }

    int nombre = boissonNombre(catalogue);

    if (nombre < 0)
    {
        return 1;
    }

    if (nombre > 0 && catalogue->boissons == NULL)
    {
        return 1;
    }

    if ((size_t)nombre > SIZE_MAX / (7 * sizeof(int)))
    {
        return 1;
    }

    if (nombre > 0)
    {
        stats->ventes = calloc(
            (size_t)7 * (size_t)nombre,
            sizeof(int)
        );

        if (stats->ventes == NULL)
        {
            return 1;
        }
    }

    stats->nombreBoissons = nombre;

    return 0;
}

void statsLiberer(Stats *stats)
{
    if (stats == NULL)
    {
        return;
    }

    free(stats->ventes);

    stats->ventes = NULL;
    stats->nombreBoissons = 0;
    stats->jourActuel = 0;
}

int statsSynchroniserCatalogue(Stats *stats, const Catalogue *catalogue)
{
    if (stats == NULL || catalogue == NULL)
    {
        return 1;
    }

    int nouveauNombre = boissonNombre(catalogue);

    if (nouveauNombre < 0)
    {
        return 1;
    }

    if (nouveauNombre > 0 && catalogue->boissons == NULL)
    {
        return 1;
    }

    if (nouveauNombre < stats->nombreBoissons)
    {
        return 1;
    }

    if (nouveauNombre == stats->nombreBoissons)
    {
        return 0;
    }

    if ((size_t)nouveauNombre > SIZE_MAX / (7 * sizeof(int)))
    {
        return 1;
    }

    if (stats->nombreBoissons > 0 && stats->ventes == NULL)
    {
        return 1;
    }

    int *nouvellesVentes = calloc(
        (size_t)7 * (size_t)nouveauNombre,
        sizeof(int)
    );

    if (nouvellesVentes == NULL)
    {
        return 1;
    }

    for (int jour = 0; jour < 7; jour++)
    {
        for (int boisson = 0; boisson < stats->nombreBoissons; boisson++)
        {
            size_t ancienIndex =
                (size_t)jour * (size_t)stats->nombreBoissons + (size_t)boisson;

            size_t nouvelIndex =
                (size_t)jour * (size_t)nouveauNombre + (size_t)boisson;

            nouvellesVentes[nouvelIndex] = stats->ventes[ancienIndex];
        }
    }

    free(stats->ventes);

    stats->ventes = nouvellesVentes;
    stats->nombreBoissons = nouveauNombre;

    return 0;
}

int statsEnregistrerVente(Stats *stats, const Catalogue *catalogue, int indexBoisson)
{
    if (stats == NULL || catalogue == NULL)
    {
        return 1;
    }

    if (statsSynchroniserCatalogue(stats, catalogue) != 0)
    {
        return 1;
    }

    if (indexBoisson < 0 || indexBoisson >= stats->nombreBoissons)
    {
        return 1;
    }

    if (stats->jourActuel < 0 || stats->jourActuel >= 7)
    {
        return 1;
    }

    size_t index =
        (size_t)stats->jourActuel * (size_t)stats->nombreBoissons
        + (size_t)indexBoisson;

    if (stats->ventes[index] == INT_MAX)
    {
        return 1;
    }

    stats->ventes[index]++;

    return 0;
}

int statsObtenirVentesJour(const Stats *stats, int jour, int ventesJour[])
{
    if (stats == NULL)
    {
        return 1;
    }

    if (jour < 0 || jour >= 7)
    {
        return 1;
    }

    if (stats->nombreBoissons < 0)
    {
        return 1;
    }

    if (stats->nombreBoissons == 0)
    {
        return 0;
    }

    if (ventesJour == NULL || stats->ventes == NULL)
    {
        return 1;
    }

    size_t debut =
        (size_t)jour * (size_t)stats->nombreBoissons;

    for (int boisson = 0; boisson < stats->nombreBoissons; boisson++)
    {
        ventesJour[boisson] = stats->ventes[debut + (size_t)boisson];
    }

    return 0;
}

int statsObtenirVentesSemaine(const Stats *stats, int *ventesSemaine)
{
    if (stats == NULL || stats->nombreBoissons < 0)
    {
        return 1;
    }

    if (stats->nombreBoissons == 0)
    {
        return 0;
    }

    if (ventesSemaine == NULL || stats->ventes == NULL)
    {
        return 1;
    }

    size_t taille =
        (size_t)7
        * (size_t)stats->nombreBoissons
        * sizeof(int);

    memcpy(ventesSemaine, stats->ventes, taille);

    return 0;
}

long statsCalculerRecettesJour(
    const Stats *stats,
    int jour,
    const Catalogue *catalogue
)
{
    if (stats == NULL || catalogue == NULL)
    {
        return -1;
    }

    if (jour < 0 || jour >= 7)
    {
        return -1;
    }

    if (stats->nombreBoissons < 0)
    {
        return -1;
    }

    if (boissonNombre(catalogue) != stats->nombreBoissons)
    {
        return -1;
    }

    if (stats->nombreBoissons == 0)
    {
        return 0;
    }

    if (stats->ventes == NULL || catalogue->boissons == NULL)
    {
        return -1;
    }

    long total = 0;

    for (int boisson = 0; boisson < stats->nombreBoissons; boisson++)
    {
        size_t index =
            (size_t)jour * (size_t)stats->nombreBoissons + (size_t)boisson;

        int nombreVentes = stats->ventes[index];
        int prix = catalogue->boissons[boisson].prix;

        if (nombreVentes < 0 || prix < 0)
        {
            return -1;
        }

        if (prix != 0 && (long)nombreVentes > LONG_MAX / (long)prix)
        {
            return -1;
        }

        long recetteBoisson = (long)nombreVentes * (long)prix;

        if (total > LONG_MAX - recetteBoisson)
        {
            return -1;
        }

        total += recetteBoisson;
    }

    return total;
}

int statsCalculerRecettesSemaine(
    const Stats *stats,
    const Catalogue *catalogue,
    long recettesParJour[]
)
{
    if (stats == NULL || catalogue == NULL || recettesParJour == NULL)
    {
        return 1;
    }

    if (boissonNombre(catalogue) != stats->nombreBoissons)
    {
        return 1;
    }

    for (int jour = 0; jour < 7; jour++)
    {
        long recette = statsCalculerRecettesJour(stats, jour, catalogue);

        if (recette < 0)
        {
            return 1;
        }

        recettesParJour[jour] = recette;
    }

    return 0;
}

void statsNouveauJour(Stats *stats)
{
    if (stats == NULL)
    {
        return;
    }

    if (stats->jourActuel < 0 || stats->jourActuel >= 7 - 1)
    {
        return;
    }

    stats->jourActuel++;
}

int statsObtenirJourActuel(const Stats *stats)
{
    if (stats == NULL)
    {
        return -1;
    }

    return stats->jourActuel;
}

int statsObtenirNombreBoissons(const Stats *stats)
{
    if (stats == NULL)
    {
        return -1;
    }

    return stats->nombreBoissons;
}
