#include "Parser.h"
#include <iostream>
#include <cstring>
#include <fstream>

Parser::Parser(Lexer& inputLexer)
    : lexer(inputLexer), root(nullptr)
{
    currentToken = lexer.getNextToken();
}

Parser::~Parser()
{
    deleteTree(root);
}

SyntaxNode* Parser::createNode(const char* name, const char* value)
{
    SyntaxNode* node = new SyntaxNode;

    node->name = name;
    node->value = value;

    node->line = currentToken.line;
    node->column = currentToken.column;

    return node;
}

bool Parser::parseFunction()
{
    SyntaxNode* functionNode = createNode("Function", "");

    root = functionNode;

    if (!parseBegin(functionNode))
    {
        return false;
    }

    if (!parseDescriptions(functionNode))
    {
        return false;
    }

    if (!parseOperators(functionNode))
    {
        return false;
    }

    if (!parseEnd(functionNode))
    {
        return false;
    }

    if (currentToken.type != END_OF_FILE)
    {
        reportError("конец файла");
        return false;
    }

    return true;
}

bool Parser::parse()
{
    errors.clear();

    bool result = parseFunction();

    if (!result || errors.size() > 0)
    {
        return false;
    }

    return true;
}

void Parser::printSyntaxTree(const char* fileName)
{
    std::ofstream file(fileName);

    if (!file.is_open())
    {
        std::cout << "Не удалось открыть файл для записи дерева."
            << std::endl;
        return;
    }

    printTree(root, file, 0);

    file.close();
}

void Parser::nextToken()
{
    if (currentToken.type != END_OF_FILE)
    {
        currentToken = lexer.getNextToken();
    }
}

void Parser::reportError(const char* expected)
{
    std::string error = "Ошибка: ожидалось ";
    error += expected;
    error += ". Строка ";
    error += std::to_string(currentToken.line);
    error += ", столбец ";
    error += std::to_string(currentToken.column);
    error += ". Получено: ";

    if (currentToken.type == END_OF_FILE)
    {
        error += "конец файла";
    }
    else
    {
        error += currentToken.text;
    }

    errors.push_back(error);
}

void Parser::printErrors()
{
    for (int i = 0; i < errors.size(); ++i)
    {
        std::cout << errors[i] << std::endl;
    }
}

void Parser::synchronize()
{
    while (currentToken.type != SEMICOLON &&
        currentToken.type != RIGHT_BRACE &&
        currentToken.type != END_OF_FILE &&
        !(currentToken.type == KEYWORD &&
            std::strcmp(currentToken.text, "return") == 0))
    {
        nextToken();
    }

    if (currentToken.type == SEMICOLON)
    {
        nextToken();
    }
}

void Parser::synchronizeOperator()
{
    while (currentToken.type != SEMICOLON &&
        currentToken.type != RIGHT_BRACE &&
        currentToken.type != END_OF_FILE &&
        currentToken.type != IDENTIFIER &&
        !(currentToken.type == KEYWORD &&
            std::strcmp(currentToken.text, "return") == 0))
    {
        nextToken();
    }

    if (currentToken.type == SEMICOLON)
    {
        nextToken();
    }
}

void Parser::synchronizeDescription()
{
    while (currentToken.type != SEMICOLON &&
        currentToken.type != END_OF_FILE &&
        currentToken.type != RIGHT_BRACE &&
        currentToken.type != IDENTIFIER &&
        !(currentToken.type == KEYWORD &&
            (std::strcmp(currentToken.text, "int") == 0 ||
                std::strcmp(currentToken.text, "double") == 0 ||
                std::strcmp(currentToken.text, "return") == 0)))
    {
        nextToken();
    }

    if (currentToken.type == SEMICOLON)
    {
        nextToken();
    }
}

