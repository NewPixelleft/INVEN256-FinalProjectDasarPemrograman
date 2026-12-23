#pragma once

#include "inven_io.h"
#include "inven_data.h"
#include <stdlib.h>
#include <ctype.h>
#include <errno.h> 
#include <limits.h>

typedef struct Menu {
    int menu_id;
    const char *menu_name;
    char shortcut;
    
    void (*on_click)(struct Menu* self, Inventory** inventory);
}Menu ;

void addData(Menu *self, Inventory **inventory);
void changeData(Menu *self, Inventory **inventory);
void removeData(Menu *self, Inventory **inventory);
void showData(Menu *self, Inventory **inventory);
void Exit(Menu  *self, Inventory **inventory);

// void Undo(Menu *self, Inventory **inventory);
// void Redo(Menu *self, Inventory **inventory);

enum id_menu {
    id_TambahData, id_UbahData, id_HapusData, id_TampilkanData, id_Exit, MENUSIZE
};

// enum id_setup_menu {
//     id_LoadBackup, id_LocateData, id_SetupData, setupMenuSIZE
// };
extern const char* invenTitle;
extern Menu mTambahData;
extern Menu mUbahData;
extern Menu mHapusData;
extern Menu TampilkanData;
extern Menu mExit;
// extern Menu mUndo;
// extern Menu mRedo;

extern Menu *MenuPtr[MENUSIZE];

// extern Menu mLoadBackup;
// extern Menu mLocateData;
// extern Menu mSetupData;
// extern Menu *SetupMenuPtr[setupMenuSIZE];


void renderUIHeader(const char *text);
void renderMenu(Menu *__mnPTR[], int __menusize, int choice);
void menuCallback(Menu *__menu, Inventory **inventory);


