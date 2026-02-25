#ifndef TYPE_H
#define TYPE_H

#define MAX_TOKENS 100
#define MAX_VARS 100

typedef enum {
    KEYWORD,
    IDENTIFIER,
    NUMBER,
    OPERATOR,
    SYMBOL
} TokenType;


typedef struct {
    TokenType type;//tell what type of token it is
    char value[50];//tell which one it is
} Token;


typedef struct {
    char name[50];
    int value;
} Variable;

int findVariable(char *name);
void addVariable(char *name, int value);
int getVariableValue(char *name);
int tokenize(char *line, Token tokens[]);
int evaluateExpression(Token tokens[], int start, int end);
void parseDeclaration(Token tokens[], int count);
void parsePrint(Token tokens[], int count);


#endif
