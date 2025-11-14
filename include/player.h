/* Guess 2/3 of the Average
 * 
 * @author  Ajuu Hieda
 * @modified 2025-11-15
 * @license MIT
 */

// player.h

#ifndef PLAYER_H
#define PLAYER_H
typedef struct Player {
    int type;
    int score;
    int guess;
    double differ;
} Player;

typedef enum PlayerType {
    HUMAN = 0,
    BAYES, 
    CHAOS,
    MULE,
    ANOLE
} PlayerType;

void init_players(Player* players, int human_num, int ai_num, int players_num);

int human_input(int round, int player);
int bayes_input(double avg);
int chaos_input(int score, int closest);
int mule_input(int fixed_target, double avg);
int mule_change_target(double target);
int anole_input(int closest, double avg);
#endif
