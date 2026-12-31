#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc == 1) {
        printf("my-unzip: file1 [file2 ...]\n");
        exit(1);
    }

    int count;
    char ch;

    for (int i = 1; i < argc; i++) {
        FILE *fp = fopen(argv[i], "rb");
        if (fp == NULL) {
            printf("my-unzip: cannot open file\n");
            exit(1);
        }

        // Luetaan 4 tavun maara ja 1 tavun merkki kerrallaan
        while (fread(&count, sizeof(int), 1, fp) == 1 &&
               fread(&ch, sizeof(char), 1, fp) == 1) {
            for (int j = 0; j < count; j++) {
                printf("%c", ch);
            }
        }

        fclose(fp);
    }

    return 0;
}
