/* Guess 2/3 of the Average
 * 
 * @author  Ajuu Hieda
 * @modified 2025-11-15
 * @license MIT
 */

// log.c

#include "game.h"

FILE *log_file = NULL;

void init_log(int human_num, int ai_num){
    log_file = fopen("game.log", "w");
    fprintf(log_file, "=== Game Log ===\n");
    fprintf(log_file, "Human players: %d, AI players: %d\n\n", human_num, ai_num);
    fflush(log_file);
}

void write_log(const char* format, ...) {
    va_list args;
    va_start(args, format);
    vfprintf(log_file, format, args);
    va_end(args);
    fflush(log_file);
}

void close_log(){
    fclose(log_file);
}

