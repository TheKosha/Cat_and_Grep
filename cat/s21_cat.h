#ifndef S21_CAT_H
#define S21_CAT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int number;
    int number_noclean;
    int dollar_ends;
    int squ_str;
    int show_tab;
    int show_nonprint;
} t_flags;

void recognaiz(int argc, char** argv, t_flags* flags, int* first_file_index);
void read_file(int argc, char** argv, int start_index, t_flags* flags);

void flag_number(FILE* file);
void flag_number_noclean(FILE* file);
void flag_dollar_ends(FILE* file);
void flag_squ_str(FILE* file);
void flag_show_tab(FILE* file);
void flag_show_nonprint(FILE* file);

#endif