/* Guess 2/3 of the Average
 * 
 * @author  Ajuu Hieda
 * @modified 2025-11-15
 * @license MIT
 */

// game.c

#include "game.h"

GameState init_game(){
    GameState game;

    srand(time(NULL));

    printf("Guess 2/3 of the Average By Ajuu Hieda\n\n");
    printf("Rules:\n");
    printf("The target number is 2/3 of the average of all guesses.\n");
    printf("The player whose guess is CLOSEST to the target gains +1 point;\n");
    printf("The player whose guess is FARTHEST from the target gets -1 point (-2 when score >= 4);\n\n");

    printf("Please enter the number of human players: ");
    scanf("%d", &game.human_num);

    printf("Please enter the number of AI players: ");
    scanf("%d", &game.ai_num);

    clear_input_buffer();
    clear_screen();

    game.players_num = game.human_num + game.ai_num;   
    
    // Condition Init
    game.round = 0;
    game.alive = game.players_num;
    game.avg_last = randint(20, 40);
    game.closest_last = randint(20, 40);
    game.fixed_target = randint(0, 4) * 25;

    return game;
}

void init_round(GameState* game){
        write_log("\n--- Round %d ---\n", game -> round);

        game -> target = 0;
        game -> closest = 100;
        game -> farthest = 0;
        game -> zero = 0;
        game -> nash = 0;
}
void show_guess(GameState* game, Player* players){
    printf("Round %d\n", game -> round);
    printf("Target: %.2f\n\n", game -> target);
    for(int player = 0; player < game -> players_num; player++){
            if(players[player].score > 0){
                printf("Player %d: %d\n", player, players[player].guess);
                players[player].differ = absu(players[player].guess-game -> target);

                if(players[player].differ < game -> closest){
                    game -> closest = players[player].differ; 
                    game -> closest_last = players[player].guess;
                }                
                if(players[player].differ > game -> farthest){
                    game -> farthest = players[player].differ;
                }
            }
    }
    write_log("Avg: %.2f, Target: %.2f, Closest: %.2f\n\n", game -> avg_last, game -> target, game -> closest_last);
}

void refresh_score(GameState* game, Player* players){
        printf("\nScore:\n");

        for(int player = 0; player < game -> players_num; player++){
            if(players[player].score > 0){
                if(players[player].differ == game -> closest){
                    players[player].score ++;
                }
                if(players[player].differ == game -> farthest){
                    if(players[player].score >= 4){
                        players[player].score -= 2;
                    }else{
                        players[player].score --;
                    }
                }
                if(players[player].score <= 0){
                    game -> alive -= 1;
                }
                printf("Player %d: %d\n", player, players[player].score);
                write_log("Player %d (%d): guess=%d, score=%d\n", player, players[player].type, players[player].guess, players[player].score);
            }
        }
        
        printf("\nAlive: %d / %d\n", game -> alive, game -> players_num); 
        write_log("Alive: %d / %d\n\n\n", game -> alive, game -> players_num);

        game -> round += 1;
}

void game_over(GameState* game, Player* players){
    printf("GAME OVER !\n\n");
    write_log("\n---Game Over !---\n");
    
    int max = 0;
    char* type_name; 
    
    for(int player = 0; player < game -> players_num; player++){
        switch(players[player].type){
            case HUMAN: type_name = "HUMAN"; break;
            case BAYES: type_name = "BAYES"; break;
            case CHAOS: type_name = "CHAOS"; break;
            case MULE: type_name = "MULE"; break;
            case ANOLE: type_name = "ANOLE"; break;
        default: type_name = "UNDEF";
        }
        
        // Final Scores
        printf("Player %d (%s): %d    ", player, type_name, players[player].score);
        write_log("Player %d (%s): score=%d\n", player, type_name, players[player].score);

        if(players[player].score > max){
            max = players[player].score;
        }
        if(players[player].score > 0){
            printf("ALIVE");
        }
        printf("\n");
    }
    
    // Winner
    printf("\nWINNER:");
    write_log("\nWINNER:");
    for(int player = 0; player < game -> players_num; player++){
        if(players[player].score == max){
            printf(" %d", player);
            write_log(" %d", player);
        }
    }
    
    printf("\n");
    write_log(" \n");
    close_log();
}

