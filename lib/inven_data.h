#pragma once 

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>
#include "../lib/inven_io.h"

#define strequal(a, b) (strcmp(a, b) == 0)
#define max(a, b) (a > b? a:b)
#define checknull_void(__var) if (__var == NULL) return
#define checknull_return(__var, __return) if (__var == NULL) return __return

#define CHUNK 64
// #define NPOS SIZE_MAX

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

extern const Item ITEM_BLANK;

typedef struct Inventory {
    size_t size;
    size_t actualSize;
    bool isSorted;
    Item *items;
} Inventory;

int isSameItem(Item *a, Item *b);

int getFileIndicator(char buffer[]);
void sortInventory(Inventory *inventory);

Item parseItemFromFile(FILE *file);
Inventory *readInventory(FILE *file);
int writeInventory(Inventory *inventory, FILE *file);
int addItem(Inventory *inventory, Item item);

Item *__ItemRealloc(Item *__ItemBefore, size_t newSize);

void removeItem(Item *items, size_t *size, int index);

// statusCode loadInventory(Inventory *inventory, FILE *file);
// Item *binarySearchID(Inventory *inventory, int id);
bool isValidItem(Item *item);
void freeInventory(Inventory *inventory);

void printFormattedCurrency(float value);
void printItem(Item *item);
void printInventory(Inventory *inventory);
void createBackup(FILE *f);
size_t searchItemByName(Inventory *inventory, const char *name);

