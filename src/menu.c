#include "../lib/menu.h" 


// menu implementation
//
//
//
const char *invenTitle = "INVEN 256 Inventory Management System";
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

size_t __getDataFromInput(Inventory *inventory, char buffer[], size_t bufferSize){
    resprintfln(ANSI_FG_YELLOW "Enter the item's index OR the item's name: ");

    fgets(buffer, bufferSize, stdin);
    buffer[strcspn(buffer, "\r\n")] = '\0';

    return __getDataFromStr(inventory, buffer);
}
static int __readLine(const char *prompt, char *buffer, size_t capacity) {
    resprintf("%s", prompt);
    fflush(stdout);

    if (fgets(buffer, capacity, stdin) == NULL)
        return 0;

    size_t len = strlen(buffer);

    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[--len] = '\0';
    }
    else {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);

        resprintfln(ANSI_FG_RED "INPUT MUST NOT EXCEED THE CURRENT BUFFER CAPACITY");
        return 0;
    }

    return 1;
}

static int __readCategory(void) {
    char buffer[32];
    char *endptr;

    resprintfln(ANSI_BOLD "Choose category:");
    for (int i = 0; i <= elektronik; i++) {
        resprintfln("[%d] %s", i + 1, typeName[i]);
    }

    if (!__readLine("Kategori: ", buffer, sizeof(buffer)))
        return -1;

    errno = 0;
    long choice = strtol(buffer, &endptr, 10);

    while (isspace((unsigned char)*endptr))
        endptr++;

    if (errno || endptr == buffer || *endptr != '\0')
        return -1;

    if (choice < 1 || choice > elektronik + 1)
        return -1;

    return (int)choice - 1;
}

static int __readPrice(float *price) {
    char buffer[128];
    char *endptr;

    if (!__readLine("Harga (Rp): ", buffer, sizeof(buffer)))
        return 0;

    errno = 0;
    float value = strtof(buffer, &endptr);

    while (isspace((unsigned char)*endptr))
        endptr++;
    if (errno || endptr == buffer || *endptr != '\0')
        return 0;
    if (!isfinite(value) || value < 0)
        return 0;

    *price = value;
    return 1;
}
void addData(Menu *self, Inventory **inventory){
    // foo(self, inventory);
    (void)self;

    if (inventory == NULL || *inventory == NULL) {
        resprintfln(ANSI_FG_RED "Inventory tidak tersedia!");
        return;
    }

    Item newItem = {0};

    resprintfln(NEWLINE ANSI_BOLD ANSI_FG_YELLOW "Adding new data");
    newItem.type = __readCategory();

    if (newItem.type == -1) {
        resprintfln(ANSI_FG_RED "Invalid category!");
        return;
    }
    if (!__readLine("Item name  : ", newItem.name, sizeof(newItem.name))) {
        return;
    }
    if (!__readLine("Description: ", newItem.desc, sizeof(newItem.desc))) {
        return;
    }
    if (!__readPrice(&newItem.price)) {
        resprintfln(ANSI_FG_RED "Harga tidak valid!");
        return;
    }

    if (!isValidItem(&newItem)) {
        resprintfln(ANSI_FG_RED "Invalid data");
        return;
    }
    if (addItem(*inventory, newItem) != 1) {
        resprintfln(ANSI_FG_RED "Failed to allocate memory!");
        return;
    }

    sortInventory(*inventory);
    resprintfln(NEWLINE ANSI_FG_GREEN ANSI_BOLD "Item successfully added");
    printItem(&newItem);
    resprintfln(ANSI_FG_YELLOW "Press any key to continue");

    getchar();
}


static int __readEditField(const char *prompt, char *buffer, size_t capacity) {
    resprintf("%s", prompt);
    fflush(stdout);

    if (fgets(buffer, capacity, stdin) == NULL)
        return 0;

    size_t len = strlen(buffer);

    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[--len] = '\0';
    }
    else if (!feof(stdin)) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
        resprintfln(ANSI_FG_RED "Input too long!");
        return 0;
    }

    return 1;
}

