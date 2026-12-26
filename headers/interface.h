#ifndef INTERFACE_H_
#define INTERFACE_H_

#include "boisson.h"

void gotoxy(int x, int y);
void clear();
void list(boisson stock[], int size);
void printRow(boisson stock[], int size, int columns, int rows, int r);
void display(boisson stock[], int size, int columns);
void code(char *pass);
void fdc(int piece[]);
void restock(boisson stock[], int size, int order[]);
void pick(boisson stock[], int size, int *order);

#endif
