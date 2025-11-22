#ifndef SLR_H
#define SLR_H

#include "Grammar.h"
#include "AutomatoGramatica.h"
#include <map>
#include <vector>
using namespace std;

class SLR {
public:
    Grammar gramatica;
    automatoGramatica automato;
    map<Regra, int> mapaRegraInt;
    map<estadoAutomatoGramatica, int> mapaEstadoAutomatoGramaticaInt;
    // 0, any = rejeita; 1,n = sn; 2,n = rn, 3,n = GOTO N e 4,any = A
    vector<map<string, pair<int, int>>> tabelaSLR;
    
    SLR(automatoGramatica aut, Grammar grama);
    
    void imprimirRegras();
    void imprimirTabela();
};

#endif