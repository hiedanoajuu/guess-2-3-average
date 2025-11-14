/* Guess 2/3 of the Average
 * 
 * @author  Ajuu Hieda
 * @modified 2025-11-15
 * @license MIT
 */

// player.c

#include "game.h"

void init_players(Player* players, int human_num, int ai_num, int players_num){

    if(players_num < 3){
        ai_num += (3 - players_num);
        players_num = 3;
    }

    printf("Init Score: \n");
    init_log(human_num, ai_num);
    
    for(int player = 0; player < human_num; player++){
        players[player].type = 0;
        players[player].score = 5;

        printf("Player %d: %d\n", player, 5);
        write_log("Player %d (%d): %d", player, players[player].type, players[player].score);
    }

    for(int player = human_num; player < players_num; player++){
        players[player].type = randint(1,4);
        players[player].score = 5;

        printf("Player %d: %d\n", player, 5);
        write_log("Player %d (%d): %d", player, players[player].type, players[player].score);

        write_log("\n");
    
    }
}

int human_input(int round, int player){
    int re;

    clear_screen();
    printf("Round %d, Player %d\n", round, player);
    printf("Please enter a number in [0,100]: ");
    scanf("%d", &re);
    clear_input_buffer();

    return re;
}

int bayes_input(double avg){ 
    int n = randint(1, 5);
    for(int i = 0; i < n; i++){
        avg = avg * 2 / 3;
    }
    return (int)avg;
}

int chaos_input(int score, int closest){
    if(score >= 10){
        // High
        return closest + randint(0, 20) - 10;
    }else if(score <= 2){
        // Low
        if(closest < 50){
            return randint(0, 10);
        }else{
            return randint(90, 100);
        }
    }else{
        // Moderate
        return closest + randint(0, 40) - 20;
    }
}

int mule_input(int fixed_target, double avg){
    int target;
    avg = avg * 2 / 3;
    if(avg < fixed_target){
        target = fixed_target + randint(0, 10);
    }else if(avg > fixed_target){
        target = fixed_target - randint(0, 10);
    }else{
        target = fixed_target;
    }
    
    return target;
}

int mule_change_target(double target){
    int target_differ = 100;
    int fixed_target;
    for(int i = 0; i < 5; i++){
        if(absu(target - i*25) < target_differ){
            fixed_target = i * 25;
            target_differ = absu(target - i*25); 
        }
    }
    return fixed_target;
}

int anole_input(int closest, double avg){
    avg = avg * 2 / 3;
    if(avg > closest){
        closest += randint(0, 5);
    }else if(avg < closest){
        closest -= randint(0, 5);
    }else{
        closest = closest + randint(0, 10) - 5;
    }

    return closest;
}

