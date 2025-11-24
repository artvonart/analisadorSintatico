#include "AutomatoGramatica.h"
#include <iostream>
using namespace std;

automatoGramatica::automatoGramatica() {}

automatoGramatica::automatoGramatica(Grammar gramatica) {
    gramaticaBase = gramatica;
    auto primeiraRegra = gramatica.regras[0];
    start = fechamento({{primeiraRegra, 0}});
    
    set<estadoAutomatoGramatica> vistos;
    queue<estadoAutomatoGramatica> q;
    q.push(start);
    vistos.insert(start);
    estadosSet.insert(start);
    
    while(!q.empty()) {
        auto atual = q.front();
        q.pop();
        auto succ = geraSucessores(atual);
        
        for(auto succCand : succ) {
            if(vistos.find(succCand) == vistos.end()) {
                q.push(succCand);
                vistos.insert(succCand);
                estadosSet.insert(succCand);
            }
        }
    }
}

estadoAutomatoGramatica automatoGramatica::fechamento(pair<Regra, int> parRegraPos) {
    auto regra = parRegraPos.first;
    auto pos = parRegraPos.second;
    estadoAutomatoGramatica res = {parRegraPos};
    
    if(pos == regra.right.size()) {
        return {parRegraPos};
    }
    else {
        for(auto regraAdd : gramaticaBase.mapaSimRegras[regra.right[pos]]) {
            res.insert({regraAdd, 0});
        }
    }
    return res;
}

estadoAutomatoGramatica automatoGramatica::fechamento(estadoAutomatoGramatica estados) {
    estadoAutomatoGramatica res = estados;
    int lastSize = 0;
    
    while(lastSize < res.size()) {
        lastSize = res.size();
        for(auto x : estados) {
            auto resParc = fechamento(x);
            for(auto y : resParc) {
                res.insert(y);
            }
        }
        estados = res;
    }
    return res;
}

set<estadoAutomatoGramatica> automatoGramatica::geraSucessores(estadoAutomatoGramatica estado) {
    set<estadoAutomatoGramatica> res;
    map<string, estadoAutomatoGramatica> transicoes;
    
    for(auto [regra, pos] : estado) {
        if(pos < regra.right.size()) {
            string simbolo = regra.right[pos];
            transicoes[simbolo].insert({regra, pos + 1});
        }
    }
    
    for(auto [simbolo, kernel] : transicoes) {
        estadoAutomatoGramatica proxEstado = fechamento(kernel);
        adjMap[estado][simbolo] = proxEstado;
        res.insert(proxEstado);
    }
    
    return res;
}

void automatoGramatica::imprimirAutomato() {
    cout << "\n=== VISUALIZACAO DO AUTOMATO ===\n";
    
    map<estadoAutomatoGramatica, int> ids;
    int id = 0;
    for(auto e : estadosSet) ids[e] = id++;
    
    for(auto estado : estadosSet) {
        int estadoID = ids[estado];
        cout << "--------------------------------------------------\n";
        cout << "ESTADO " << estadoID << ":\n";
        
        for(auto [regra, pos] : estado) {
            cout << "  " << regra.left << " -> ";
            for(int i = 0; i < regra.right.size(); i++) {
                if(i == pos) cout << ". ";
                cout << regra.right[i] << " ";
            }
            if(pos == regra.right.size()) cout << ".";
            cout << "\n";
        }
        
        if(adjMap.count(estado)) {
            cout << "  Transicoes:\n";
            for(auto [simbolo, proxEstado] : adjMap[estado]) {
                cout << "    --(" << simbolo << ")--> Estado " << ids[proxEstado] << "\n";
            }
        } else {
            cout << "  (Sem transicoes)\n";
        }
    }
    cout << "--------------------------------------------------\n";
    cout << "Total de Estados: " << estadosSet.size() << "\n\n";
}