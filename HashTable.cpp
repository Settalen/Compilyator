#include "HashTable.h"
#include <iostream>

HashTable::HashTable()
{
    size = 100;
    count = 0;

    for (int i = 0; i < size; ++i)
    {
        table[i].occupied = false;
    }
}

int HashTable::hashFunction(const char text[])
{
    int sum = 0;

    for (int i = 0; text[i] != '\0'; ++i)
    {
        sum += text[i];
    }

    return sum % size;
}

bool HashTable::insert(const char text[], TokenType type)
{
    int index = hashFunction(text);
    int start = index;

    while (table[index].occupied)
    {
        int i = 0;

        while (table[index].text[i] == text[i] && text[i] != '\0')
        {
            ++i;
        }

        if (table[index].text[i] == '\0' && text[i] == '\0')
        {
            return true;
        }

        index = (index + 1) % size;

        if (index == start)
        {
            return false;
        }
    }

    int i = 0;

    while (text[i] != '\0')
    {
        table[index].text[i] = text[i];
        ++i;
    }

    table[index].text[i] = '\0';
    table[index].type = type;
    table[index].occupied = true;
    count++;

    return true;
}

void HashTable::printTable()
{
    std::cout << "Тип лексемы | Лексема | Индекс в хеш-таблице" << std::endl;
    
    for (int i = 0; i < size; ++i)
    {
        if (table[i].occupied)
        {
            const char* typeName;

            switch (table[i].type)
            {
                case KEYWORD:
                    typeName = "KEYWORD";
                    break;

                case IDENTIFIER:
                    typeName = "IDENTIFIER";
                    break;

                case INTEGER_NUMBER:
                    typeName = "INTEGER_NUMBER";
                    break;

                case DOUBLE_NUMBER:
                    typeName = "DOUBLE_NUMBER";
                    break;

                case ASSIGN:
                    typeName = "ASSIGN";
                    break;

                case PLUS:
                    typeName = "PLUS";
                    break;

                case MINUS:
                    typeName = "MINUS";
                    break;

                case MULTIPLY:
                    typeName = "MULTIPLY";
                    break;

                case DIVIDE:
                    typeName = "DIVIDE";
                    break;

                case LEFT_PAREN:
                    typeName = "LEFT_PAREN";
                    break;

                case RIGHT_PAREN:
                    typeName = "RIGHT_PAREN";
                    break;

                case LEFT_BRACE:
                    typeName = "LEFT_BRACE";
                    break;

                case RIGHT_BRACE:
                    typeName = "RIGHT_BRACE";
                    break;

                case COMMA:
                    typeName = "COMMA";
                    break;

                case SEMICOLON:
                    typeName = "SEMICOLON";
                    break;

                case INVALID:
                    typeName = "INVALID";
                    break;

                case END_OF_FILE:
                    typeName = "END_OF_FILE";
                    break;

                default:
                    typeName = "UNKNOWN";
                    break;
            }

            std::cout << typeName << " | " << table[i].text << " | " << i << std::endl;
        }
    }
}