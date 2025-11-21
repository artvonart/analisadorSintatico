#include "Utils.h"

void printSet(string nome, set<string> s) {
    cout << nome << ": { ";
    for(auto el : s) cout << el << " ";
    cout << "}\n";
}

ostream& operator<<(ostream& os, const vector<string>& v) {
    os << "[ ";
    for (const auto& s : v) os << s << " ";
    os << "]";
    return os;
}

ostream& operator<<(ostream& os, const set<string>& s) {
    os << "{ ";
    for (const auto& el : s) os << el << " ";
    os << "}";
    return os;
}

void assertSet(string nome, set<string> obtido, set<string> esperado) {
    cout << ">> Testando " << nome << ":\n";
    bool equal = (obtido == esperado);
    
    if(equal) {
        cout << "   [OK] Sucesso.\n";
    } else {
        cout << "   [ERRO] Divergencia!\n";
        cout << "   Valor esperado: " << esperado << "\n";
        cout << "   Valor obtido:   " << obtido << "\n";
    }
    cout << "--------------------------------------------------\n";
}