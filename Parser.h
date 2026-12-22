#ifndef PARSER_H
#define PARSER_H

#include "Token.h"
#include "Lexer.h"
#include "SyntaxTree.h"
#include <vector>
#include <string>

class Parser
{
private:
    Lexer& lexer;
    std::vector<std::string> errors;
    Token currentToken;
    SyntaxNode* root;

    SyntaxNode* createNode(const char* name, const char* value);

    void nextToken();
    void reportError(const char* expected);
    void synchronize();
    void synchronizeOperator();
    void synchronizeDescription();

    bool parseFunction();
    bool parseBegin(SyntaxNode* parent);
    bool parseType(SyntaxNode* parent);
    bool parseId(SyntaxNode* parent);
    bool parseVarList(SyntaxNode* parent);
    bool parseDescr(SyntaxNode* parent);
    bool parseDescriptions(SyntaxNode* parent);

    bool parseConst(SyntaxNode* parent);
    bool parseSimpleExpr(SyntaxNode* parent);
    bool parseTerm(SyntaxNode* parent);
    bool parseExpr(SyntaxNode* parent);

    bool parseOp(SyntaxNode* parent);
    bool parseOperators(SyntaxNode* parent);
    bool parseEnd(SyntaxNode* parent);

public:
    Parser(Lexer& inputLexer);
    ~Parser();

    bool parse();
    void printSyntaxTree(const char* fileName);
    void printErrors();

    SyntaxNode* getRoot() const;
};

#endif