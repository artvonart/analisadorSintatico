#ifndef LR0_H
#define LR0_H

#include "Grammar.h"
#include "AutomatoGramatica.h"
#include <map>
#include <vector>
using namespace std;

class LR0 {
public:
    Grammar gramatica;
    automatoGramatica automato;
    map<Regra, int> mapaRegraInt;
    map<estadoAutomatoGramatica, int> mapaEstadoAutomatoGramaticaInt;
    // 0, any = rejeita; 1,n = sn; 2,n = rn, 3,n = GOTO N e 4,any = A
    vector<map<string, pair<int, int>>> tabelaLR0;
    
    LR0(automatoGramatica aut, Grammar grama);
    
    void imprimirRegras();
    void imprimirTabela();
};

#endif