#ifndef INTERFACE_H_
#define INTERFACE_H_

#include "boisson.h"

void gotoxy(int x, int y);
void clear();
void listDrinks(boisson catalogue[], int size);
void printRow(boisson catalogue[], int size, int columns, int rows, int r);
void displayDrinks(boisson catalogue[], int size, int columns);
void getCode(char *pass);
void getFDC(int piece[]);
void getStock(boisson catalogue[], int size, int order[]);
void pickDrinks(boisson catalogue[], int size, int order[]);

#endif
