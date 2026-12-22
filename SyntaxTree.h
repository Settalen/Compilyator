#ifndef SYNTAX_TREE_H
#define SYNTAX_TREE_H

#include <vector>
#include <string>
#include <fstream>

struct SyntaxNode
{
    std::string name;
    std::string value;
    std::vector<SyntaxNode*> children;

    int line;
    int column;
};

void printTree(SyntaxNode* node, std::ofstream& file, int level);
void deleteTree(SyntaxNode* node);

#endif
