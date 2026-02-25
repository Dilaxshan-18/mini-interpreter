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

#endif
