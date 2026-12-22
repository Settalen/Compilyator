#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "Token.h"

class HashTable
{
private:
    struct Entry
    {
        char text[100];
        TokenType type;
        bool occupied;
    };

	int size;
	int count;
    Entry table[100];

    int hashFunction(const char text[]);

public:
    HashTable();
    bool insert(const char text[], TokenType type);

    void printTable();
};

#endif