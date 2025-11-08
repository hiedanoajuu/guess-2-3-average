/* Guess 2/3 of the Average
 * 
 * @author  Ajuu Hieda
 * @modified 2025-11-08
 * @license MIT
 */

#include<stdio.h>
#include<stdlib.h>

void clear_input_buffer(){
    int c;
    while ((c = getchar()) != '\n'&& c != EOF);
}

void clear_screen(){
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

double absu(double a){
    if(a < 0){
        return -a;
    }else{
        return a;
    }
}

int main(){
    int players_num;
    
    printf("Guess 2/3 of the Average\n\n");
    printf("Rules:\n");
    printf("The target number is 2/3 of the average of all guesses.\n");
    printf("The player whose guess is CLOSEST to the target gains +1 point;\n");
    printf("The player whose guess is FARTHEST from the target gets -1 point;\n\n");
    printf("Please enter the number of players(3 at least): ");
    scanf("%d", &players_num);

    if(players_num < 3){
        players_num = 3;
    }

    int round = 0;
    int in;
    int active = players_num;
    double target;
    double closest;
    double farthest;

    double players_in[players_num];
    int score[players_num];
    
    // Init score
    clear_screen();
    printf("Init Score: \n");
    for(int player = 0; player < players_num; player++){
        score[player] = 5;
        printf("Player %d: %d\n", player, 5);
    }
    clear_input_buffer();
    getchar();

    while(active > 2){
        target = 0;
        closest = 100;
        farthest = 0;
        
        // Get player input
        for(int player = 0; player < players_num; player++){
            if(score[player] > 0){
                clear_screen();
                printf("Round %d, Player %d\n", round, player);
                printf("Please enter a number in [0,100]: ");
                scanf("%d", &in);
                if(in > 100){
                    in = 100;
                }
                if(in < 0){
                    in = 0;
                }
                players_in[player] = in;
                target += in;
            }
        }
        clear_screen();

        // Calculate target
        target /= players_num;
        target = target / 3 * 2;
         
        printf("Round %d\n", round);
        printf("Target: %.2f\n\n", target);
        for(int player = 0; player < players_num; player++){
            if(score[player] > 0){
                printf("Player %d: %.0f\n", player, players_in[player]);
                players_in[player] = absu(players_in[player]-target);

                if(players_in[player] < closest){
                    closest = players_in[player];       
                }
                if(players_in[player] > farthest){
                    farthest = players_in[player];
                }
            }
        }
        
        // Refresh the score
        printf("\nScore:\n");
        for(int player = 0; player < players_num; player++){
            if(score[player] > 0){
                if(players_in[player] == closest){
                    score[player] += 1;
                }
                if(players_in[player] == farthest){
                    score[player] -= 1;
                }
                if(score[player] <= 0){
                    active -= 1;
                }
                printf("Player %d: %d\n", player, score[player]);
            }
        }
        printf("\nActive: %d\n", active);
        clear_input_buffer();
        getchar();
        round += 1;
        clear_screen();
    }
    printf("Game Over !\n");
    printf("The WINNERS are:");
    for(int player = 0; player < players_num; player++){
        if(score[player] > 0){
            printf(" %d", player);
        }
    }
    printf("\n");
    return 0;
}
