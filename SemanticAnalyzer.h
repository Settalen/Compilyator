#ifndef SEMANTIC_ANALYZER_H
#define SEMANTIC_ANALYZER_H

#include "SyntaxTree.h"
#include <vector>
#include <string>

struct Variable
{
    std::string name;
    std::string type;
    int line = 0;
    int column = 0;
};

class SemanticAnalyzer
{
private:
    SyntaxNode* root;
    std::vector<Variable> variables;
    std::vector<std::string> errors;

    bool isDeclared(const std::string& name);
    std::string getVariableType(const std::string& name);
    std::string getExpressionType(SyntaxNode* node);

    void collectDeclarations(SyntaxNode* node);
    void checkIdentifiers(SyntaxNode* node);
    void checkAssignments(SyntaxNode* node);
    void checkReturnType(SyntaxNode* node);
    void generatePostfix(SyntaxNode* node, std::vector<std::string>& output);

public:
    SemanticAnalyzer(SyntaxNode* syntaxRoot);

    bool analyze();
    void printErrors(const char* fileName);
    void printPostfix(const char* fileName);
};

#endif
