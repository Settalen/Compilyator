#include "Lexer.h"
#include <iostream>


Lexer::Lexer(const char* text)
{
    source = text;
    position = 0;
    line = 1;
    column = 1;
}


char Lexer::getChar()
{
    return source[position];
}

bool Lexer::isLetter(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool Lexer::isDigit(char c)
{
    return c >= '0' && c <= '9';
}

bool Lexer::isSpace(char c)
{
    return c == ' ' || c == '\n' || c == '\t';
}


void Lexer::skipSpaces()
{
    while (isSpace(getChar()))
    {
        if (getChar() == '\n')
        {
            ++line;
            column = 1;
        }
        else
        {
            ++column;
        }

        ++position;
    }
}

bool Lexer::isKeyword(const char text[])
{
    if (text[0] == 'i' &&
        text[1] == 'n' &&
        text[2] == 't' &&
        text[3] == '\0')
    {
        return true;
    }

    if (text[0] == 'd' &&
        text[1] == 'o' &&
        text[2] == 'u' &&
        text[3] == 'b' &&
        text[4] == 'l' &&
        text[5] == 'e' &&
        text[6] == '\0')
    {
        return true;
    }

    if (text[0] == 'r' &&
        text[1] == 'e' &&
        text[2] == 't' &&
        text[3] == 'u' &&
        text[4] == 'r' &&
        text[5] == 'n' &&
        text[6] == '\0')
    {
        return true;
    }

    return false;
}

Token Lexer::getIdentifier()
{
    Token token = {};
    int startColumn = column;
    int i = 0;

    while ((isLetter(getChar()) || isDigit(getChar())) && i < 99)
    {
        token.text[i] = getChar();
        ++i;
        ++position;
        ++column;
    }

    if (isLetter(getChar()) || isDigit(getChar()))
    {
        while (isLetter(getChar()) || isDigit(getChar()))
        {
            ++position;
            ++column;
        }

        token.type = INVALID;
    }

    token.text[i] = '\0';
    token.line = line;
    token.column = startColumn;

    if (token.type != INVALID)
    {
        if (isKeyword(token.text))
        {
            token.type = KEYWORD;
        }
        else
        {
            token.type = IDENTIFIER;
        }
    }

    return token;
}

Token Lexer::getNumber()
{
    Token token = {};
    int startColumn = column;
    int i = 0;

    bool isDouble = false;

    while (isDigit(getChar()))
    {
        if (i < 99)
        {
            token.text[i] = getChar();
            ++i;
        }
        else
        {
            token.type = INVALID;
        }

        ++position;
        ++column;
    }

    if (isDigit(getChar()))
    {
        while (isDigit(getChar()))
        {
            ++position;
            ++column;
        }

        token.text[i] = '\0';
        token.type = INVALID;
        token.line = line;
        token.column = startColumn;

        return token;
    }

    if (getChar() == '.')
    {
        token.text[i] = getChar();
        ++i;
        ++position;
        ++column;

        if (isDigit(getChar()))
        {
            isDouble = true;

            while (isDigit(getChar()))
            {
                if (i < 99)
                {
                    token.text[i] = getChar();
                    ++i;
                }
                else
                {
                    token.type = INVALID;
                }

                ++position;
                ++column;
            }
        }
        else
        {
            token.type = INVALID;
            token.text[i] = '\0';
            token.line = line;
            token.column = startColumn;

            return token;
        }
    }

    token.text[i] = '\0';

    token.line = line;
    token.column = startColumn;

    if (isLetter(getChar()))
    {
        while (isLetter(getChar()) || isDigit(getChar()))
        {
            if (i < 99)
            {
                token.text[i] = getChar();
                ++i;
            }

            ++position;
            ++column;
        }

        token.text[i] = '\0';
        token.type = INVALID;
    }
    else if (token.type == INVALID)
    {
    }
    else if (isDouble)
    {
        token.type = DOUBLE_NUMBER;
    }
    else
    {
        token.type = INTEGER_NUMBER;
    }

    return token;
}

Token Lexer::getNextToken()
{
    Token token;

    skipSpaces();

    if (getChar() == '\0')
    {
        token.type = END_OF_FILE;
        token.text[0] = '\0';
        token.line = line;
        token.column = column;

        return token;
    }

    if (isLetter(getChar()))
    {
        return getIdentifier();
    }

    if (isDigit(getChar()))
    {
        return getNumber();
    }

    if (getChar() == '=')
    {
        token.type = ASSIGN;
        token.text[0] = '=';
        token.text[1] = '\0';
        token.line = line;
        token.column = column;

        ++position;
        ++column;

        return token;
    }

    if (getChar() == '+')
    {
        token.type = PLUS;
        token.text[0] = '+';
        token.text[1] = '\0';
        token.line = line;
        token.column = column;

        ++position;
        ++column;

        return token;
    }

    if (getChar() == '-')
    {
        token.type = MINUS;
        token.text[0] = '-';
        token.text[1] = '\0';
        token.line = line;
        token.column = column;

        ++position;
        ++column;

        return token;
    }

    if (getChar() == '*')
    {
        token.type = MULTIPLY;
        token.text[0] = '*';
        token.text[1] = '\0';
        token.line = line;
        token.column = column;

        ++position;
        ++column;

        return token;
    }

    if (getChar() == '/')
    {
        token.type = DIVIDE;
        token.text[0] = '/';
        token.text[1] = '\0';
        token.line = line;
        token.column = column;

        ++position;
        ++column;

        return token;
    }

    if (getChar() == '(')
    {
        token.type = LEFT_PAREN;
        token.text[0] = '(';
        token.text[1] = '\0';
        token.line = line;
        token.column = column;

        ++position;
        ++column;

        return token;
    }

    if (getChar() == ')')
    {
        token.type = RIGHT_PAREN;
        token.text[0] = ')';
        token.text[1] = '\0';
        token.line = line;
        token.column = column;

        ++position;
        ++column;

        return token;
    }

    if (getChar() == '{')
    {
        token.type = LEFT_BRACE;
        token.text[0] = '{';
        token.text[1] = '\0';
        token.line = line;
        token.column = column;

        ++position;
        ++column;

        return token;
    }

    if (getChar() == '}')
    {
        token.type = RIGHT_BRACE;
        token.text[0] = '}';
        token.text[1] = '\0';
        token.line = line;
        token.column = column;

        ++position;
        ++column;

        return token;
    }

    if (getChar() == ',')
    {
        token.type = COMMA;
        token.text[0] = ',';
        token.text[1] = '\0';
        token.line = line;
        token.column = column;

        ++position;
        ++column;

        return token;
    }

    if (getChar() == ';')
    {
        token.type = SEMICOLON;
        token.text[0] = ';';
        token.text[1] = '\0';
        token.line = line;
        token.column = column;

        ++position;
        ++column;

        return token;
    }

    token.type = INVALID;
    token.text[0] = getChar();
    token.text[1] = '\0';
    token.line = line;
    token.column = column;

    ++position;
    ++column;

    return token;
}


