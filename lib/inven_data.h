#pragma once 

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define strequal(a, b) (strcmp(a, b) == 0)

enum Type {
    semen, cat, keramik, sanitasi, elektronik
};

typedef enum FileIndicator {
    GROUPINIT, GROUPEND, ITEMINIT, ITEMEND, ITEMNAME, ITEMDESC, ITEMPRICE, endofFileIndicator
}FileIndicator;

extern const char *strFileIndicator[];

typedef struct statusCode {
    int status;
    int errorLine;
    int errorColumn;
} statusCode;

typedef struct Item {
    int type;
    
    char name[128];
    char desc[512];
} Item;

typedef struct Inventory {
    size_t size;
    Item *items;
} Inventory;

int getFileIndicator(char buffer[]);
void sortInventory(Inventory *inventory);

Inventory *readInventory(FILE *file);
int writeInventory(Inventory *inventory, FILE *file);
int addItem(Inventory *inventory, Item item);
statusCode loadInventory(Inventory *inventory, FILE *file);
Item *binarySearchID(Inventory *inventory, int id);
bool isValidItem(Item *item);


