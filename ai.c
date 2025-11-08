/* Guess 2/3 of the Average (AI Edition)
 * 
 * @author  Ajuu Hieda
 * @modified 2025-11-08
 * @license MIT
 */

#include<stdio.h>
#include<stdlib.h>
#include <time.h>

void clear_input_buffer(){
    int c;
    while ((c = getchar()) != '\n' && c!= EOF);
}

void clear_screen(){
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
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

// AI
int ai_bayes(double avg, int round){
    if(round == 0){
        return 33;
    }
    else{
        int n = randint(0,5);
        for(int i = 0; i < n; i++){
            avg *= 0.65;
        }
        int re = avg;
        return re;
    }
}


int main(){
    int players_num;
    int human_num;
    int ai_num;
    
    srand(time(NULL));

    printf("Guess 2/3 of the Average\n\n");
    printf("Rules:\n");
    printf("The target number is 2/3 of the average of all guesses.\n");
    printf("The player whose guess is CLOSEST to the target gains +1 point;\n");
    printf("The player whose guess is FARTHEST from the target gets -1 point;\n\n");
    printf("Please enter the number of human players: ");
    scanf("%d", &human_num);
    printf("Please enter the number of AI players: ");
    scanf("%d", &ai_num);
    clear_input_buffer();

    players_num = human_num + ai_num;

    if(players_num < 3){
        ai_num += (3 - players_num);
        players_num = 3;
    }

    int players_type[players_num]; // 0:Human; 1: Bayes; 2: Chaos; 3: Mule; 4: Imitator
    
    for(int i = 0; i < human_num; i++){
        players_type[i] = 0;
    }

    for(int i = human_num; i < players_num; i++){
        players_type[i] = randint(1,4);
    }
    
    int round = 0;
    int in;
    int active = players_num;
    double target;
    double avg_last;
    double closest;
    double closest_last = 33;
    double farthest;

    int fixed_target = randint(0,4) * 25;

    int players_in[players_num];
    double differ[players_num];
    int score[players_num];
    
    int zero;

    // Init score
    clear_screen();
    printf("Init Score: \n");
    for(int player = 0; player < players_num; player++){
        score[player] = 5;
        printf("Player %d: %d\n", player, 5);
    }
    
    getchar();

    while(active > 2 && zero != active){
        target = 0;
        closest = 100;
        farthest = 0;
        zero = 0;

        // Get player input
        for(int player = 0; player < players_num; player++){
            if(score[player] > 0){
                switch(players_type[player]){
                    case 0:
                        // Human
                        clear_screen();
                        printf("Round %d, Player %d\n", round, player);
                        printf("Please enter a number in [0,100]: ");
                        scanf("%d", &in);
                        clear_input_buffer();

                        if(in > 100){
                            in = 100;
                        }
                        if(in < 0){
                            in = 0;
                        }
                    break;

                    case 1:
                        // Bayes
                        in = ai_bayes(avg_last, round);
                    break;

                    case 2:
                        // Chaos
                        in = randint(0, 100);
                    break;

                    case 3:
                        // Fixed
                        in = fixed_target;
                    break;

                    case 4:
                        // Imitator
                        in = closest_last;
                    break;
                }

                players_in[player] = in;
                target += in;
                if(in == 0){
                    zero += 1;
                }
            }
        }
        clear_screen();

        // Calculate target
        target /= players_num;
        avg_last = target;
        target = target / 3 * 2;
         
        printf("Round %d\n", round);
        printf("Target: %.2f\n\n", target);
        for(int player = 0; player < players_num; player++){
            if(score[player] > 0){
                printf("Player %d: %d\n", player, players_in[player]);
                differ[player] = absu(players_in[player]-target);

                if(differ[player] < closest){
                    closest = differ[player];       
                }
                if(differ[player] > farthest){
                    farthest = differ[player];
                }
            }
        }

        
        // Refresh the score
        printf("\nScore:\n");
        for(int player = 0; player < players_num; player++){
            if(score[player] > 0){
                if(differ[player] == closest){
                    score[player] += 1;
                    closest_last = players_in[player];
                }
                if(differ[player] == farthest){
                    score[player] -= 1;
                }
                if(score[player] <= 0){
                    active -= 1;
                }
                printf("Player %d: %d\n", player, score[player]);
            }
        }
        
        printf("\nActive: %d\n", active); 
        round += 1;
        
        getchar();
        clear_screen();
    }

    printf("GAME OVER !\n\n");

    for(int player = 0; player < players_num; player++){
        printf("Player %d: %d    ", player, players_type[player]);
        if(score[player] > 0){
            printf("WIN!");
        }
        printf("\n");
    }
    return 0;
}
