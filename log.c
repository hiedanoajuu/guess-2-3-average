/* Guess 2/3 of the Average (AI Edition)
 * 
 * @author  Ajuu Hieda
 * @modified 2025-11-08
 * @license MIT
 */

#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>
#include<stdarg.h>

FILE *log_file = NULL;

// log record
void init_log(int human_num, int ai_num){
    log_file = fopen("game_log.txt", "w");
    if(log_file){
        fprintf(log_file, "=== Game Log ===\n");
        fprintf(log_file, "Human players: %d, AI players: %d\n\n", human_num, ai_num);
        fflush(log_file);
    }
    fclose(log_file);
}

void write_log(const char* message) {
    FILE *log_file = fopen("game_log.txt", "a");
    if (log_file) {
        fprintf(log_file, "%s", message);
        fflush(log_file);
    }
    fclose(log_file);
}

void write_logf(const char* format, ...) {
    FILE *log_file = fopen("game_log.txt", "a");

    if (!log_file) return;   
    va_list args;
    va_start(args, format);
    vfprintf(log_file, format, args);
    va_end(args);
    fflush(log_file);

    fclose(log_file);
}

struct Player{
    int type;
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

int main(){
    int players_num;
    int human_num;
    int ai_num;
    
    srand(time(NULL));

    printf("Guess 2/3 of the Average\n\n");
    printf("Rules:\n");
    printf("The target number is 2/3 of the average of all guesses.\n");
    printf("The player whose guess is CLOSEST to the target gains +1 point;\n");
    printf("The player whose guess is FARTHEST from the target gets -1 point (-2 when score >= 4);\n\n");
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
    init_log(human_num, ai_num);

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
        write_logf("Player %d (%d): %d", player, players[player].type, players[player].score);
        write_log("\n");
    }

    // Game condition
    int round = 0;
    int alive = players_num;
    double target;
    int zero;
    int nash;

    // AI condition
    double avg_last = randint(20, 40);
    double closest;
    double closest_last = randint(20, 40);
    double farthest;
    int fixed_target = randint(0,4) * 25;
    double target_differ;

    getchar();

    while(alive > 2 && !nash){
        write_logf("\n--- Round %d ---\n", round);

        target = 0;
        target_differ = 100;
        closest = 100;
        farthest = 0;
        zero = 0;
        nash = 0;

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
                        players[player].guess = chaos_input(players[player].score, closest_last);
                    break;

                    case MULE:
                        players[player].guess = mule_input(fixed_target, avg_last);
                    break;

                    case ANOLE:
                        players[player].guess = anole_input(closest_last, avg_last);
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
                    zero ++;
                }
                target += players[player].guess;
            }
        }
        
        // Guess Equal then finish
        clear_screen();

        // Calculate target
        target /= alive;
        avg_last = target;
        target = target * 2 / 3;
        
        // Mule's fixed target
        for(int i = 0; i < 5; i++){
            if(absu(target - i*25) < target_differ){
                fixed_target = i * 25;
                target_differ = absu(target - i*25); 
            }
        }

        // Nash
        if(alive == zero){
            nash = 1;
        }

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
        write_logf("Avg: %.2f, Target: %.2f, Closest: %.2f\n\n", avg_last, target, closest_last);


        // Refresh the score
        printf("\nScore:\n");
        for(int player = 0; player < players_num; player++){
            if(players[player].score > 0){
                if(players[player].differ == closest){
                    players[player].score ++;
                }
                if(players[player].differ == farthest){
                    if(players[player].score >= 4){
                        players[player].score -= 2;
                    }else{
                        players[player].score --;
                    }
                }
                if(players[player].score <= 0){
                    alive -= 1;
                }
                printf("Player %d: %d\n", player, players[player].score);
                write_logf("Player %d (%d): guess=%d, score=%d\n", player, players[player].type, players[player].guess, players[player].score);
            }
        }
        
        printf("\nAlive: %d / %d\n", alive, players_num); 
        write_logf("Alive: %d / %d\n\n\n", alive, players_num);

        round += 1;
        
        getchar();
        clear_screen();
    }

    printf("GAME OVER !\n\n");
    write_log("\n---Game Over !---\n");
    int max = 0;
    char* type_name; 
    for(int player = 0; player < players_num; player++){
        switch(players[player].type){
            case HUMAN: type_name = "HUMAN"; break;
            case BAYES: type_name = "BAYES"; break;
            case CHAOS: type_name = "CHAOS"; break;
            case MULE: type_name = "MULE"; break;
            case ANOLE: type_name = "ANOLE"; break;
        default: type_name = "UNDEF";
        }

        printf("Player %d (%s): %d    ", player, type_name, players[player].score);
        write_logf("Player %d (%s): score=%d\n", player, type_name, players[player].score);

        if(players[player].score > max){
            max = players[player].score;
        }
        if(players[player].score > 0){
            printf("ALIVE");
        }
        printf("\n");
    }

    printf("\nWINNER:");
    write_log("\nWINNER:");
    for(int player = 0; player < players_num; player++){
        if(players[player].score == max){
            printf(" %d", player);
            write_logf(" %d", player);
        }
    }
    
    printf("\n");
    write_log(" \n");

    getchar();
    
    return 0;
}
