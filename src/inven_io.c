#include "../lib/inven_io.h"

#define CHECKFLUSH if (__flushstatus == WITHFLUSH) fflush(stdout)

// inven_io.c

int isNum(int ch){
    return (ch <= '9') && (ch >= '0');
}

int get_char_input(void){
    int ch = getch();

    if (ch == 0 || ch == 224)
        ch = getch();


    int returnValue;
    switch (ch){
        case ARROW_UP:      returnValue = arrow_up; break; 
        case ARROW_DOWN:    returnValue = arrow_down; break; 
        case ARROW_LEFT:    returnValue = arrow_left; break; 
        case ARROW_RIGHT:   returnValue = arrow_right; break;

        case ENTER:         returnValue = enter; break;
        // case UNDO:          returnValue = undo; break; 
        // case REDO:          returnValue = redo; break;

        default: returnValue = none;
    }

    return returnValue;
}

void 
resprintf(const char *fmt, ...){
    va_list args;

    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);

    printf(ANSI_RESET);
}

void 
resprintfln(const char *fmt, ...){
    va_list args;

    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);

    printf(ANSI_RESET NEWLINE);
}

void clearForInput(void){
    int c;
    while ((c = getchar()) != '\n' && c != '\r' && c!=EOF);
}
//
// void clearTerminal(void){
//     printf("\033[2J\033[H");
//     fflush(stdout);
// }
//
void clearTerminal(void){
    printf("\033[3J\033[2J\033[H");
    fflush(stdout);
}

void enterAlternateScreen(void){
    printf("\033[?1049h");
    fflush(stdout);
}

void exitAlternateScreen(void){
    printf("\033[?1049l");
    //if (__flushstatus == WITHFLUSH) fflush(stdout);
}

void moveCursorTo(int line, int col, int __flushstatus){
    printf("\033[%d;%dH", line, col);
    CHECKFLUSH;
}

void removeContentBelow(int __flushstatus){
    printf("\033[J");
    CHECKFLUSH; 
}

void moveCursorUp(int n, int __flushstatus){
    printf("\033[%dA", n);
    CHECKFLUSH;
}

void removeNLinesUp(int n){
    moveCursorUp(n, NOFLUSH);
    removeContentBelow(WITHFLUSH);
}

void removeBelowN(int n){
    moveCursorTo(n, 1, NOFLUSH);
    removeContentBelow(WITHFLUSH);
}

size_t getSizeNumFromStr(const char *str){
    if (str == NULL || strlen(str) <= 0)
        return NPOS;

    size_t retval = 0;
    for (size_t i = 0; i < strlen(str); i++){
        retval *= 10;
        if (i > 10 || !isNum(str[i])){
            return NPOS;
        }

        retval += str[i] - '0';
    } 
    return retval;
}
