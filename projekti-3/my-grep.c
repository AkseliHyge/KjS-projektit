#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Lukee virtaa rivi kerrallaan ja tulostaa osumat
void search_stream(FILE *fp, const char *term) {
    char *line = NULL;
    size_t len = 0;

    while (getline(&line, &len, fp) != -1) {
        if (strstr(line, term) != NULL) {
            printf("%s", line);
        }
    }

    free(line);
}

int main(int argc, char *argv[]) {
    if (argc == 1) {
        printf("my-grep: searchterm [file ...]\n");
        exit(1);
    }

    const char *term = argv[1];

    // Jos tiedostoja ei annettu, luetaan vakiosyotteesta
    if (argc == 2) {
        search_stream(stdin, term);
        return 0;
    }

    for (int i = 2; i < argc; i++) {
        FILE *fp = fopen(argv[i], "r");
        if (fp == NULL) {
            printf("my-grep: cannot open file\n");
            exit(1);
        }

        search_stream(fp, term);
        fclose(fp);
    }

    return 0;
}
