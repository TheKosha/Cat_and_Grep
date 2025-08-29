#include "s21_cat.h"

int main(int argc, char** argv) {
    t_flags flags = {0};
    int mist = 1;
    int first_file_index = 1;
    recognaiz(argc, argv, &flags, &first_file_index);
    if (first_file_index >= argc) {
        printf("n/a");
        mist = 0;
    }
    if (mist == 1) {
        read_file(argc, argv, first_file_index, &flags);
    }
    return 0;
}

void recognaiz(int argc, char** argv, t_flags* flags, int* first_file_index) {
    int i = 1;
    while (i < argc && argv[i][0] == '-') {
        if (strcmp(argv[i], "-b") == 0) {
            flags->number_noclean = 1;
        } else if (strcmp(argv[i], "-e") == 0) {
            flags->dollar_ends = 1;
        } else if (strcmp(argv[i], "-E") == 0) {
            flags->dollar_ends = 1;
        } else if (strcmp(argv[i], "-n") == 0) {
            flags->number = 1;
        } else if (strcmp(argv[i], "-s") == 0) {
            flags->squ_str = 1;
        } else if (strcmp(argv[i], "-t") == 0) {
            flags->show_tab = 1;
        } else if (strcmp(argv[i], "-T") == 0) {
            flags->show_tab = 1;
        } else if (strcmp(argv[i], "-v") == 0) {
            flags->show_nonprint = 1;
        }
        i++;
    }
    *first_file_index = i;
}

void read_file(int argc, char** argv, int start_index, t_flags* flags) {
    for (int i = start_index; i < argc; i++) {
        FILE* file = fopen(argv[i], "r");
        if (file) {
            if (flags->number_noclean == 1) {
                flag_number_noclean(file);
            } else if (flags->dollar_ends == 1) {
                flag_dollar_ends(file);
            } else if (flags->number == 1) {
                flag_number(file);
            } else if (flags->squ_str == 1) {
                flag_squ_str(file);
            } else if (flags->show_tab == 1) {
                flag_show_tab(file);
            } else if (flags->show_nonprint == 1) {
                flag_show_nonprint(file);
            } else {
                char buffer[1000];
                while (fgets(buffer, sizeof(buffer), file) != NULL) {
                    printf("%s", buffer);
                }
            }
            fclose(file);
        } else {
            printf("n/a");
        }
    }
}

void flag_number(FILE* file) {
    int number_str = 1;
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        printf("%d  %s", number_str, buffer);
        number_str++;
    }
}

void flag_number_noclean(FILE* file) {
    int number_str = 1;
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        if (strcmp(buffer, "\n") == 0) {
            printf("\n");
        } else {
            printf("%d  %s", number_str, buffer);
            number_str++;
        }
    }
}

void flag_dollar_ends(FILE* file) {
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';
        printf("%s$\n", buffer);
    }
}

void flag_squ_str(FILE* file) {
    int last_str_empty = 0;
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        if (strcmp(buffer, "\n") == 0) {
            if (last_str_empty == 0) {
                printf("\n");
                last_str_empty = 1;
            }
        } else {
            printf("%s", buffer);
            last_str_empty = 0;
        }
    }
}

void flag_show_tab(FILE* file) {
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        for (int i = 0; buffer[i] != '\0'; i++) {
            if (buffer[i] == '\t') {
                printf("^I");
            } else {
                printf("%c", buffer[i]);
            }
        }
    }
}

void flag_show_nonprint(FILE* file) {
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        for (int i = 0; buffer[i] != '\0'; i++) {
            unsigned char c = buffer[i];

            if (c == '\t') {
                printf("^I");
            } else if (c == '\n') {
                printf("$\n");

            } else {
                printf("%c", c);
            }
        }
    }
}