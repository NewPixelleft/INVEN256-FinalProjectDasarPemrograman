#pragma once 
// inven_io.h
// WINDOWS IMPLEMENTATION ONLY
//
    #include <conio.h> // -> only for windows
    #include <stdarg.h>
    #include <stdio.h>
    #include <stdlib.h>
    #include <ctype.h>  
    #include <string.h>
    #include "ansi_chars.h" 

// for ANSI escape sequences inputs only
    #define ARROW_UP    72
    #define ARROW_DOWN  80
    #define ARROW_LEFT  75 
    #define ARROW_RIGHT 77

    #define ENTER       13  // enter key
    #define UNDO        117 // lowercase 'u'
    #define REDO        85  // uppercase 'U' aka SHIFT U
    
    #define WITHFLUSH 1 
    #define NOFLUSH 0

#define NPOS SIZE_MAX

enum charInput {
    arrow_up,
    arrow_down,
    arrow_left,
    arrow_right,
    
    enter,
    // undo,
    // redo,

    none,
    inputCOUNT
}; // enum charInput 

// menu struct 

int isNum(int ch);
int get_char_input(void);
void resprintf(const char *fmt, ...);
void resprintfln(const char *fmt, ...);
void clearForInput(void);
void clearTerminal(void);

void enterAlternateScreen(void);
void exitAlternateScreen(void);

void moveCursorTo(int line, int col, int __flushstatus);
void moveCursorUp(int n, int __flushstatus);
void removeContentBelow(int __flushstatus);
void removeNLinesUp(int n);
void removeBelowN(int n);
// void clearTerminal()

size_t getSizeNumFromStr(const char *str);
