#include "../lib/inven_data.h" 

const char *strFileIndicator[]= {
    [GROUPINIT] = "GROUP",
    [GROUPEND] = "ENDGROUP",
    [ITEMINIT] = "ITEM",
    [ITEMEND] = "ENDITEM",
    [ITEMNAME] = "NAME",
    [ITEMDESC] = "DESC",
    [ITEMPRICE] = "PRICE"
};

const Item ITEM_BLANK = {
    .type = 0,
    .name = {0},
    .desc = {0},
    .price = 0
};

const char *typeName[] = {
    [semen] = "Semen",
    [cat] = "Cat",
    [keramik] = "Keramik",
    [sanitasi] = "Sanitasi",
    [elektronik] = "Elektronik"
};

int getFileIndicator(char buffer[]){
    for (int i = GROUPINIT; i < endofFileIndicator; i++){
        if (strequal(buffer, strFileIndicator[i]))
            return i;
    }
    return -1;
}

int isSameItemName(Item *a, Item *b){
    if (strequal(a->name, b->name))
        return 1;
    return 0;
}

bool __itemCmpName(Item *first, Item *second){
    if (first->type != second->type){
        return first->type < second->type;
    }
    int __tmp = strcmp(first->name, second->name);
    return __tmp <= 0;
}

void __merge(Item *__items, int l, int mid, int r){

    int n1 = mid - l + 1;
    int n2 = r - mid; 

    Item *_t1 = (Item*)malloc(n1 * sizeof(Item));
    Item *_t2 = (Item*)malloc(n2 * sizeof(Item));

    for (int i = 0; i < n1; i++) _t1[i] = __items[l + i];
    for (int i = 0; i < n2; i++) _t2[i] = __items[mid + i + 1];

    int i1 = 0, i2 = 0;
    // while (i1 < n1 && i2 < n2) {
    //     if (__itemCmpName(&_t1[i1], &_t2[i2])){
    //         __items[l + i1 + i2] = _t1[i1++];
    //     } 
    //     else {
    //         __items[l + i1 + i2] = _t2[i2++];
    //     }
    // }
    //
    // while (i1 < n1) {
    //     __items[l + i1 + i2] =_t1[i1++];
    // }
    // while (i2 < n2) {
    //     __items[l + i1 + i2] =_t2[i2++];
    // }


    while (i1 < n1 && i2 < n2) {
        int k = l + i1 + i2;
        if (__itemCmpName(&_t1[i1], &_t2[i2])) {
            __items[k] = _t1[i1];
            i1++;
        } else {
            __items[k] = _t2[i2];
            i2++;
        }
    }
    while (i1 < n1) { __items[l + i1 + i2] = _t1[i1]; i1++; }
    while (i2 < n2) { __items[l + i1 + i2] = _t2[i2]; i2++; }  
    free(_t1);
    free(_t2);
}

void __mergeSort(Item *__items, int l, int r){
    if (l >= r) return;
    int mid = l + (r - l) / 2;
    __mergeSort(__items, l, mid);
    __mergeSort(__items, mid + 1, r);

    __merge(__items, l, mid, r);
}

void sortInventory(Inventory *inventory){
    if (inventory->size <= 1){
        return;
    }
    __mergeSort(inventory->items, 0, inventory->size -1);
    inventory->isSorted = true;
}

bool isValidItem(Item *item){
    if (item->type > elektronik || item->type <semen)
        return false; 
    return item->name[0] != '\0';
}

void __writeItem(const Item *item, FILE *file){
    fprintf(file, "\nITEM\n");

    fprintf(file, "\tNAME\t%s\n", item->name);
    fprintf(file, "\tDESC\t%s\n", item->desc);
    fprintf(file, "\tPRICE\t%.2f\n", item->price); 

    fprintf(file, "ENDITEM\n");
}

int writeInventory (Inventory *inventory, FILE *file){
    if (file == NULL) return -1;

    // foreach elements in inventory 
    if (inventory->size == 0)
        return -1;
    if (inventory->isSorted == false)
        sortInventory(inventory);
    int groupcode = -1;
    for (size_t i = 0; i < inventory->size; i++){
        int currentGroup = inventory->items[i].type;
        if (currentGroup != groupcode){
            if (i != 0)
                fprintf(file, "\nENDGROUP\n");
            fprintf(file, "\nGROUP %d\n", currentGroup);
            groupcode = currentGroup;
        }
        __writeItem(&inventory->items[i], file);
    }
    fprintf(file, "\nENDGROUP");
    return 1;
}

