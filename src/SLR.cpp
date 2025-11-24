#include "SLR.h"
#include <iostream>
#include <iomanip>
using namespace std;

SLR::SLR(automatoGramatica aut, Grammar grama) {
    gramatica = grama;
    automato = aut;
    
    auto contR = 0;
    for(auto regra : gramatica.regras) {
        mapaRegraInt[regra] = contR++;
    }
    
    auto contEstado = 0;
    for(auto estado : automato.estadosSet) {
        mapaEstadoAutomatoGramaticaInt[estado] = contEstado++;
    }
    
    tabelaSLR = vector<map<string, pair<int,int>>>(contEstado);
    
    for(auto estado : automato.estadosSet) {
        int estadoReduce = 0;
        for(auto [regra, cont] : estado) {
            if(regra.right.size() == cont) {
                if(regra.left == gramatica.start.left && 
                   regra.right == gramatica.start.right) {
                    tabelaSLR[mapaEstadoAutomatoGramaticaInt[estado]]["$"] = {4, 0};
                }
                else {
                    for(auto simboloTerminal : gramatica.terminais) {
                        if(gramatica.followSet[regra.left].find(simboloTerminal)
                            !=gramatica.followSet[regra.left].end())
                                tabelaSLR[mapaEstadoAutomatoGramaticaInt[estado]][simboloTerminal] = 
                                    {2, mapaRegraInt[regra]};
                    }
                    if(gramatica.followSet[regra.left].find("$")
                        !=gramatica.followSet[regra.left].end())
                            tabelaSLR[mapaEstadoAutomatoGramaticaInt[estado]]["$"] = 
                                {2, mapaRegraInt[regra]};
                }
                estadoReduce = 1;
                break;
            }
        }
        
        if(!estadoReduce) {
            for(auto [string, nextEstado] : automato.adjMap[estado]) {
                if(gramatica.interminais.find(string) != gramatica.interminais.end()) {
                    tabelaSLR[mapaEstadoAutomatoGramaticaInt[estado]][string] = 
                        {3, mapaEstadoAutomatoGramaticaInt[nextEstado]};
                }
                else {
                    tabelaSLR[mapaEstadoAutomatoGramaticaInt[estado]][string] = 
                        {1, mapaEstadoAutomatoGramaticaInt[nextEstado]};
                }
            }
        }
    }
}

void SLR::imprimirRegras() {
    cout << "\n--- Mapeamento de Regras (ID -> Regra) ---\n";
    map<int, string> regrasOrdenadas;
    
    for(auto [regra, id] : mapaRegraInt) {
        string s = regra.left + " -> ";
        for(auto str : regra.right) s += str + " ";
        regrasOrdenadas[id] = s;
    }
    
    for(auto [id, str] : regrasOrdenadas) {
        cout << "r" << id << ": " << str << "\n";
    }
    cout << "------------------------------------------\n";
}

void SLR::imprimirTabela() {
    cout << "\n=== TABELA DE PARSING SLR ===\n";
    
    set<string> colsTerminais = gramatica.terminais;
    colsTerminais.insert("$");
    set<string> colsNaoTerminais = gramatica.interminais;
    
    int w = 10;
    
    cout << left << setw(6) << "Est" << "|";
    for(auto t : colsTerminais) cout << setw(w) << t << "|";
    for(auto nt : colsNaoTerminais) cout << setw(w) << nt << "|";
    cout << "\n";
    
    string linhaSep(6 + (colsTerminais.size() + colsNaoTerminais.size()) * (w + 1), '-');
    cout << linhaSep << "\n";
    
    for(int i = 0; i < tabelaSLR.size(); i++) {
        cout << left << setw(6) << i << "|";
        
        for(auto t : colsTerminais) {
            string celula = "";
            if(tabelaSLR[i].count(t)) {
                pair<int, int> acao = tabelaSLR[i][t];
                int tipo = acao.first;
                int valor = acao.second;
                
                if(tipo == 1) celula = "s" + to_string(valor);
                else if(tipo == 2) celula = "r" + to_string(valor);
                else if(tipo == 3) celula = "g" + to_string(valor);
                else if(tipo == 4) celula = "acc";
            }
            cout << setw(w) << celula << "|";
        }
        
        for(auto nt : colsNaoTerminais) {
            string celula = "";
            if(tabelaSLR[i].count(nt)) {
                pair<int, int> acao = tabelaSLR[i][nt];
                celula = to_string(acao.second);
            }
            cout << setw(w) << celula << "|";
        }
        cout << "\n";
    }
    
    cout << "Legenda: sN = Shift para estado N, rN = Reduce pela regra N, acc = Aceita\n";
    cout << "===============================\n";
}