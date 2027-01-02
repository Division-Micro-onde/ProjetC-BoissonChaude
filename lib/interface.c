#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "interface.h"
#include "boisson.h"

void gotoxy(int x, int y)
{
  printf("\033[%d;%dH",y,x);
  fflush(stdout);
}
void clear()
{
  printf("\033[2J");
  gotoxy(1,1);
  fflush(stdout);
}
void listDrinks(boisson catalogue[], int size)
{
  for (int i = 0; i < size; i++)
  {
    printf("%d - %s : %.2f€ - %d  in stock\n", i, catalogue[i].nom, catalogue[i].prix / 100.0, catalogue[i].stock);
  }
}
void printRow(boisson catalogue[], int size, int columns, int rows, int r)
{
  printf("WIP");
}
void displayDrinks(boisson catalogue[], int size, int columns)
{
  int rows = (size + columns - 1) / columns;
  for(int r = 0; r < rows; r++)
  {
    printRow(catalogue,size,columns,rows,r);
  }
}
void getCode(char *pass)
{
  clear();
  printf("Code Proprietaire : ");
  scanf("%24s",pass);
}
void getFDC(int piece[])
{
  clear();
  printf("Nombre de pieces de 2.00€ : ");
  scanf("%d",&piece[0]);
  printf("Nombre de pieces de 1.00€ : ");
  scanf("%d",&piece[1]);
  printf("Nombre de pieces de 0.50€ : ");
  scanf("%d",&piece[2]);
  printf("Nombre de pieces de 0.20€ : ");
  scanf("%d",&piece[3]);
  printf("Nombre de pieces de 0.10€ : ");
  scanf("%d",&piece[4]);
  printf("Nombre de pieces de 0.05€ : ");
  scanf("%d",&piece[5]);
}
void getStock(boisson catalogue[], int size, int order[])
{
  int choice = 0;
  clear();
  listDrinks(catalogue,size);
  printf("Tapez -1 pour quitter, ou choisissez l'ID d'une boisson : ");
  scanf("%d", &choice);
  order[0]=choice;
    if (choice == -1) return;
  printf("Quel est le nouveau catalogue? ");
  scanf("%d",&order[1]);
}
void pickDrinks(boisson catalogue[], int size, int order[])
{
  clear();
  listDrinks(catalogue,size);
  printf("Pour consulter le fond de caisse, tapez 8, pour ouvrir le menu propriétaire, tapez 9\n");
  printf("Votre choix ? ");
  scanf("%d",&order[0]);
  if (order[0] != 8 && order[0] != 9)
  {
    printf("Pour utiliser une piece de 2.00€ : Tapez 0\n");
    printf("Pour utiliser une piece de 1.00€ : Tapez 1\n");
    printf("Pour utiliser une piece de 0.50€ : Tapez 2\n");
    printf("Pour utiliser une piece de 0.20€ : Tapez 3\n");
    printf("Pour utiliser une piece de 0.10€ : Tapez 4\n");
    printf("Pour utiliser une piece de 0.05€ : Tapez 5\n");
    scanf("%d",&order[1]);
    switch (order[1])
    {
      case 0:
      order[1]=200;
      break;
      case 1:
      order[1]=100;
      break;
      case 2:
      order[1]=50;
      break;
      case 3:
      order[1]=20;
      break;
      case 4:
      order[1]=10;
      break;
      case 5:
      order[1]=5;
    }
  }
  clear();
}
