#include "SemanticAnalyzer.h"
#include <fstream>

SemanticAnalyzer::SemanticAnalyzer(SyntaxNode* syntaxRoot)
{
    root = syntaxRoot;
}

bool SemanticAnalyzer::isDeclared(const std::string& name)
{
    for (int i = 0; i < variables.size(); i++)
    {
        if (variables[i].name == name)
        {
            return true;
        }
    }

    return false;
}

std::string SemanticAnalyzer::getVariableType(const std::string& name)
{
    for (int i = 0; i < variables.size(); i++)
    {
        if (variables[i].name == name)
        {
            return variables[i].type;
        }
    }

    return "";
}

std::string SemanticAnalyzer::getExpressionType(SyntaxNode* node)
{
    if (node == nullptr)
    {
        return "";
    }

    if (node->name == "Id")
    {
        std::string type = getVariableType(node->value);

        if (type == "")
        {
            return "UNKNOWN";
        }

        return type;
    }

    if (node->name == "Const")
    {
        if (node->value.find('.') != std::string::npos)
        {
            return "double";
        }

        return "int";
    }

    if (node->name == "SimpleExpr")
    {
        for (int i = 0; i < node->children.size(); i++)
        {
            std::string type = getExpressionType(node->children[i]);

            if (type != "")
            {
                return type;
            }
        }
    }

    if (node->name == "Expr" ||
        node->name == "Term")
    {
        std::string resultType = "";

        for (int i = 0; i < node->children.size(); i++)
        {
            std::string currentType = getExpressionType(node->children[i]);

            if (currentType == "")
            {
                continue;
            }

            if (currentType == "ERROR")
            {
                return "ERROR";
            }
            else if (currentType == "UNKNOWN")
            {
                if (resultType == "")
                {
                    resultType = "UNKNOWN";
                }
            }
            else if (resultType == "")
            {
                resultType = currentType;
            }
            else if (resultType != "UNKNOWN" &&
                resultType != currentType)
            {
                return "ERROR";
            }
            else if (resultType == "UNKNOWN")
            {
                resultType = currentType;
            }
        }

        return resultType;
    }

    return "";
}

void SemanticAnalyzer::checkAssignments(SyntaxNode* node)
{
    if (node == nullptr)
    {
        return;
    }

    if (node->name == "Op")
    {
        SyntaxNode* leftId = nullptr;
        SyntaxNode* expression = nullptr;

        for (int i = 0; i < node->children.size(); i++)
        {
            if (node->children[i]->name == "Id")
            {
                leftId = node->children[i];
            }

            if (node->children[i]->name == "Expr")
            {
                expression = node->children[i];
            }
        }

        if (leftId != nullptr && expression != nullptr)
        {
            std::string variableType = getVariableType(leftId->value);
            std::string expressionType = getExpressionType(expression);

            if (variableType != "" && expressionType != "")
            {
                if (expressionType == "ERROR")
                {
                    errors.push_back(
                        "Ошибка: в выражении используются операнды разных типов. Строка " +
                        std::to_string(expression->line) +
                        ", столбец " +
                        std::to_string(expression->column)
                    );
                }
                else if (expressionType != "UNKNOWN" &&
                    variableType != expressionType)
                {
                    errors.push_back(
                        "Ошибка: несовместимые типы при присваивании переменной '" +
                        leftId->value + "'. Тип переменной: " +
                        variableType + ", тип выражения: " +
                        expressionType + ". Строка " +
                        std::to_string(leftId->line) +
                        ", столбец " +
                        std::to_string(leftId->column)
                    );
                }
            }
        }
    }

    for (int i = 0; i < node->children.size(); i++)
    {
        checkAssignments(node->children[i]);
    }
}

