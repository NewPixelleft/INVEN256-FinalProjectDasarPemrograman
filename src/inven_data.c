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

int getFileIndicator(char buffer[]){
    for (int i = GROUPINIT; i < endofFileIndicator; i++){
        if (strequal(buffer, strFileIndicator[i]))
            return i;
    }
    return -1;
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
    while (i1 < n1 && i2 < n2) {
        if (__itemCmpName(&_t1[i1], &_t2[i2])){
            __items[l + i1 + i2] = _t1[i1++];
        } 
        else {
            __items[l + i1 + i2] = _t2[i2++];
        }
    }

    while (i1 < n1) {
        __items[l + i1 + i2] =_t1[i1++];
    }
    while (i2 < n2) {
        __items[l + i1 + i2] =_t2[i2++];
    }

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
}

bool isValidItem(Item *item){
    if (item->type > elektronik || item->type <semen)
        return false; 
    return item->name[0] != '\0';
}

// here is the idea 
// we hold like 1024 ITEM buffer 
// and if that buffer ever gets like overinserted, we flush the buffer content
// into the Inventory.items; Then we repeat the cycle
Inventory *readInventory(FILE *file){
    if (file == NULL) return NULL;
    // file should begin with a 

    Inventory *inventoryResult = (Inventory*)calloc(1, sizeof(Inventory));
    inventoryResult->size = 0;

    int currentType = -1; // assume it's none 

    Item itemBuffer[1024];
    char linebuf[1024];
    char strbuf[1024];

    bool lastItemValid = false;
    while (fgets(linebuf, sizeof(linebuf), file) != NULL){
        linebuf[strcspn(linebuf, "\r\n")] = '\0';
        sscanf(linebuf, "%s", strbuf);
        
    }
}
