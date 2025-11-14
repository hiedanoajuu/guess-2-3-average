/* Guess 2/3 of the Average
 * 
 * @author  Ajuu Hieda
 * @modified 2025-11-15
 * @license MIT
 */

// game.h
#ifndef GAME_H
#define GAME_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdarg.h>

typedef struct GameState{
    int players_num;
    int human_num;
    int ai_num;
    
    // Game Condition
    int round;
    int alive;
    double target;
    int zero;
    int nash;

    // AI Condition
    double avg_last;
    double closest_last;
    double closest;
    double farthest;
    int fixed_target;
}GameState;

#include "log.h"
#include "utils.h"
#include "player.h"

GameState init_game();
void init_round(GameState* game);
void show_guess(GameState* game, Player* players);
void refresh_score(GameState* game, Player* players);
void game_over(GameState* game, Player* players);
#endif
