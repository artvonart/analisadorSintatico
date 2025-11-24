#include "Grammar.h"
#include <iostream>
using namespace std;

Grammar::Grammar() {}

Grammar::Grammar(string textoRegras, bool extendida) {
    string atual = "";
    
    for(auto x : textoRegras) {
        if(x == '\n') {
            auto regraAtual = Regra(atual);
            if(extendida) {
                extendida = 0;
                auto exten = "#START/" + regraAtual.left;
                regras.push_back(Regra(exten));
            }
            regras.push_back(regraAtual);
            atual = "";
        }
        else {
            atual += x;
        }
    }
    
    if (atual != "") {
        auto regraAtual = Regra(atual);
        regras.push_back(regraAtual);
    }
    
    for(auto regra : regras) {
        for(auto simTermina : regra.getTerminais()) {
            terminais.insert(simTermina);
        }
        for(auto simNTermina : regra.getInterminais()) { 
            interminais.insert(simNTermina);
        }
        for(auto simNTermina : regra.getInterminaisR()) { 
            mapaSimRegrasLeft[simNTermina].push_back(regra);
        }
        mapaSimRegras[regra.left].push_back(regra);
    }
    
    anulavel();
    first();
    follow();
    start = regras[0];
}

void Grammar::first() {
    for(auto simboloNTermianis : interminais) {
        map<string, bool> visitados;
        dfsFirst(simboloNTermianis, visitados);
    }
}

void Grammar::follow() {
    followSet[regras[0].left].insert("$");
    for(auto simboloNTermianis : interminais) {
        map<string, bool> visitados;
        dfsFollow(simboloNTermianis, visitados);
    }
}

void Grammar::anulavel() {
    map<string, bool> visitados;
    for(auto simboloNTermianis : interminais) {
        dfsAnulavel(simboloNTermianis, visitados);
    }
}

bool Grammar::dfsAnulavel(string simbolo, map<string, bool> &visitados) {
    if(visitados[simbolo]) return anulavelSet.count(simbolo); 
    visitados[simbolo] = 1;
    
    if(anulavelSet.find(simbolo) != anulavelSet.end()) {
        return true;
    }
    
    auto regrasSimAtual = mapaSimRegras[simbolo];
    for(auto regra : regrasSimAtual) {
        if(regra.right.size() == 0) {
            anulavelSet.insert(simbolo);
            return true;
        }
        
        auto ehAnulavel = 1;
        for(auto simbolosRegraAtual : regra.right) {
            if(simbolosRegraAtual[0] == '&') {
                ehAnulavel = false;
                break;
            }
            else if(!visitados[simbolosRegraAtual]) {
                if(anulavelSet.find(simbolosRegraAtual) != anulavelSet.end()) {
                    continue;
                }
                else {
                    ehAnulavel &= dfsAnulavel(simbolosRegraAtual, visitados);
                }
            }
            else if(anulavelSet.find(simbolosRegraAtual) != anulavelSet.end()) {
                continue;
            }
            else {
                ehAnulavel = 0;
            }
        }
        
        if(ehAnulavel) {
            anulavelSet.insert(simbolo);
            return true;
        }
    }
    return false;
}

bool Grammar::dfsFirst(string simbolo, map<string, bool> &visitado) {
    if(visitado[simbolo] == 1) return 1;
    visitado[simbolo] = 1;
    
    for(auto regraAtual : mapaSimRegras[simbolo]) {
        for(auto simbAtual : regraAtual.right) {
            if(simbAtual[0] == '&') {
                firstSet[simbolo].insert(simbAtual);
            }
            else {
                dfsFirst(simbAtual, visitado);
                for(auto a : firstSet[simbAtual]) {
                    firstSet[simbolo].insert(a);
                }
            }
            
            if(anulavelSet.find(simbAtual) == anulavelSet.end()) {
                break;
            }
        }
    }
    return 1;
}

bool Grammar::dfsFollow(string simbolo, map<string, bool> visitado) {
    if(visitado[simbolo] == 1) return 1;
    visitado[simbolo] = 1;
    
    auto regrasSimAparece = mapaSimRegrasLeft[simbolo];
    
    for(auto regraSimAparece : regrasSimAparece) {
        for(int i = 0; i < regraSimAparece.right.size(); i++) {
            if(regraSimAparece.right[i] == simbolo) {
                for(int j = i + 1; j < regraSimAparece.right.size() + 1; j++) {
                    if(j == regraSimAparece.right.size()) {
                        dfsFollow(regraSimAparece.left, visitado);
                        for(auto a : followSet[regraSimAparece.left]) {
                            followSet[simbolo].insert(a);
                        }
                    }
                    else {
                        if(regraSimAparece.right[j][0] == '&') {
                            followSet[simbolo].insert(regraSimAparece.right[j]);
                        }
                        else {
                            for(auto a : firstSet[regraSimAparece.right[j]]) {
                                followSet[simbolo].insert(a);
                            }
                        }
                        
                        if(anulavelSet.find(regraSimAparece.right[j]) == anulavelSet.end()) {
                            break;
                        }
                    }
                }
            }
        }
    }
    return 1;
}

void Grammar::printRelatorio() {
    cout << "=== RELATORIO DA GRAMATICA ===\n";
    cout << "--- Anulaveis ---\n{ ";
    for(auto s : anulavelSet) cout << s << " ";
    cout << "}\n\n";
    
    cout << "--- First Set ---\n";
    for(auto p : interminais) {
        if(p[0] == '#') {
            cout << p << ": { ";
            for(auto f : firstSet[p]) cout << f << " ";
            cout << "}\n";
        }
    }
    
    cout << "\n--- Follow Set ---\n";
    for(auto p : interminais) {
        if(p[0] == '#') {
            cout << p << ": { ";
            for(auto f : followSet[p]) cout << f << " ";
            cout << "}\n";
        }
    }
    cout << "==============================\n\n";
}