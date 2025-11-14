/* Guess 2/3 of the Average
 * 
 * @author  Ajuu Hieda
 * @modified 2025-11-15
 * @license MIT
 */

// log.h

#ifndef LOG_H
#define LOG_H

extern FILE *log_file;
void init_log(int human_num, int ai_num);
void write_log(const char* format, ...);
void close_log();

#endif
