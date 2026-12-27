#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "boisson.h"
#include "interface.h"
#include "caisse.h"



int main()
{
  bool running = true;
  boisson catalogue[32];
  Caisse etatCaisse;
  boissonInitialiser(catalogue);
  char MDP[24];
  getCode(MDP);
  int size = 5; //* Temporaire
  int restock[2];
  do {
    restock[0]=0;
    restock[1]=-1;
    getStock(catalogue,size,restock);
    if (restock[1] == -1) break;
    else {
      boissonDefinirStock(catalogue,restock[0],restock[1]);
    }
  } while(restock[1]!=-1);
  int FDC[6];
  getFDC(FDC);
  for (int i = 0; i < 6; i++)
  {
    etatCaisse[i] = FDC[i];
  }
  do {
    int order[2] = {0,0};
    pickDrinks(catalogue,size,order);
    if (order[0] == 8)
    {
      char code[24] = "";
      getCode(code);
      if (!strcmp(code,MDP))
      {
        printf("WIP");
      }
    }
    else if (order[0] == 9)
    {
      char code[24] = "";
      getCode(code);
      if (!strcmp(code,MDP))
      {
        printf("WIP");
      }
    }
    else if (order[0] < size)
    {
      if (!renduPossible(order[1],catalogue[order[0]].prix/100.0,etatCaisse))
      {
        printf("1");
        running = false;
      }
      else if (boissonRetirerStock(catalogue,order[0],1))
      {
        printf("2");
        running = false;
      }
      else
      {
        remboursement(order[1],catalogue[order[0]].prix,etatCaisse);
        ajouterCaisse(order[1]/100.0, etatCaisse);
      }


    }
  } while (running);

  return 0;
}
