/* 猜 2/3 平均数 (AI 版)
 * 
 * @author  Ajuu Hieda
 * @modified 2025-11-08
 * @license MIT
 */

#include<stdio.h>
#include<stdlib.h>
#include<time.h>

struct Player{
    int type; // 0:人类; 1: 贝叶斯 AI; 2: 混沌 AI; 3: 骡马 AI; 4: 模仿者 AI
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

// Input functions for Human & Bayes

int human_input(int round, int player){
    int re;

    clear_screen();
    printf("第 %d 回合, 玩家 %d\n", round, player);
    printf("请在 [0,100] 中选择一个数: ");
    scanf("%d", &re);
    clear_input_buffer();

    if(re > 100){
        re = 100;
    }
    if(re < 0){
        re = 0;
    }

    return re;
}

int bayes_input(double avg, int round){
    if(round == 0){
        return randint(20, 40);
    }
    else{
        int re = avg;
        if (re > 100 || re < 0){
            re = randint(20, 40);    // 忘了它吧
        }
        
        int n = randint(1,3);
        for(int i = 0; i < n; i++){
            re = re * 2 / 3;
        }
        return re;
    }
}


int main(){
    int players_num;
    int human_num;
    int ai_num;
    
    srand(time(NULL));

    printf("猜 2/3 平均数\n\n");
    printf("规则:\n");
    printf("目标数是所有玩家猜测数平均值的 2/3\n");
    printf("猜得最接近目标的玩家 +1 分\n");
    printf("猜得最远离目标的玩家 -1 分\n\n");
    printf("请输入人类玩家数量: ");
    scanf("%d", &human_num);
    printf("请输入 AI 玩家数量: ");
    scanf("%d", &ai_num);
    clear_input_buffer();
    clear_screen();

    players_num = human_num + ai_num;
    
    if(players_num < 3){
        ai_num += (3 - players_num);
        players_num = 3;
    }


    // Init Players
    printf("初始分数: \n");
    struct Player players[players_num];    
    for(int player = 0; player < human_num; player++){
        players[player].type = 0;
        players[player].score = 5;
        printf("玩家 %d: %d\n", player, 5);
    }

    for(int player = human_num; player < players_num; player++){
        players[player].type = randint(1,4);
        players[player].score = 5;
        printf("玩家 %d: %d\n", player, 5);
    }
    
    // Game condition
    int round = 0;
    int active = players_num;
    double target;
    int guess_equal = 0;
    int guess_last;

    // AI condition
    double avg_last;
    double closest;
    double closest_last = randint(20, 40);
    double farthest;
    int fixed_target = randint(0,4) * 25;

    getchar();

    while(active > 2 && guess_equal == 0){
        target = 0;
        closest = 100;
        farthest = 0;
        guess_last = 101; //由第一个玩家触发

        // 获得玩家的输入
        for(int player = 0; player < players_num; player++){
            if(players[player].score > 0){
                switch(players[player].type){
                    case HUMAN:
                        players[player].guess = human_input(round, player);
                    break;

                    case BAYES:
                        players[player].guess = bayes_input(avg_last, round);
                    break;

                    case CHAOS:
                        players[player].guess = randint(0, 100);
                    break;

                    case MULE:
                        players[player].guess = fixed_target;
                    break;

                    case ANOLE:
                        players[player].guess = closest_last;
                    break;
                }
                if(guess_last > 100){
                    guess_last = players[player].guess;
                }
                if(guess_last != players[player].guess){
                    guess_equal = 1;
                }
                printf("%d, %d\n", guess_last, players[player].guess);
                guess_last = players[player].guess;
                avg_last += players[player].guess;
            }
        }
        
        // Guess Equal then finish
        guess_equal = !guess_equal;

        clear_screen();

        // Calculate target
        avg_last /= players_num;
        target = avg_last * 2 / 3;
         
        printf("回合 %d\n", round);
        printf("目标: %.2f\n\n", target);
        for(int player = 0; player < players_num; player++){
            if(players[player].score > 0){
                printf("玩家 %d: %d\n", player, players[player].guess);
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
        printf("\n得分:\n");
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
                printf("玩家 %d: %d\n", player, players[player].score);
            }
        }
        
        printf("\n存活: %d\n", active); 
        round += 1;
        
        getchar();
        clear_screen();
    }

    printf("游戏 结束 !\n\n");

    for(int player = 0; player < players_num; player++){
        printf("玩家 %d: %d    ", player, players[player].type);
        if(players[player].score > 0){
            printf("大胜利!");
        }
        printf("\n");
    }
    return 0;
}
