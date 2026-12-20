#pragma once 

// ANSI escape sequences formatting 
    #define ANSI_RESET      "\x1b[0m"
    #define ANSI_BOLD       "\x1b[1m"
    #define ANSI_DIM        "\x1b[2m"
    #define ANSI_ITALIC     "\x1b[3m"
    #define ANSI_UNDERLINE  "\x1b[4m"
    #define ANSI_BLINK      "\x1b[5m"
    #define ANSI_REVERSE    "\x1b[7m"
    #define ANSI_HIDDEN     "\x1b[8m"
    #define ANSI_STRIKE     "\x1b[9m"

// ANSI foreground 
    #define ANSI_FG_BLACK      "\x1b[30m"
    #define ANSI_FG_RED        "\x1b[31m"
    #define ANSI_FG_GREEN      "\x1b[32m"
    #define ANSI_FG_YELLOW     "\x1b[33m"
    #define ANSI_FG_BLUE       "\x1b[34m"
    #define ANSI_FG_MAGENTA    "\x1b[35m"
    #define ANSI_FG_CYAN       "\x1b[36m"
    #define ANSI_FG_WHITE      "\x1b[37m"
    #define ANSI_FG_DEFAULT    "\x1b[39m"

// ANSI background 
    #define ANSI_BG_BLACK   "\x1b[40m"
    #define ANSI_BG_RED     "\x1b[41m"
    #define ANSI_BG_GREEN   "\x1b[42m"
    #define ANSI_BG_YELLOW  "\x1b[43m"
    #define ANSI_BG_BLUE    "\x1b[44m"
    #define ANSI_BG_MAGENTA "\x1b[45m"
    #define ANSI_BG_CYAN    "\x1b[46m"
    #define ANSI_BG_WHITE   "\x1b[47m"
    #define ANSI_DEFAULT_BG "\x1b[49m"

// ANSI cursor control 
    #define ANSI_CLEAR_SCREEN  "\x1b[2J"
    #define ANSI_CLEAR_LINE    "\x1b[2K"
    #define ANSI_CURSOR_HOME   "\x1b[H"
    #define ANSI_CURSOR_HIDE   "\x1b[?25l"
    #define ANSI_CURSOR_SHOW   "\x1b[?25h"

// ANSI cursor movement 
    #define ANSI_CURSOR_UP(n)    "\x1b[" #n "A"
    #define ANSI_CURSOR_DOWN(n)  "\x1b[" #n "B"
    #define ANSI_CURSOR_RIGHT(n) "\x1b[" #n "C"
    #define ANSI_CURSOR_LEFT(n)  "\x1b[" #n "D"


// default char definitons 
    #define NEWLINE "\n"
