#include "../lib/inven_io.h"
#include "../lib/menu.h"
// #include "../lib/ansi_chars.h"
//

// #include <windows.h>
//
// void enable_ansi(){
//     HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
//
//     DWORD dwMode = 0;
//     GetConsoleMode(hOut, &dwMode);
//
//     dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
//
//     SetConsoleMode(hOut, dwMode);
// }
//

const char *datafile = "data/maindata.txt";

void handleBackup(){
    FILE *__dat = fopen(datafile, "rb");
    createBackup(__dat); 
}

int main(void){
    handleBackup();
    FILE *beginInFile = fopen(datafile, "r");
    if (beginInFile == NULL){
        resprintfln(ANSI_BOLD ANSI_FG_RED "ERROR: Failed to open data/maindata.txt");
        getchar();
        return 1;
    }

    Inventory *mainInventory = readInventory(beginInFile);
    if (mainInventory == NULL){
        resprintfln(ANSI_BOLD ANSI_FG_RED "ERROR: Failed to setup the main inventory storage!");
        getchar();
        return 2;
    }
    resprintfln(ANSI_FG_GREEN ANSI_BOLD "Succesfully loaded %zu items\n", mainInventory->size);
    resprintfln("Press any key to continue");

    getchar();

    fclose(beginInFile);

    //enable_ansi();

    int chosenInput = MENUSIZE-1;
    //
    // enterAlternateScreen();
    clearTerminal();
    //
    // renderUIHeader(invenTitle);

    int n = MENUSIZE - 1;
    while(true){
        // render ui
        // resprintf(NEWLINE);
        renderUIHeader(invenTitle);
        renderMenu(MenuPtr, MENUSIZE, chosenInput); 
        resprintf(NEWLINE NEWLINE);
        //clearForInput();
        //
        fflush(stdout);

        int ch = get_char_input();
        if (ch == arrow_down && chosenInput < n){
            chosenInput++;
        } else if (ch == arrow_up && chosenInput > 0) {
            chosenInput--;
        }
        else if (ch == enter){
            menuCallback(MenuPtr[chosenInput], &mainInventory);
            if (mainInventory == NULL){
                return 0;
            }
        }
        clearTerminal();
        // fflush(stdout);
        // if (chosenInput != ) 
        // removeBelowN(4); 
    }
}