Item *__ItemRealloc(Item *__ItemBefore, size_t newSize){
    return (Item*) realloc(__ItemBefore, newSize * sizeof(Item));
}

int __reallocInventory(Inventory *inventory){
    Item *tmp = __ItemRealloc(inventory->items, inventory->actualSize + CHUNK); 
    if (tmp == NULL){
        return -1;
    }
    else {
        inventory->items = tmp;
        inventory->actualSize += CHUNK;
        return 1;
    }
}

void removeItem(Item *items, size_t *size, int index){
    checknull_void(items);
    checknull_void(size);
    if (index < 0 || (size_t)index >= *size)
        return;
    for (size_t i = index; i < *size - 1; i++){
        items[i] = items[i + 1];
    }
    items[*size - 1] = ITEM_BLANK; 
    (*size) --;
}

void fillEmptyInventory(Item *items, size_t size){
    for (size_t i = 0; i < size; i++)
        items[i] = ITEM_BLANK;
}

int addItem(Inventory *inventory, Item item){
    if (inventory->size == inventory->actualSize){
        int __st = __reallocInventory(inventory);
        if (__st != 1)
            return -1;
    }
    inventory->items[inventory->size++] = item;
    return 1;
}

void addRemaining(char *dest, size_t capacity, const char *src){
    while (isspace((unsigned char)*src))
        src++;

    size_t len = strlen(dest);

    if (len >= capacity - 1)
        return;

    strncat(dest, src, capacity - len - 1);
}

Item parseItemFromFile(FILE *file){
    Item retval = ITEM_BLANK; 

    char buffer[1024];
    char indicator[128];
    int offset;

    while (fgets(buffer, sizeof(buffer), file) != NULL){
        buffer[strcspn(buffer, "\n\r")] = '\0';
        offset = 0;

        if (sscanf(buffer, " %127s%n", indicator, &offset) != 1)
            continue;

        if (strequal(indicator, strFileIndicator[ITEMNAME])){
            retval.name[0] = '\0';
            addRemaining(retval.name, sizeof(retval.name), buffer + offset);
        }
        else if (strequal(indicator, strFileIndicator[ITEMDESC])){
            retval.desc[0] = '\0';
            addRemaining(retval.desc, sizeof(retval.desc), buffer + offset);
        }
        else if (strequal(indicator, strFileIndicator[ITEMPRICE])){
            sscanf(buffer + offset, "%f", &retval.price);
        }
        else if (strequal(indicator, strFileIndicator[ITEMEND])){
            break;
        }
        else {
            break;
        }
    }

    return retval;
}

// here is the idea 
// we hold like CHUNK ITEM buffer 
// and if that buffer ever gets like overinserted, we flush the buffer content
// into the Inventory.items; Then we repeat the cycle
// nah we just do direct into the memory lol 


Inventory *readInventory(FILE *file){
    if (file == NULL) return NULL;

    Inventory *inventoryResult = (Inventory*) calloc(1, sizeof(Inventory));
    if (inventoryResult == NULL) return NULL;

    inventoryResult->size = 0;
    inventoryResult->actualSize = CHUNK;

    inventoryResult->items = (Item*)calloc(CHUNK, sizeof(Item));
    if (inventoryResult->items == NULL){
        free(inventoryResult);
        return NULL;
    }

    int currentType = -1;

    char linebuf[1024];
    char strbuf[1024];

    while (fgets(linebuf, sizeof(linebuf), file) != NULL){
        linebuf[strcspn(linebuf, "\r\n")] = '\0';

        if (sscanf(linebuf, "%1023s", strbuf) != 1)
            continue;

        if (strequal(strbuf, strFileIndicator[GROUPINIT])){
            sscanf(linebuf, "%*s %d", &currentType);
        }

        else if (strequal(strbuf, strFileIndicator[GROUPEND])){
            currentType = -1;
        }

        else if (strequal(strbuf, strFileIndicator[ITEMINIT])){
            Item temp = parseItemFromFile(file);

            if (currentType == -1)
                continue;

            temp.type = currentType;

            if (inventoryResult->size == inventoryResult->actualSize){
                if (__reallocInventory(inventoryResult) != 1){
                    free(inventoryResult->items);
                    free(inventoryResult);
                    return NULL;
                }
            }

            inventoryResult->items[inventoryResult->size++] = temp;
        }
    }

    return inventoryResult;
}

