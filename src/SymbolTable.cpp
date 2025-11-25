// SymbolTable.cpp
#include "SymbolTable.h"
#include <iostream>

SymbolTable::SymbolTable() {}

void SymbolTable::addReservedWords(const vector<string>& reservedWords) {
    for (const auto& word : reservedWords) {
        table.push_back({word, "PR"});
    }
}

bool SymbolTable::isReservedWord(std::string word) {
    for (const auto& item : table) {
        if (item.first == word) return true;
    }
    return false;
}

void SymbolTable::addToken(std::string tokenName) {
    if (!isReservedWord(tokenName)) {
        int line = table.size();
        table.push_back({tokenName, to_string(line)});
    }
}

void SymbolTable::printTable() {
    cout << "=== TABELA DE SIMBOLOS ===" << endl;
    for (size_t i = 0; i < table.size(); i++) {
        cout << '<' << table[i].first << ", " << table[i].second << '>' << endl;
    }
}