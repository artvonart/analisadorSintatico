// SymbolTable.h
#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <vector>
#include <string>
#include <unordered_map>

using namespace std;

class SymbolTable {
private:
    vector<pair<string, string>> table; // <lexema, PR ou linha>
    
public:
    SymbolTable();
    void addReservedWords(const vector<string>& reservedWords);
    bool isReservedWord(std::string word);
    void addToken(std::string tokenName);
    void printTable();
};

#endif