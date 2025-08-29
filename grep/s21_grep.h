#ifndef S21_GREP_H
#define S21_GREP_H

#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int shablon;
    int ignor_registor;
    int invert_reserch;
    int count_mach;
    int name_file_mach;
    int number_wich_str;
} t_flags;

typedef struct {
    char pattern[256];
    regex_t regex;
    int regex_compiled;
} t_poisk;

void recognaiz_flag(int argc, char** argv, t_flags* flags, t_poisk* Poisk, int* first_file_index);
void read_file(int argc, char** argv, int start_index, t_flags* flags, t_poisk* Poisk);

void flag_shablon(FILE* file, t_poisk* Poisk);
void flag_ignor_registor(FILE* file, t_poisk* Poisk);
void flag_invert_reserch(FILE* file, t_poisk* Poisk);
void flag_count_mach(FILE* file, t_poisk* Poisk);

void flag_name_file_mach(FILE* file, t_poisk* Poisk, const char* filename);
void flag_number_wich_str(FILE* file, t_poisk* Poisk);
void wichout_flag_shablon(FILE* file, t_poisk* Poisk);

void regex(t_poisk* Poisk, int ignor_registor, int* mist);
void free_regex(t_poisk* Poisk);

#endif