bool Parser::parseBegin(SyntaxNode* parent)
{
    SyntaxNode* beginNode = createNode("Begin", "");
    parent->children.push_back(beginNode);

    if (currentToken.type != KEYWORD ||
        (std::strcmp(currentToken.text, "int") != 0 &&
            std::strcmp(currentToken.text, "double") != 0))
    {
        reportError("тип функции int или double");
        return false;
    }

    SyntaxNode* typeNode = createNode("Type", currentToken.text);
    beginNode->children.push_back(typeNode);

    nextToken();

    if (currentToken.type != IDENTIFIER)
    {
        reportError("имя функции");
        return false;
    }

    SyntaxNode* functionNameNode =
        createNode("FunctionName", currentToken.text);
    beginNode->children.push_back(functionNameNode);

    nextToken();

    if (currentToken.type != LEFT_PAREN)
    {
        reportError("открывающая скобка (");
        return false;
    }

    SyntaxNode* leftParenNode = createNode("(", "");
    beginNode->children.push_back(leftParenNode);

    nextToken();

    if (currentToken.type != RIGHT_PAREN)
    {
        reportError("закрывающая скобка )");
        return false;
    }

    SyntaxNode* rightParenNode = createNode(")", "");
    beginNode->children.push_back(rightParenNode);

    nextToken();

    if (currentToken.type != LEFT_BRACE)
    {
        reportError("открывающая скобка {");
        return false;
    }

    SyntaxNode* leftBraceNode = createNode("{", "");
    beginNode->children.push_back(leftBraceNode);

    nextToken();

    return true;
}

bool Parser::parseType(SyntaxNode* parent)
{
    if (currentToken.type != KEYWORD ||
        (std::strcmp(currentToken.text, "int") != 0 && std::strcmp(currentToken.text, "double") != 0))
    {
        std::cout << "Ошибка: ожидался тип int или double." << std::endl;
        return false;
    }

    SyntaxNode* typeNode = createNode("Type", currentToken.text);
    parent->children.push_back(typeNode);

    nextToken();

    return true;
}

bool Parser::parseId(SyntaxNode* parent)
{
    if (currentToken.type != IDENTIFIER)
    {
        reportError("идентификатор");
        return false;
    }

    SyntaxNode* idNode = createNode("Id", currentToken.text);
    parent->children.push_back(idNode);

    nextToken();

    return true;
}

bool Parser::parseVarList(SyntaxNode* parent)
{
    if (!parseId(parent))
    {
        return false;
    }

    if (currentToken.type == COMMA)
    {
        SyntaxNode* commaNode = createNode(",", "");
        parent->children.push_back(commaNode);

        nextToken();

        if (currentToken.type != IDENTIFIER)
        {
            reportError("идентификатор");
            return false;
        }

        SyntaxNode* nextVarListNode = createNode("VarList", "");
        parent->children.push_back(nextVarListNode);

        if (!parseVarList(nextVarListNode))
        {
            return false;
        }
    }

    return true;
}

bool Parser::parseDescr(SyntaxNode* parent)
{
    SyntaxNode* descrNode = createNode("Descr", "");
    parent->children.push_back(descrNode);

    if (!parseType(descrNode))
    {
        return false;
    }

    if (currentToken.type != IDENTIFIER)
    {
        reportError("идентификатор");
        return false;
    }

    SyntaxNode* varListNode = createNode("VarList", "");
    descrNode->children.push_back(varListNode);

    if (!parseVarList(varListNode))
    {
        return false;
    }

    if (currentToken.type != SEMICOLON)
    {
        reportError("точка с запятой ;");
        return false;
    }

    SyntaxNode* semicolonNode = createNode(";", "");
    descrNode->children.push_back(semicolonNode);

    nextToken();

    return true;
}

bool Parser::parseDescriptions(SyntaxNode* parent)
{
    SyntaxNode* descriptionsNode = createNode("Descriptions", "");
    parent->children.push_back(descriptionsNode);

    if (currentToken.type != KEYWORD ||
        (std::strcmp(currentToken.text, "int") != 0 &&
            std::strcmp(currentToken.text, "double") != 0))
    {
        reportError("объявление переменной типа int или double");
        return false;
    }

    while (currentToken.type == KEYWORD &&
        (std::strcmp(currentToken.text, "int") == 0 ||
            std::strcmp(currentToken.text, "double") == 0))
    {
        if (!parseDescr(descriptionsNode))
        {
            synchronizeDescription();
        }

        if (currentToken.type == KEYWORD &&
            (std::strcmp(currentToken.text, "int") == 0 ||
                std::strcmp(currentToken.text, "double") == 0))
        {
            SyntaxNode* nextDescriptionsNode = createNode("Descriptions", "");
            descriptionsNode->children.push_back(nextDescriptionsNode);
            descriptionsNode = nextDescriptionsNode;
        }
    }

    return true;
}

