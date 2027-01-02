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
} catalogue;

int boissonInitialiser(catalogue *index); // Initialise le catalogue donné et renvoie 0 en cas de réussite ou 1 en cas d'échec.

void boissonCatalogueLiberer(catalogue *index); // Libère les boissons du catalogue donné et ne renvoie rien.

int boissonNombre(const catalogue *index); // Compte les boissons du catalogue donné et renvoie ce nombre ou 0 si le catalogue est nul.

int boissonAjouter(catalogue *index, const char nom[], int prix, int quantite); // Ajoute une boisson au catalogue avec son nom, son prix et sa quantité, puis renvoie 0 en cas de réussite ou 1 en cas d'échec.

int boissonDisponible(const catalogue *index, int position); // Vérifie la position d'une boisson dans le catalogue et renvoie 0 si elle est disponible ou 1 si elle ne l'est pas.

int boissonRetirerStock(catalogue *index, int position, int quantite); // Retire une quantité du stock d'une boisson à une position donnée et renvoie 0 en cas de réussite ou 1 en cas d'échec.

int boissonApprovisionner(catalogue *index, int position, int quantite); // Ajoute une quantité au stock d'une boisson à une position donnée et renvoie 0 en cas de réussite ou 1 en cas d'échec.

int boissonDefinirStock(catalogue *index, int position, int quantite); // Définit la quantité en stock d'une boisson à une position donnée et renvoie 0 en cas de réussite ou 1 en cas d'échec.

int boissonDefinirPrix(catalogue *index, int position, int prix); // Définit le prix d'une boisson à une position donnée et renvoie 0 en cas de réussite ou 1 en cas d'échec.

int catalogueValide(const catalogue *index); // Vérifie la cohérence du catalogue et renvoie 1 si elle est valide ou 0 si elle ne l'est pas.
#endif