void printFormattedCurrency(float value){
    char buffer[128]; // this is sad because how weak rupiah today is 
    snprintf(buffer, sizeof(buffer), "%.0f", value);
    size_t len = strlen(buffer);

    resprintf("Rp");
    for (size_t i = 0; i < len; i++){
        char tmp = buffer[i];
        if ((len-i) % 3 == 0 && i != 0) resprintf(".");
        resprintf("%c", tmp);
    }
    resprintfln(",%.0f", (value - floor(value)) * 100);
}

void printItem(Item *item){
    resprintfln(ANSI_BOLD   "[+] %s", item->name);
    resprintfln(ANSI_ITALIC "    %s", typeName[max(item->type, 0)]);
    resprintfln(            "    %s", item->desc);
    resprintf(              "    ");
        printFormattedCurrency(item->price);
    resprintfln("");
}

size_t searchItemByName(Inventory *inventory, const char *str){
    checknull_return(inventory, NPOS);
    checknull_return(str, NPOS);

    Item *itm = inventory->items;
    for (size_t i = 0; i < inventory->size; i++){

        // if item's name contains the typed name, we show it
        if (strstr(itm[i].name, str) != NULL){
            return i;
        }
    }
    return NPOS;
}

void printInventory(Inventory *inventory){
    if (inventory->size == 0) 
        return; 
    
    for (size_t i = 0; i < inventory->size; i++){
        resprintfln(ANSI_BOLD "%zu", i);
        printItem(&inventory->items[i]);
    }
}

void freeInventory(Inventory *inventory){
    if (inventory == NULL) 
        return;
    if (inventory->items != NULL)
        free(inventory->items);
    free(inventory);
}



static int __getCurrentTime(char *timestamp, size_t capacity) {
    time_t now = time(NULL);
    struct tm *local = localtime(&now);

    if (local == NULL) {
        timestamp[0] = '\0';
        return 0;
    }

    if (strftime(timestamp, capacity,
                 "%Y%m%d_%H%M%S", local) == 0) {
        timestamp[0] = '\0';
        return 0;
    }

    return 1;
}

static int __copyFileContent(FILE *in, FILE *out) {
    if (in == NULL || out == NULL)
        return 0;

    char buffer[4096];
    size_t bytesRead;

    while ((bytesRead = fread(buffer, 1, sizeof(buffer), in)) > 0) {
        if (fwrite(buffer, 1, bytesRead, out) != bytesRead)
            return 0;
    }

    return !ferror(in) && !ferror(out);
}

void createBackup(FILE *f) {
    if (f == NULL)
        return;

    char timestamp[32] = {0};

    if (!__getCurrentTime(timestamp, sizeof(timestamp)))
        return;

    char path[512];
    int written = snprintf(
        path, sizeof(path),
        "./data/BACKUP_%s.txt", timestamp
    );

    if (written < 0 || (size_t)written >= sizeof(path))
        return;

    long originalPos = ftell(f);
    if (originalPos == -1L ||
        fseek(f, 0, SEEK_SET) != 0)
        return;

    FILE *backup = fopen(path, "wb");

    if (backup == NULL) {
        fseek(f, originalPos, SEEK_SET);
        return;
    }

    int success = __copyFileContent(f, backup);

    if (fclose(backup) != 0)
        success = 0;

    clearerr(f);

    if (fseek(f, originalPos, SEEK_SET) != 0)
        success = 0;

    if (!success) {
        remove(path);
        resprintfln(ANSI_FG_RED "Backup Creation Failed!");
        return;
    }

    resprintfln(
        ANSI_FG_GREEN "Backup created %s", path
    );
}
