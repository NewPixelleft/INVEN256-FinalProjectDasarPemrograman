#pragma once 

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include "../lib/inven_io.h"

#define strequal(a, b) (strcmp(a, b) == 0)
#define max(a, b) (a > b? a:b)

#define CHUNK 64

enum Type {
    semen, cat, keramik, sanitasi, elektronik
};

typedef enum FileIndicator {
    GROUPINIT, GROUPEND, ITEMINIT, ITEMEND, ITEMNAME, ITEMDESC, ITEMPRICE, endofFileIndicator
}FileIndicator;

extern const char *strFileIndicator[];
extern const char *typeName[];

typedef struct statusCode {
    int status;
    int errorLine;
    int errorColumn;
} statusCode;

typedef struct Item {
    int type;
    
    char name[128];
    char desc[512];

    float price;
} Item;

typedef struct Inventory {
    size_t size;
    size_t actualSize;
    Item *items;
} Inventory;

int getFileIndicator(char buffer[]);
void sortInventory(Inventory *inventory);

Item parseItemFromFile(FILE *file);
Inventory *readInventory(FILE *file);
int writeInventory(Inventory *inventory, FILE *file);
int addItem(Inventory *inventory, Item item);

// statusCode loadInventory(Inventory *inventory, FILE *file);
// Item *binarySearchID(Inventory *inventory, int id);
bool isValidItem(Item *item);
void freeInventory(Inventory *inventory);

void printFormattedCurrency(float value);
void printItem(Item *item);
void printInventory(Inventory *inventory);
void searchItemByName(const char *name);


