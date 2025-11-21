#ifndef GRAMMAR_H
#define GRAMMAR_H

#include "Regra.h"
#include <set>
#include <map>
#include <vector>
#include <string>
using namespace std;

class Grammar {
public:
    set<string> terminais;
    set<string> interminais;
    set<string> anulavelSet;
    
    vector<Regra> regras;
    map<string, set<string>> firstSet, followSet;
    map<string, vector<Regra>> mapaSimRegras;
    map<string, vector<Regra>> mapaSimRegrasLeft;
    Regra start;
    
    Grammar();
    Grammar(string textoRegras, bool extendida = 0);
    
    void first();
    void follow();
    void anulavel();
    void printRelatorio();
    
private:
    bool dfsAnulavel(string simbolo, map<string, bool> &visitados);
    bool dfsFirst(string simbolo, map<string, bool> &visitado);
    bool dfsFollow(string simbolo, map<string, bool> visitado);
};

#endif