#include "../lib/menu.h" 


// menu implementation
//
//
void renderBasicUI(){
    resprintfln(ANSI_BG_BLUE "%50s", "");
}

void foo(Menu *self, Inventory **inventory){
    resprintfln(NEWLINE ANSI_BG_YELLOW "Acimalaka");
    resprintfln(ANSI_FG_YELLOW "Press any key to continue");

    getchar();
}
size_t __getDataFromStr(Inventory *inventory, char *buffer){
    buffer[strcspn(buffer, "\r\n")] = '\0';
    size_t idx = getSizeNumFromStr(buffer);
    if (idx == NPOS)
        idx = searchItemByName(inventory, buffer);
    if (idx >= inventory->size)
        return NPOS;
    return idx;
}

size_t __getDataFromInput(Inventory *inventory, char *buffer){
    resprintfln(ANSI_FG_YELLOW "Enter the item's index OR the item's name: ");

    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\r\n")] = '\0';

    return __getDataFromStr(inventory, buffer);
}

void addData(Menu *self, Inventory **inventory){
    foo(self, inventory);
}

void changeData(Menu *self, Inventory **inventory){
    foo(self, inventory);
}

void removeData(Menu *self, Inventory **inventory){
    // try to remove item  
    char buffer[256];
    size_t idx = __getDataFromInput(*inventory, buffer); 
    if (idx >= (*inventory)->size){
        resprintfln(ANSI_FG_RED "No item of the name %s found", buffer);
        return;
    }

    resprintfln(ANSI_FG_YELLOW"Are you sure to delete the following item?");
    printItem(&(*inventory)->items[idx]);

    resprintfln(ANSI_BG_WHITE ANSI_FG_BLACK"[Y] Yes [N] No");
    int ch = getchar();
    while (ch != 'Y' && ch != 'N')
        ch = getchar();

    if (ch == 'Y'){
        removeItem((*inventory)->items, &(*inventory)->size, idx);
        (*inventory)->isSorted = false;
        resprintfln(ANSI_FG_GREEN"Removing item %zu successful", idx);
        resprintfln("Press any key to continue");
    }
    removeNLinesUp(1);
}

void showData(Menu *self, Inventory **inventory){
    if (!(*inventory)->isSorted)
        sortInventory(*inventory);

    printInventory(*inventory);
    resprintfln("..");
    resprintfln("Press 'X' to continue");

    int ch;
    while ((ch = getchar() != 'X') && (ch != EOF)){
        printf("\r");
    }

    removeNLinesUp(1);
}


void Exit(Menu  *self, Inventory **inventory){
    if (*inventory != NULL){
        freeInventory(*inventory);
        *inventory = NULL;
        // exitAlternateScreen();
    }
}

// void Undo(Menu *self, Inventory **inventory){foo(self, inventory);}
// void Redo(Menu *self, Inventory **inventory){foo(self, inventory);}

Menu mTambahData = {
    .menu_id    = id_TambahData,
    .menu_name  = "Tambah Data",
    .shortcut   = 'T',
    .on_click   = addData
};
Menu mUbahData =  {
    .menu_id = id_UbahData,
    .menu_name  = "Ubah Data",
    .shortcut   = 'U',
    .on_click   = changeData
}; 
Menu mHapusData = {
    .menu_id    = id_HapusData, 
    .menu_name  = "Hapus Data",
    .shortcut   = 'H',
    .on_click   = removeData
};  
Menu mTampilkanData = {
    .menu_id    = id_TampilkanData, 
    .menu_name  = "Tampilkan Data",
    .shortcut   = 'L',
    .on_click   = showData 
};
Menu mExit =  {
    .menu_id    = id_Exit, 
    .menu_name  = "Keluar",
    .shortcut   = 'K',
    .on_click   = Exit
};

// Menu mUndo = {
//     .menu_id    = id_undo,
//     .menu_name  = "Undo",
//     .shortcut   = 'Y',
//     .on_click   = Undo
// };
//
// Menu mRedo = {
//     .menu_id    = id_redo, 
//     .menu_name  = "Redo",
//     .shortcut   = 'Z',
//     .on_click   = Redo 
// };
//

Menu *MenuPtr[MENUSIZE] = {
    [id_TambahData] = &mTambahData, 
    [id_UbahData]   = &mUbahData, 
    [id_HapusData]  = &mHapusData,
    [id_TampilkanData] =&mTampilkanData, 
    [id_Exit]          =&mExit 
    // [id_undo]          =&mUndo,
    // [id_redo]          =&mRedo
};

void renderUIHeader(const char *text) {
    resprintfln(ANSI_BG_BLUE "%-100s", text);
    resprintfln(ANSI_BG_BLACK "%100s", "");
    resprintfln(ANSI_BG_BLUE "%100s", "");

    // fflush(stdout);
}

void renderMenu(Menu *__mnPTR[], int __menusize, int choice){
    for (int i = 0; i < __menusize; i++){
        if (i == choice){
            resprintfln(ANSI_BG_WHITE ANSI_FG_BLACK ANSI_BOLD "[%c] %s", __mnPTR[i]->shortcut, __mnPTR[i]->menu_name);
        }
        else {
            resprintf(ANSI_FG_BLUE "[%c] ", __mnPTR[i]->shortcut);
            resprintfln(ANSI_RESET "%s", __mnPTR[i]->menu_name);
        }
        // fflush(stdout);
    }
}

void menuCallback(Menu *__menu, Inventory **inventory){
    __menu ->on_click(__menu, inventory);
}


