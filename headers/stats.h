#ifndef STATS_H
#define STATS_H

#include "boisson.h"


typedef struct {
    int ventes[7][NBBOISSON];
    int jourActuel;
} Stats;

void statsInitialiser(Stats *stats);

void statsEnregistrerVente(Stats *stats, int indexBoisson);

void statsObtenirVentesJour(const Stats *stats, int jour, int ventesJour[]);

void statsObtenirVentesSemaine(const Stats *stats, int ventesSemaine[][NBBOISSON]);

long statsCalculerRecettesJour(const Stats *stats, int jour, const boisson catalogue[]);

void statsCalculerRecettesSemaine(const Stats *stats, const boisson catalogue[], long recettesParJour[]);

void statsNouveauJour(Stats *stats);

int statsObtenirJourActuel(const Stats *stats);

#endif