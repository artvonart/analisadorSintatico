#ifndef AUTOMATO_GRAMATICA_H
#define AUTOMATO_GRAMATICA_H

#include "Grammar.h"
#include "Regra.h"
#include <set>
#include <map>
#include <queue>
using namespace std;

typedef set<pair<Regra, int>> estadoAutomatoGramatica;

class automatoGramatica {
public:
    Grammar gramaticaBase;
    estadoAutomatoGramatica start;
    set<estadoAutomatoGramatica> estadosSet;
    map<estadoAutomatoGramatica, map<string, estadoAutomatoGramatica>> adjMap;
    
    automatoGramatica();
    automatoGramatica(Grammar gramatica);
    
    estadoAutomatoGramatica fechamento(pair<Regra, int> parRegraPos);
    estadoAutomatoGramatica fechamento(estadoAutomatoGramatica estados);
    set<estadoAutomatoGramatica> geraSucessores(estadoAutomatoGramatica estado);
    
    void imprimirAutomato();
};

#endif