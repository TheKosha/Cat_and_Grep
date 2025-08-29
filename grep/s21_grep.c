#include "s21_grep.h"

int main(int argc, char** argv) {
    t_flags flags = {0};
    t_poisk Poisk = {0};
    int mist = 1;
    int first_file_index = 1;

    if (argc < 2) {
        printf("n/a");
        mist = 0;
    }
    if (mist == 1) {
        recognaiz_flag(argc, argv, &flags, &Poisk, &first_file_index);
    }

    if (first_file_index >= argc) {
        printf("n/a");
        mist = 0;
    }

    if (mist == 1) {
        regex(&Poisk, flags.ignor_registor, &mist);
        read_file(argc, argv, first_file_index, &flags, &Poisk);
        free_regex(&Poisk);
    }
    return 0;
}

void recognaiz_flag(int argc, char** argv, t_flags* flags, t_poisk* Poisk, int* first_file_index) {
    int i = 1;
    while (i < argc && argv[i][0] == '-') {
        if (strcmp(argv[i], "-e") == 0) {
            flags->shablon = 1;
            i++;
            if (i < argc) {
                strncpy(Poisk->pattern, argv[i], sizeof(Poisk->pattern) - 1);
                Poisk->pattern[sizeof(Poisk->pattern) - 1] = '\0';
                i++;
            }
        } else if (strcmp(argv[i], "-i") == 0) {
            flags->ignor_registor = 1;
            i++;
        } else if (strcmp(argv[i], "-v") == 0) {
            flags->invert_reserch = 1;
            i++;
        } else if (strcmp(argv[i], "-c") == 0) {
            flags->count_mach = 1;
            i++;
        } else if (strcmp(argv[i], "-l") == 0) {
            flags->name_file_mach = 1;
            i++;
        } else if (strcmp(argv[i], "-n") == 0) {
            flags->number_wich_str = 1;
            i++;
        } else {
            printf("n/a (неизвестный флаг)\n");
            break;
        }
    }

    if (strlen(Poisk->pattern) == 0 && i < argc) {
        strncpy(Poisk->pattern, argv[i], sizeof(Poisk->pattern) - 1);
        Poisk->pattern[sizeof(Poisk->pattern) - 1] = '\0';
        i++;
    }

    *first_file_index = i;
}

void read_file(int argc, char** argv, int start_index, t_flags* flags, t_poisk* Poisk) {
    for (int i = start_index; i < argc; i++) {
        FILE* file = fopen(argv[i], "r");
        if (file) {
            if (flags->shablon == 1) {
                flag_shablon(file, Poisk);
            } else if (flags->ignor_registor == 1) {
                flag_ignor_registor(file, Poisk);
            } else if (flags->invert_reserch == 1) {
                flag_invert_reserch(file, Poisk);
            } else if (flags->count_mach == 1) {
                flag_count_mach(file, Poisk);
            } else if (flags->name_file_mach == 1) {
                flag_name_file_mach(file, Poisk, argv[i]);
            } else if (flags->number_wich_str == 1) {
                flag_number_wich_str(file, Poisk);
            } else {
                wichout_flag_shablon(file, Poisk);
            }
            fclose(file);
        } else {
            printf("n/a");
        }
    }
}

void regex(t_poisk* Poisk, int ignor_registor, int* mist) {
    if (strlen(Poisk->pattern) == 0) {
        Poisk->regex_compiled = 0;
        *mist = 0;
    }
    if (*mist == 1) {
        int flags = REG_EXTENDED;
        if (ignor_registor) {
            flags |= REG_ICASE;
        }

        if (regcomp(&Poisk->regex, Poisk->pattern, flags) != 0) {
            printf("n/a");
            Poisk->regex_compiled = 0;
        } else {
            Poisk->regex_compiled = 1;
        }
    }
}

void free_regex(t_poisk* Poisk) {
    if (Poisk->regex_compiled) {
        regfree(&Poisk->regex);
        Poisk->regex_compiled = 0;
    }
}

void flag_shablon(FILE* file, t_poisk* Poisk) {
    char buffer[1024];
    regmatch_t match;

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        if (regexec(&Poisk->regex, buffer, 1, &match, 0) == 0) {
            printf("%s", buffer);
        }
    }
}

void flag_ignor_registor(FILE* file, t_poisk* Poisk) { flag_shablon(file, Poisk); }

void flag_invert_reserch(FILE* file, t_poisk* Poisk) {
    char buffer[1024];
    regmatch_t match;

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        if (regexec(&Poisk->regex, buffer, 1, &match, 0) != 0) {
            printf("%s", buffer);
        }
    }
}

void flag_count_mach(FILE* file, t_poisk* Poisk) {
    char buffer[1024];
    regmatch_t match;
    int count = 0;

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        if (regexec(&Poisk->regex, buffer, 1, &match, 0) == 0) {
            count++;
        }
    }

    printf("%d\n", count);
}

void flag_name_file_mach(FILE* file, t_poisk* Poisk, const char* filename) {
    char buffer[1024];
    regmatch_t match;
    int found = 0;

    while (fgets(buffer, sizeof(buffer), file) != NULL && !found) {
        if (regexec(&Poisk->regex, buffer, 1, &match, 0) == 0) {
            found = 1;
        }
    }

    if (found) {
        printf("%s\n", filename);
    }
}

void flag_number_wich_str(FILE* file, t_poisk* Poisk) {
    char buffer[1024];
    regmatch_t match;
    int line_num = 1;

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        if (regexec(&Poisk->regex, buffer, 1, &match, 0) == 0) {
            printf("%d:%s", line_num, buffer);
        }
        line_num++;
    }
}

void wichout_flag_shablon(FILE* file, t_poisk* Poisk) { flag_shablon(file, Poisk); }