void SemanticAnalyzer::checkReturnType(SyntaxNode* node)
{
    if (node == nullptr)
    {
        return;
    }

    if (node->name == "Function")
    {
        SyntaxNode* beginNode = nullptr;
        SyntaxNode* endNode = nullptr;

        for (int i = 0; i < node->children.size(); i++)
        {
            if (node->children[i]->name == "Begin")
            {
                beginNode = node->children[i];
            }

            if (node->children[i]->name == "End")
            {
                endNode = node->children[i];
            }
        }

        std::string functionType = "";
        SyntaxNode* returnId = nullptr;

        if (beginNode != nullptr)
        {
            for (int i = 0; i < beginNode->children.size(); i++)
            {
                if (beginNode->children[i]->name == "Type")
                {
                    functionType = beginNode->children[i]->value;
                }
            }
        }

        if (endNode != nullptr)
        {
            for (int i = 0; i < endNode->children.size(); i++)
            {
                if (endNode->children[i]->name == "Id")
                {
                    returnId = endNode->children[i];
                }
            }
        }

        if (functionType != "" && returnId != nullptr)
        {
            std::string returnType = getVariableType(returnId->value);

            if (returnType != "" && returnType != functionType)
            {
                errors.push_back(
                    "Ошибка: тип возвращаемого значения не совпадает с типом функции. Тип функции: " +
                    functionType + ", тип переменной: " +
                    returnType + ". Строка " +
                    std::to_string(returnId->line) +
                    ", столбец " +
                    std::to_string(returnId->column)
                );
            }
        }
    }

    for (int i = 0; i < node->children.size(); i++)
    {
        checkReturnType(node->children[i]);
    }
}

void SemanticAnalyzer::generatePostfix(
    SyntaxNode* node,
    std::vector<std::string>& output)
{
    if (node == nullptr)
    {
        return;
    }

    if (node->name == "Function")
    {
        for (int i = 0; i < node->children.size(); i++)
        {
            generatePostfix(node->children[i], output);
        }

        output.push_back("FUNCTION_END");
        return;
    }

    if (node->name == "Begin")
    {
        std::string functionType = "";
        std::string functionName = "";

        for (int i = 0; i < node->children.size(); i++)
        {
            if (node->children[i]->name == "Type")
            {
                functionType = node->children[i]->value;
            }

            if (node->children[i]->name == "FunctionName")
            {
                functionName = node->children[i]->value;
            }
        }

        output.push_back(functionType);
        output.push_back(functionName);
        output.push_back("FUNCTION_BEGIN");

        return;
    }

    if (node->name == "Descr")
    {
        std::string variableType = "";
        SyntaxNode* current = nullptr;

        for (int i = 0; i < node->children.size(); i++)
        {
            if (node->children[i]->name == "Type")
            {
                variableType = node->children[i]->value;
            }

            if (node->children[i]->name == "VarList")
            {
                current = node->children[i];
            }
        }

        while (current != nullptr)
        {
            SyntaxNode* next = nullptr;

            for (int i = 0; i < current->children.size(); i++)
            {
                if (current->children[i]->name == "Id")
                {
                    output.push_back(variableType);
                    output.push_back(current->children[i]->value);
                    output.push_back("DECLARE");
                }

                if (current->children[i]->name == "VarList")
                {
                    next = current->children[i];
                }
            }

            current = next;
        }

        return;
    }

    if (node->name == "End")
    {
        for (int i = 0; i < node->children.size(); i++)
        {
            if (node->children[i]->name == "Id")
            {
                output.push_back(node->children[i]->value);
                output.push_back("return");
            }
        }

        return;
    }

    if (node->name == "Op")
    {
        SyntaxNode* leftId = nullptr;
        SyntaxNode* expression = nullptr;

        for (int i = 0; i < node->children.size(); i++)
        {
            if (node->children[i]->name == "Id")
            {
                leftId = node->children[i];
            }

            if (node->children[i]->name == "Expr")
            {
                expression = node->children[i];
            }
        }

        if (leftId != nullptr && expression != nullptr)
        {
            output.push_back(leftId->value);

            generatePostfix(expression, output);

            output.push_back("=");
            output.push_back(";");
        }

        return;
    }

    if (node->name == "Expr" || node->name == "Term")
    {
        std::string operation = "";

        for (int i = 0; i < node->children.size(); i++)
        {
            if (node->children[i]->name == "+" ||
                node->children[i]->name == "-" ||
                node->children[i]->name == "*" ||
                node->children[i]->name == "/")
            {
                operation = node->children[i]->name;
            }
            else
            {
                generatePostfix(node->children[i], output);
            }
        }

        if (operation != "")
        {
            output.push_back(operation);
        }

        return;
    }

    if (node->name == "Id" || node->name == "Const")
    {
        output.push_back(node->value);
        return;
    }

    for (int i = 0; i < node->children.size(); i++)
    {
        generatePostfix(node->children[i], output);
    }
}

