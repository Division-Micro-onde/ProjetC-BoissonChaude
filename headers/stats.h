
#ifndef STATS_H
#define STATS_H

#include "boisson.h"

typedef struct
{
    int *ventes;
    int nombreBoissons;
    int jourActuel;
} Stats;

int statsInitialiser(Stats *stats, const Catalogue *catalogue); // Initialise les statistiques selon le catalogue.
void statsLiberer(Stats *stats); // Libère la mémoire des statistiques.

int statsSynchroniserCatalogue(Stats *stats, const Catalogue *catalogue); // Synchronise les statistiques avec le catalogue.
int statsEnregistrerVente(Stats *stats, const Catalogue *catalogue, int indexBoisson); // Enregistre une vente.

int statsObtenirVentesJour(const Stats *stats, int jour, int ventesJour[]); // Récupère les ventes d'un jour.
int statsObtenirVentesSemaine(const Stats *stats, int *ventesSemaine); // Récupère les ventes de la semaine.

long statsCalculerRecettesJour(const Stats *stats, int jour, const Catalogue *catalogue); // Calcule les recettes d'un jour.
int statsCalculerRecettesSemaine(const Stats *stats, const Catalogue *catalogue, long recettesParJour[]); // Calcule les recettes de la semaine.

void statsNouveauJour(Stats *stats); // Passe au jour suivant.
int statsObtenirJourActuel(const Stats *stats); // Retourne le jour actuel.
int statsObtenirNombreBoissons(const Stats *stats); // Retourne le nombre de boissons suivies.

#endif
