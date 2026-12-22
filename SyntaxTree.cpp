#include "SyntaxTree.h"
#include <fstream>

void printTree(SyntaxNode* node, std::ofstream& file, int level)
{
    if (node == nullptr)
    {
        return;
    }

    for (int i = 0; i < level; ++i)
    {
        file << "    ";
    }

    file << node->name;

    if (!node->value.empty())
    {
        file << ": " << node->value;
    }

    file << std::endl;

    for (int i = 0; i < node->children.size(); ++i)
    {
        printTree(node->children[i], file, level + 1);
    }
}

void deleteTree(SyntaxNode* node)
{
    if (node == nullptr)
    {
        return;
    }

    for (int i = 0; i < node->children.size(); ++i)
    {
        deleteTree(node->children[i]);
    }

    delete node;
}