void __editData(Item *__editingData) {
    if (__editingData == NULL)
        return;

    Item updated = *__editingData;
    char buffer[512];
    char *endptr;

    resprintfln(NEWLINE ANSI_BOLD "EDITING ITEM");

    resprintfln(ANSI_FG_YELLOW "Current Category: %s [%d]",
        typeName[updated.type],
        updated.type
    );

    resprintfln("Available categories:");

    for (int i = 0; i <= elektronik; i++)
        resprintfln("[%d] %s", i, typeName[i]);

    if (!__readEditField(
        "New Category (ENTER to keep): ",
        buffer, sizeof(buffer)
    ))
        return;

    if (buffer[0] != '\0') {
        long value = strtol(buffer, &endptr, 10);

        while (isspace((unsigned char)*endptr))
            endptr++;

        if (endptr == buffer || *endptr != '\0' ||
            value < semen || value > elektronik) {
            resprintfln(ANSI_FG_RED "Invalid category!");
            return;
        }

        updated.type = (int)value;
    }

    resprintfln(
        ANSI_FG_YELLOW "Current Name: %s",
        updated.name
    );

    if (!__readEditField(
        "New Name (ENTER to keep): ",
        buffer, sizeof(buffer)
    ))
        return;

    if (buffer[0] != '\0') {
        if (strlen(buffer) >= sizeof(updated.name)) {
            resprintfln(ANSI_FG_RED "Name too long!");
            return;
        }

        strcpy(updated.name, buffer);
    }

    // DESCRIPTION
    resprintfln(
        ANSI_FG_YELLOW "Current Description: %s",
        updated.desc
    );

    if (!__readEditField(
        "New Description (ENTER to keep): ",
        buffer, sizeof(buffer)
    ))
        return;

    if (buffer[0] != '\0') {
        if (strlen(buffer) >= sizeof(updated.desc)) {
            resprintfln(ANSI_FG_RED "Description too long!");
            return;
        }

        strcpy(updated.desc, buffer);
    }

    // PRICE
    resprintf(ANSI_FG_YELLOW "Current Price: ");
    printFormattedCurrency(updated.price);
    resprintfln("");

    if (!__readEditField(
        "New Price (ENTER to keep): ",
        buffer, sizeof(buffer)
    ))
        return;

    if (buffer[0] != '\0') {
        float value = strtof(buffer, &endptr);

        while (isspace((unsigned char)*endptr))
            endptr++;

        if (endptr == buffer || *endptr != '\0' ||
            !isfinite(value) || value < 0) {
            resprintfln(ANSI_FG_RED "Invalid price!");
            return;
        }

        updated.price = value;
    }

    // VALIDATION
    if (!isValidItem(&updated)) {
        resprintfln(ANSI_FG_RED "Invalid item data!");
        return;
    }

    // COMMIT
    *__editingData = updated;

    resprintfln(
        NEWLINE ANSI_FG_GREEN ANSI_BOLD
        "Item successfully updated!"
    );

    printItem(__editingData);

    resprintfln("Press ENTER to continue...");
    getchar();
}

void changeData(Menu *self, Inventory **inventory) {
    (void)self;

    if (inventory == NULL || *inventory == NULL ||
        (*inventory)->size == 0) {
        resprintfln(ANSI_FG_RED "The inventory is empty!");
        return;
    }

    char buffer[512];

    size_t sz = __getDataFromInput(*inventory, buffer, sizeof(buffer));

    if (sz == NPOS) {
        resprintfln(
            ANSI_FG_RED "No data of %s found",
            buffer
        );

        resprintfln(ANSI_FG_YELLOW "Press any key to continue");
        getchar();
        return;
    }

    Item *target = &(*inventory)->items[sz];

    Item original = *target;

    __editData(target);

    if (memcmp(&original, target, sizeof(Item)) != 0)
        (*inventory)->isSorted = false;
}

void removeData(Menu *self, Inventory **inventory){
    // try to remove item  
    char buffer[256];
    size_t idx = __getDataFromInput(*inventory, buffer, sizeof(buffer)); 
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
}

void showData(Menu *self, Inventory **inventory){
    if (!(*inventory)->isSorted){
        sortInventory(*inventory);
        (*inventory)->isSorted = true;
    }

    printInventory(*inventory);
    resprintfln("..");
    resprintfln("Press 'X' to continue");

    int ch;
    while ((ch = getchar() != 'X') && (ch != EOF)){
        printf("\r");
    }
}


void Exit(Menu  *self, Inventory **inventory){
    if (*inventory == NULL){
        resprintfln(ANSI_FG_RED "Failed to access inventory!");
        return;
    }
    if (!(*inventory)->isSorted){
        sortInventory(*inventory);
        (*inventory)->isSorted = true;
    }
    FILE *out = fopen("./data/maindata.txt", "w");
    if (!out){
        resprintfln(ANSI_FG_RED "Failed to write into inventory!");
        return;
    }
    writeInventory(*inventory, out);
    freeInventory(*inventory);
    *inventory = NULL;
        // exitAlternateScreen();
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
    clearTerminal();
    renderUIHeader(__menu->menu_name);

    __menu ->on_click(__menu, inventory);
    
    if (*inventory != NULL){
        getchar();
    }
}


