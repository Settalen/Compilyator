#ifndef TOKEN_H
#define TOKEN_H

enum TokenType {
    KEYWORD,
    IDENTIFIER,
    INTEGER_NUMBER,
    DOUBLE_NUMBER,
    ASSIGN,
    PLUS,
    MINUS,
    MULTIPLY,
    DIVIDE,
    LEFT_PAREN,
    RIGHT_PAREN,
    LEFT_BRACE,
    RIGHT_BRACE,
    COMMA,
    SEMICOLON,
    INVALID,
    END_OF_FILE
};

struct Token {
    TokenType type;
    char text[100];
    int line;
    int column;
};

#endif

