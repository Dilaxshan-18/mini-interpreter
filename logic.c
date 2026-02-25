#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "type.h"

// Global variable
Variable variables[MAX_VARS];
int varCount = 0;

int findVariable(char *name) {
    for (int i = 0; i < varCount; i++) {
        if (strcmp(variables[i].name, name) == 0)
            return i;
    }
    return -1;
}

void addVariable(char *name, int value) {
    int index = findVariable(name);
    if (index == -1) {
        strcpy(variables[varCount].name, name);
        variables[varCount].value = value;
        varCount++;
    } else {
        variables[index].value = value;
    }
}

int getVariableValue(char *name) {
    int index = findVariable(name);
    if (index == -1) {
        printf("Semantic Error: Variable %s not declared\n", name);
        exit(1);
    }
    return variables[index].value;
}


int tokenize(char *line, Token tokens[]) {
    int i = 0, t = 0;

    while (line[i]) {
        if (isspace(line[i])) {
            i++;
            continue;
        }


        if (isalpha(line[i])) {
            int j = 0;
            char temp[50];

            while (isalnum(line[i])) {
                temp[j++] = line[i++];
            }
            temp[j] = '\0';

            if (strcmp(temp, "int") == 0 || strcmp(temp, "print") == 0)
                tokens[t].type = KEYWORD;
            else
                tokens[t].type = IDENTIFIER;

            strcpy(tokens[t++].value, temp);
        } 
        else if (isdigit(line[i])) {
            int j = 0;
            char temp[50];

            while (isdigit(line[i])) {
                temp[j++] = line[i++];
            }
            temp[j] = '\0';

            tokens[t].type = NUMBER;
            strcpy(tokens[t++].value, temp);
        }
        else if (line[i] == '=' || line[i] == '+') {
            tokens[t].type = OPERATOR;
            tokens[t].value[0] = line[i];
            tokens[t].value[1] = '\0';
            t++;
            i++;
        }
        else if (line[i] == ';' || line[i] == '(' || line[i] == ')') {
            tokens[t].type = SYMBOL;
            tokens[t].value[0] = line[i];
            tokens[t].value[1] = '\0';
            t++;
            i++;
        }

        else {
            printf("Unknown character: %c\n", line[i]);
            exit(1);
        }
    }
    return t;
}


int evaluateExpression(Token tokens[], int start, int end) {

    if (end - start == 1) {
        if (tokens[start].type == NUMBER)
            return atoi(tokens[start].value);
        else
            return getVariableValue(tokens[start].value);
    }

    if (end - start == 3 && strcmp(tokens[start+1].value, "+") == 0) {

        int left, right;

        if (tokens[start].type == NUMBER) {
            left = atoi(tokens[start].value);
        } 
        else {
            left = getVariableValue(tokens[start].value);
        }

        if (tokens[start+2].type == NUMBER) 
        {
            right = atoi(tokens[start+2].value);
        } 
        else 
        {
            right = getVariableValue(tokens[start+2].value);
        }

        return left + right;
    }

    printf("Syntax Error in expression\n");
    exit(1);
}



void parseDeclaration(Token tokens[], int count) {

    if (count < 5) {
        printf("Syntax Error in declaration\n");
        exit(1);
    }

    if (tokens[1].type != IDENTIFIER) {
        printf("Syntax Error: Invalid variable name\n");
        exit(1);
    }

    if (strcmp(tokens[2].value, "=") != 0) {
        printf("Syntax Error: Missing '='\n");
        exit(1);
    }

    if (strcmp(tokens[count-1].value, ";") != 0) {
        printf("Syntax Error: Missing ';'\n");
        exit(1);
    }

    int value = evaluateExpression(tokens, 3, count-1);
    addVariable(tokens[1].value, value);
}


void parsePrint(Token tokens[], int count) {

    if (count != 5) {
        printf("Syntax Error in print\n");
        exit(1);
    }

    if (strcmp(tokens[1].value, "(") != 0 || strcmp(tokens[3].value, ")") != 0 || strcmp(tokens[4].value, ";") != 0) 
    {
        printf("Syntax Error in print format\n");
        exit(1);
    }

    int value = getVariableValue(tokens[2].value);
    printf("%d\n", value);
}


