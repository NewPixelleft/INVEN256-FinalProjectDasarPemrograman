#include <stdio.h>

enum direction {
    up, down, left, right, enter, none, direction_SIZE
};

char *TXT[direction_SIZE] = {
    [up] = "UP",
    [down] = "DOWN",
    [left] = "LEFT",
    [right] = "RIGHT",
    [enter] = "ENTER",
    [none] = "NO INPUT"
};

direction get_input_directionn(){
    int ch = getchar();
    
}

int main(void){
     
}
