#ifndef LEXER_H
#define LEXER_H

#include "Token.h"

class Lexer
{
private:
	const char* source;
	int position;
	int line;
	int column;

	char getChar();
	bool isLetter(char c);
	bool isDigit(char c);
	bool isSpace(char c);

	void skipSpaces();

	bool isKeyword(const char text[]);
	Token getIdentifier();
	Token getNumber();
public:
	Lexer(const char* text);

	Token getNextToken();
};

#endif

