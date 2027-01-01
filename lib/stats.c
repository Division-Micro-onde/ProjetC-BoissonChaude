#include "stats.h"

#include <string.h>

void statsInitialiser(Stats *stats) {
    if (stats == NULL) return;

    for (int j = 0; j < 7; j++) {
        for (int b = 0; b < NBBOISSON; b++) {
            stats->ventes[j][b] = 0;
        }
    }
    stats->jourActuel = 0;
}

void statsEnregistrerVente(Stats *stats, int indexBoisson) {
    if (stats == NULL) return;
    if (indexBoisson < 0 || indexBoisson >= NBBOISSON) return;
    if (stats->jourActuel < 0 || stats->jourActuel >= 7) return;

    stats->ventes[stats->jourActuel][indexBoisson]++;
}

void statsObtenirVentesJour(const Stats *stats, int jour, int ventesJour[]) {
    if (stats == NULL || ventesJour == NULL) return;
    if (jour < 0 || jour >= 7) return;

    for (int b = 0; b < NBBOISSON; b++) {
        ventesJour[b] = stats->ventes[jour][b];
    }
}

void statsObtenirVentesSemaine(const Stats *stats, int ventesSemaine[][NBBOISSON]) {
    if (stats == NULL || ventesSemaine == NULL) return;

    for (int j = 0; j < 7; j++) {
        for (int b = 0; b < NBBOISSON; b++) {
            ventesSemaine[j][b] = stats->ventes[j][b];
        }
    }
}

long statsCalculerRecettesJour(const Stats *stats, int jour, const boisson catalogue[]) {
    if (stats == NULL || catalogue == NULL) return 0;
    if (jour < 0 || jour >= 7) return 0;

    long total = 0;
    for (int b = 0; b < NBBOISSON; b++) {
        total += (long)stats->ventes[jour][b] * catalogue[b].prix;
    }
    return total;
}

void statsCalculerRecettesSemaine(const Stats *stats, const boisson catalogue[], long recettesParJour[]) {
    if (stats == NULL || catalogue == NULL || recettesParJour == NULL) return;

    for (int j = 0; j < 7; j++) {
        long totalJour = 0;
        for (int b = 0; b < NBBOISSON; b++) {
            totalJour += (long)stats->ventes[j][b] * catalogue[b].prix;
        }
        recettesParJour[j] = totalJour;
    }
}

void statsNouveauJour(Stats *stats) {
    if (stats == NULL) return;
    if (stats->jourActuel >= 7 - 1) return;

    stats->jourActuel++;
    for (int b = 0; b < NBBOISSON; b++) {
        stats->ventes[stats->jourActuel][b] = 0;
    }
}

int statsObtenirJourActuel(const Stats *stats) {
    if (stats == NULL) return -1;
    return stats->jourActuel;
}