void SemanticAnalyzer::printPostfix(const char* fileName)
{
    std::vector<std::string> output;

    generatePostfix(root, output);

    std::ofstream file(fileName);

    if (!file.is_open())
    {
        return;
    }

    for (int i = 0; i < output.size(); i++)
    {
        file << output[i];

        if (output[i] == "FUNCTION_BEGIN" ||
            output[i] == "DECLARE" ||
            output[i] == ";" ||
            output[i] == "return" ||
            output[i] == "FUNCTION_END")
        {
            file << "\n";
        }
        else
        {
            file << " ";
        }
    }

    file.close();
}

void SemanticAnalyzer::collectDeclarations(SyntaxNode* node)
{
    if (node == nullptr)
    {
        return;
    }

    if (node->name == "Descr")
    {
        std::string type;
        SyntaxNode* varList = nullptr;

        for (int i = 0; i < node->children.size(); i++)
        {
            if (node->children[i]->name == "Type")
            {
                type = node->children[i]->value;
            }

            if (node->children[i]->name == "VarList")
            {
                varList = node->children[i];
            }
        }

        SyntaxNode* current = varList;

        while (current != nullptr)
        {
            SyntaxNode* next = nullptr;

            for (int i = 0; i < current->children.size(); i++)
            {
                if (current->children[i]->name == "Id")
                {
                    std::string name = current->children[i]->value;

                    if (isDeclared(name))
                    {
                        errors.push_back(
                            "Ошибка: повторное объявление переменной '" +
                            name + "'. Строка " +
                            std::to_string(current->children[i]->line) +
                            ", столбец " +
                            std::to_string(current->children[i]->column)
                        );
                    }
                    else
                    {
                        Variable variable;

                        variable.name = name;
                        variable.type = type;
                        variable.line = current->children[i]->line;
                        variable.column = current->children[i]->column;

                        variables.push_back(variable);
                    }
                }

                if (current->children[i]->name == "VarList")
                {
                    next = current->children[i];
                }
            }

            current = next;
        }
    }

    for (int i = 0; i < node->children.size(); i++)
    {
        collectDeclarations(node->children[i]);
    }
}

void SemanticAnalyzer::checkIdentifiers(SyntaxNode* node)
{
    if (node == nullptr)
    {
        return;
    }

    if (node->name == "Descr" ||
        node->name == "FunctionName")
    {
        return;
    }

    if (node->name == "Id")
    {
        std::string name = node->value;

        if (!isDeclared(name))
        {
            errors.push_back(
                "Ошибка: переменная '" + name +
                "' не объявлена. Строка " +
                std::to_string(node->line) +
                ", столбец " +
                std::to_string(node->column)
            );
        }
    }

    for (int i = 0; i < node->children.size(); i++)
    {
        checkIdentifiers(node->children[i]);
    }
}

bool SemanticAnalyzer::analyze()
{
    variables.clear();
    errors.clear();

    collectDeclarations(root);
    checkIdentifiers(root);
    checkAssignments(root);
    checkReturnType(root);

    return errors.empty();
}

void SemanticAnalyzer::printErrors(const char* fileName)
{
    std::ofstream file(fileName);

    if (!file.is_open())
    {
        return;
    }

    if (errors.empty())
    {
        file << "Семантических ошибок не обнаружено.\n";
    }
    else
    {
        for (int i = 0; i < errors.size(); i++)
        {
            file << errors[i] << "\n";
        }
    }

    file.close();
}