#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

typedef struct Node {
    char *line;
    struct Node *next;
} Node;

int main(int argc, char *argv[]) {
    if (argc > 3) {
        fprintf(stderr, "usage: reverse <input> <output>\n");
        exit(1);
    }

    FILE *in = stdin;
    FILE *out = stdout;

    // Avataan syotetiedosto
    if (argc >= 2) {
        in = fopen(argv[1], "r");
        if (in == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
            exit(1);
        }
    }

    // Tarkistetaan ettei syote ja tuloste ole sama tiedosto
    if (argc == 3) {
        struct stat stat_in, stat_out;
        if (stat(argv[1], &stat_in) == 0 && stat(argv[2], &stat_out) == 0) {
            if (stat_in.st_dev == stat_out.st_dev && stat_in.st_ino == stat_out.st_ino) {
                fprintf(stderr, "Input and output file must differ\n");
                fclose(in);
                exit(1);
            }
        }

        out = fopen(argv[2], "w");
        if (out == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[2]);
            fclose(in);
            exit(1);
        }
    }

    // Luetaan rivit linkitetyn listan alkuun
    Node *head = NULL;
    char *line = NULL;
    size_t len = 0;
    ssize_t nread;

    while ((nread = getline(&line, &len, in)) != -1) {
        if (nread > 0 && line[nread - 1] == '\n') {
            line[nread - 1] = '\0';
            nread--;
        }

        Node *new_node = malloc(sizeof(Node));
        if (new_node == NULL) {
            fprintf(stderr, "malloc failed\n");
            exit(1);
        }

        new_node->line = malloc(nread + 1);
        if (new_node->line == NULL) {
            fprintf(stderr, "malloc failed\n");
            exit(1);
        }
        strcpy(new_node->line, line);

        new_node->next = head;
        head = new_node;
    }

    free(line);

    // Tulostetaan rivit ja vapautetaan muisti
    Node *current = head;
    while (current != NULL) {
        fprintf(out, "%s\n", current->line);
        Node *temp = current;
        current = current->next;
        free(temp->line);
        free(temp);
    }

    if (in != stdin) {
        fclose(in);
    }
    if (out != stdout) {
        fclose(out);
    }

    return 0;
}