bool Parser::parseConst(SyntaxNode* parent)
{
    if (currentToken.type != INTEGER_NUMBER &&
        currentToken.type != DOUBLE_NUMBER)
    {
        reportError("числовая константа");
        return false;
    }

    SyntaxNode* constNode = createNode("Const", currentToken.text);
    parent->children.push_back(constNode);

    nextToken();

    return true;
}

bool Parser::parseSimpleExpr(SyntaxNode* parent)
{
    if (currentToken.type != IDENTIFIER &&
        currentToken.type != INTEGER_NUMBER &&
        currentToken.type != DOUBLE_NUMBER &&
        currentToken.type != LEFT_PAREN)
    {
        reportError("простое выражение");
        return false;
    }

    SyntaxNode* simpleExprNode = createNode("SimpleExpr", "");
    parent->children.push_back(simpleExprNode);

    if (currentToken.type == IDENTIFIER)
    {
        return parseId(simpleExprNode);
    }

    if (currentToken.type == INTEGER_NUMBER ||
        currentToken.type == DOUBLE_NUMBER)
    {
        return parseConst(simpleExprNode);
    }

    if (currentToken.type == LEFT_PAREN)
    {
        SyntaxNode* leftParenNode = createNode("(", "");
        simpleExprNode->children.push_back(leftParenNode);

        nextToken();

        if (!parseExpr(simpleExprNode))
        {
            return false;
        }

        if (currentToken.type != RIGHT_PAREN)
        {
            reportError("закрывающая скобка )");
            return false;
        }

        SyntaxNode* rightParenNode = createNode(")", "");
        simpleExprNode->children.push_back(rightParenNode);

        nextToken();

        return true;
    }

    return false;
}

bool Parser::parseTerm(SyntaxNode* parent)
{
    if (currentToken.type != IDENTIFIER &&
        currentToken.type != INTEGER_NUMBER &&
        currentToken.type != DOUBLE_NUMBER &&
        currentToken.type != LEFT_PAREN)
    {
        reportError("простое выражение");
        return false;
    }

    SyntaxNode* termNode = createNode("Term", "");
    parent->children.push_back(termNode);

    if (!parseSimpleExpr(termNode))
    {
        return false;
    }

    if (currentToken.type == MULTIPLY ||
        currentToken.type == DIVIDE)
    {
        SyntaxNode* operatorNode;

        if (currentToken.type == MULTIPLY)
        {
            operatorNode = createNode("*", "");
        }
        else
        {
            operatorNode = createNode("/", "");
        }

        termNode->children.push_back(operatorNode);

        nextToken();

        if (!parseTerm(termNode))
        {
            return false;
        }
    }

    return true;
}

bool Parser::parseExpr(SyntaxNode* parent)
{
    if (currentToken.type != IDENTIFIER &&
        currentToken.type != INTEGER_NUMBER &&
        currentToken.type != DOUBLE_NUMBER &&
        currentToken.type != LEFT_PAREN)
    {
        reportError("простое выражение");
        return false;
    }

    SyntaxNode* exprNode = createNode("Expr", "");
    parent->children.push_back(exprNode);

    if (!parseTerm(exprNode))
    {
        return false;
    }

    if (currentToken.type == PLUS || currentToken.type == MINUS)
    {
        SyntaxNode* operatorNode;

        if (currentToken.type == PLUS)
        {
            operatorNode = createNode("+", "");
        }
        else
        {
            operatorNode = createNode("-", "");
        }

        exprNode->children.push_back(operatorNode);

        nextToken();

        if (!parseExpr(exprNode))
        {
            return false;
        }
    }

    return true;
}

