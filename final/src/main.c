/* Guess 2/3 of the Average (AI Edition)
 * 
 * @author  Ajuu Hieda
 * @modified 2025-11-08
 * @license MIT
 */

#include "game.h"

int main(){
    GameState game = init_game();
    
    Player players[game.players_num];
    
    init_players(players, game.human_num, game.ai_num, game.players_num);
    getchar();

    while(game.alive > 2 && !game.nash){
        init_round(&game);
        // Get player input
        for(int player = 0; player < game.players_num; player++){
            if(players[player].score > 0){
                switch(players[player].type){
                    case HUMAN:
                        players[player].guess = human_input(game.round, player);
                    break;

                    case BAYES:
                        players[player].guess = bayes_input(game.avg_last);
                    break;

                    case CHAOS:
                        players[player].guess = chaos_input(players[player].score, game.closest_last);
                    break;

                    case MULE:
                        players[player].guess = mule_input(game.fixed_target, game.avg_last);
                    break;

                    case ANOLE:
                        players[player].guess = anole_input(game.closest_last, game.avg_last);
                    break;
                }
                
                // Edge check
                if(players[player].guess < 0){
                    players[player].guess = 0;
                }
                if(players[player].guess > 100){
                    players[player].guess = 100;
                }
                if(!players[player].guess){
                    game.zero ++;
                }
                game.target += players[player].guess;
            }
        } 
        clear_screen();
        
        game.nash = (game.alive == game.zero);

        calc_target(&game);
        game.fixed_target = mule_change_target(game.target);
       
        show_guess(&game, players);
        
        refresh_score(&game, players);
        getchar();
        clear_screen();
    }
    
    game_over(&game, players);
    getchar();
    
    return 0;
}
