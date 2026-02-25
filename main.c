#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "type.h"

int main(int argc, char *argv[]) {

    if (argc != 2) {
        printf("Usage: ./parser inputfile\n");
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        printf("Cannot open file\n");
        return 1;
    }

    char line[256];
    Token tokens[MAX_TOKENS];

    while (fgets(line, sizeof(line), file)) {

        int count = tokenize(line, tokens);

        if (count == 0) continue;

        if (tokens[0].type == KEYWORD &&
            strcmp(tokens[0].value, "int") == 0)
            parseDeclaration(tokens, count);

        else if (tokens[0].type == KEYWORD && strcmp(tokens[0].value, "print") == 0)
            parsePrint(tokens, count);

        else {
            printf("Syntax Error: Unknown statement\n");
            exit(1);
        }
    }

    fclose(file);
    return 0;
}