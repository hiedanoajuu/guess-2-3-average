/* Guess 2/3 of the Average
 * 
 * @author  Ajuu Hieda
 * @modified 2025-11-15
 * @license MIT
 */

// utils.c
#include "game.h"

void clear_input_buffer(){
    int c;
    while ((c = getchar()) != '\n' && c!= EOF);
}

void clear_screen(){
    printf("\033[2J\033[1;1H");
}

int randint(int min, int max) {
    return rand() % (max - min + 1) + min;
}

double absu(double a){
    if(a < 0){
        return -a;
    }else{
        return a;
    }
}

void calc_target(GameState* game){
    game -> target /= game -> alive;
    game -> avg_last = game -> target;
    game -> target = game -> target * 2 / 3;
}
