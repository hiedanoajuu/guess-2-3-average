/* Guess 2/3 of the Average (AI Edition)
 * 
 * @author  Ajuu Hieda
 * @modified 2025-11-08
 * @license MIT
 */

#include<stdio.h>
#include<stdlib.h>
#include<time.h>

struct Player{
    int type; // 0:Human; 1: Bayes; 2: Chaos; 3: Mule; 4: Imitator
    int score;
    int guess;
    double differ;
};

enum PlayerType {
    HUMAN = 0,
    BAYES = 1, 
    CHAOS = 2,
    MULE = 3,
    ANOLE = 4
};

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

// Input functions for players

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

int chaos_input(){
    switch(randint(1, 3)){
        case 1:
            return randint(0, 100);
        break;

        default:
            return randint(20, 40);
        break;
    }
}

int mule_input(int fixed_target, double avg){
    int target;
    avg = avg * 2 / 3;
    if(avg > fixed_target){
        target = fixed_target + randint(0, 5);
    }else if(avg < fixed_target){
        target = fixed_target - randint(0, 5);
    }else{
        target = fixed_target;
    }
    
    return target;


}

int anole_input(int closest){
    return closest + randint(0,10) - 5;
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
    clear_screen();

    players_num = human_num + ai_num;
    
    if(players_num < 3){
        ai_num += (3 - players_num);
        players_num = 3;
    }


    // Init Players
    printf("Init Score: \n");
    struct Player players[players_num];    
    for(int player = 0; player < human_num; player++){
        players[player].type = 0;
        players[player].score = 5;
        printf("Player %d: %d\n", player, 5);
    }

    for(int player = human_num; player < players_num; player++){
        players[player].type = randint(1,4);
        players[player].score = 5;
        printf("Player %d: %d\n", player, 5);
    }
    
    // Game condition
    int round = 0;
    int active = players_num;
    double target;
    int guess_equal = 0;
    int guess_last;

    // AI condition
    double avg_last = randint(20, 40);
    double closest;
    double closest_last = randint(20, 40);
    double farthest;
    int fixed_target = randint(0,4) * 25;

    getchar();

    while(active > 2 && guess_equal == 0){
        target = 0;
        closest = 100;
        farthest = 0;
        guess_last = 101; //Triggered by 1st player

        // Get player input
        for(int player = 0; player < players_num; player++){
            if(players[player].score > 0){
                switch(players[player].type){
                    case HUMAN:
                        players[player].guess = human_input(round, player);
                    break;

                    case BAYES:
                        players[player].guess = bayes_input(avg_last);
                    break;

                    case CHAOS:
                        players[player].guess = chaos_input();
                    break;

                    case MULE:
                        players[player].guess = mule_input(fixed_target, avg_last);
                    break;

                    case ANOLE:
                        players[player].guess = anole_input(closest_last);
                    break;
                }
                
                // Edge check
                if(players[player].guess < 0){
                    players[player].guess = 0;
                }
                if(players[player].guess > 100){
                    players[player].guess = 100;
                }

                if(guess_last > 100){
                    guess_last = players[player].guess;
                }
                if(guess_last != players[player].guess){
                    guess_equal = 1;
                }

                printf("%d, %d\n", guess_last, players[player].guess);
                guess_last = players[player].guess;
                target += players[player].guess;
            }
        }
        
        // Guess Equal then finish
        guess_equal = !guess_equal;

        clear_screen();

        // Calculate target
        target /= active;
        avg_last = target;
        target = target * 2 / 3;
         
        printf("Round %d\n", round);
        printf("Target: %.2f\n\n", target);
        for(int player = 0; player < players_num; player++){
            if(players[player].score > 0){
                printf("Player %d: %d\n", player, players[player].guess);
                players[player].differ = absu(players[player].guess-target);

                if(players[player].differ < closest){
                    closest = players[player].differ; 
                    closest_last = players[player].guess;
                }
                if(players[player].differ > farthest){
                    farthest = players[player].differ;
                }
            }
        }

        
        // Refresh the score
        printf("\nScore:\n");
        for(int player = 0; player < players_num; player++){
            if(players[player].score > 0){
                if(players[player].differ == closest){
                    players[player].score += 1;
                }
                if(players[player].differ == farthest){
                    players[player].score -= 1;
                }
                if(players[player].score <= 0){
                    active -= 1;
                }
                printf("Player %d: %d\n", player, players[player].score);
            }
        }
        
        printf("\nActive: %d / %d\n", active, players_num); 
        round += 1;
        
        getchar();
        clear_screen();
    }

    printf("GAME OVER !\n\n");

    for(int player = 0; player < players_num; player++){
        printf("Player %d: %d    ", player, players[player].type);
        if(players[player].score > 0){
            printf("WIN!");
        }
        printf("\n");
    }
    
    getchar();

    return 0;
}
