#include <fstream>
#include "Parser.h"
#include <iostream>
#include <fstream>
#include <vector>
#include "HashTable.h"
#include "Lexer.h"
#include "SemanticAnalyzer.h"

const char* getTokenTypeName(TokenType type)
{
    switch (type)
    {
    case KEYWORD: return "KEYWORD";
    case IDENTIFIER: return "IDENTIFIER";
    case INTEGER_NUMBER: return "INTEGER_NUMBER";
    case DOUBLE_NUMBER: return "DOUBLE_NUMBER";
    case ASSIGN: return "ASSIGN";
    case PLUS: return "PLUS";
    case MINUS: return "MINUS";
    case MULTIPLY: return "MULTIPLY";
    case DIVIDE: return "DIVIDE";
    case LEFT_PAREN: return "LEFT_PAREN";
    case RIGHT_PAREN: return "RIGHT_PAREN";
    case LEFT_BRACE: return "LEFT_BRACE";
    case RIGHT_BRACE: return "RIGHT_BRACE";
    case COMMA: return "COMMA";
    case SEMICOLON: return "SEMICOLON";
    case INVALID: return "INVALID";
    case END_OF_FILE: return "END_OF_FILE";
    }

    return "UNKNOWN";
}

int main()
{
    setlocale(LC_ALL, "Russian");
    std::ifstream file("input.txt");

    if (!file.is_open())
    {
        std::cout << "Не удалось открыть файл" << std::endl;
        return 1;
    }

    char source[1000];

    int i = 0;

    while (i < 999 && file.get(source[i]))
    {
        ++i;
    }

    source[i] = '\0';
    file.close();

    Lexer lexer(source);

    HashTable table;

    std::vector<Token> tokens;

    Token token = lexer.getNextToken();

    while (token.type != END_OF_FILE)
    {
        if (token.type == INVALID)
        {
            std::cout << "Ошибка: недопустимый символ ";
            std::cout << token.text;
            std::cout << ", строка " << token.line;
            std::cout << ", столбец " << token.column << std::endl;
        }
        else
        {
            std::cout << token.text << " - ";
            std::cout << getTokenTypeName(token.type) << std::endl;
        }

        if (!table.insert(token.text, token.type))
        {
            std::cout << "Ошибка: хеш-таблица заполнена" << std::endl;
        }

        tokens.push_back(token);

        token = lexer.getNextToken();
    }

    tokens.push_back(token);

    table.printTable();

    std::cout << std::endl;
    std::cout << "Начинаем синтаксический анализ..." << std::endl;

    Lexer parserLexer(source);
    Parser parser(parserLexer);

    bool result = parser.parse();

    parser.printSyntaxTree("syntax_tree.txt");

    if (!result)
    {
        std::cout << "Обнаружены синтаксические ошибки:" << std::endl;
        parser.printErrors();

        std::ofstream file("postfix.txt");
        file.close();
    }
    else
    {
        std::cout << "Синтаксический анализ завершен успешно!" << std::endl;

        std::cout << "\nНачинаем семантический анализ...\n";

        SemanticAnalyzer semanticAnalyzer(parser.getRoot());

        bool semanticResult = semanticAnalyzer.analyze();

        semanticAnalyzer.printErrors("semantic_errors.txt");

        if (semanticResult)
        {
            std::cout << "Семантических ошибок не обнаружено.\n";

            semanticAnalyzer.printPostfix("postfix.txt");
        }
        else
        {
            std::cout << "Обнаружены семантические ошибки.\n";

            std::ofstream file("postfix.txt");
            file.close();
        }
    }

    std::cout << "Синтаксическое дерево сохранено в файл syntax_tree.txt"
        << std::endl;

    return 0;
}