bool Parser::parseOp(SyntaxNode* parent)
{
    if (currentToken.type != IDENTIFIER)
    {
        reportError("идентификатор");
        return false;
    }

    SyntaxNode* opNode = createNode("Op", "");
    parent->children.push_back(opNode);

    if (!parseId(opNode))
    {
        return false;
    }

    if (currentToken.type != ASSIGN)
    {
        reportError("знак присваивания =");
        return false;
    }

    SyntaxNode* assignNode = createNode("=", "");
    opNode->children.push_back(assignNode);

    nextToken();

    if (currentToken.type != IDENTIFIER &&
        currentToken.type != INTEGER_NUMBER &&
        currentToken.type != DOUBLE_NUMBER &&
        currentToken.type != LEFT_PAREN)
    {
        reportError("простое выражение");
        return false;
    }

    if (!parseExpr(opNode))
    {
        return false;
    }

    if (currentToken.type != SEMICOLON)
    {
        reportError("точка с запятой ;");
        return false;
    }

    SyntaxNode* semicolonNode = createNode(";", "");
    opNode->children.push_back(semicolonNode);

    nextToken();

    return true;
}

bool Parser::parseOperators(SyntaxNode* parent)
{
    SyntaxNode* operatorsNode = createNode("Operators", "");
    parent->children.push_back(operatorsNode);

    if (currentToken.type != IDENTIFIER)
    {
        reportError("оператор присваивания");
        return false;
    }

    while (currentToken.type != END_OF_FILE &&
        currentToken.type != RIGHT_BRACE &&
        !(currentToken.type == KEYWORD &&
            std::strcmp(currentToken.text, "return") == 0))
    {
        if (currentToken.type == IDENTIFIER)
        {
            if (!parseOp(operatorsNode))
            {
                synchronizeOperator();
            }
        }
        else
        {
            reportError("оператор присваивания");
            synchronizeOperator();
        }

        if (currentToken.type == IDENTIFIER)
        {
            SyntaxNode* nextOperatorsNode = createNode("Operators", "");
            operatorsNode->children.push_back(nextOperatorsNode);
            operatorsNode = nextOperatorsNode;
        }
    }

    return true;
}

bool Parser::parseEnd(SyntaxNode* parent)
{
    SyntaxNode* endNode = createNode("End", "");
    parent->children.push_back(endNode);

    if (currentToken.type != KEYWORD ||
        std::strcmp(currentToken.text, "return") != 0)
    {
        reportError("ключевое слово return");
        return false;
    }

    SyntaxNode* returnNode = createNode("return", "");
    endNode->children.push_back(returnNode);

    nextToken();

    bool correctId = parseId(endNode);

    if (!correctId)
    {
        while (currentToken.type != SEMICOLON &&
            currentToken.type != RIGHT_BRACE &&
            currentToken.type != END_OF_FILE)
        {
            nextToken();
        }
    }

    if (currentToken.type != SEMICOLON)
    {
        reportError("точка с запятой ;");

        while (currentToken.type != SEMICOLON &&
            currentToken.type != RIGHT_BRACE &&
            currentToken.type != END_OF_FILE)
        {
            nextToken();
        }
    }

    if (currentToken.type == SEMICOLON)
    {
        SyntaxNode* semicolonNode = createNode(";", "");
        endNode->children.push_back(semicolonNode);

        nextToken();
    }

    if (currentToken.type != RIGHT_BRACE)
    {
        reportError("закрывающая фигурная скобка }");

        while (currentToken.type != RIGHT_BRACE &&
            currentToken.type != END_OF_FILE)
        {
            nextToken();
        }
    }

    if (currentToken.type == RIGHT_BRACE)
    {
        SyntaxNode* rightBraceNode = createNode("}", "");
        endNode->children.push_back(rightBraceNode);

        nextToken();
    }

    return correctId;
}

SyntaxNode* Parser::getRoot() const
{
    return root;
}