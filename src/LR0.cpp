#include "LR0.h"
#include <iostream>
#include <iomanip>
using namespace std;

// Códigos associados a cada operação:
// SHIFT    : 1
// REDUCE   : 2
// GOTO     : 3
// ACCEPT   : 4

LR0::LR0(automatoGramatica aut, Grammar grama) {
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
    
    tabelaLR0 = vector<map<string, pair<int,int>>>(contEstado);
    
    for(auto estado : automato.estadosSet) {
        bool estadoReduce = false;
        for(auto [regra, cont] : estado) {
            // Verifica se o estado é de REDUCE
            if(regra.right.size() == cont) {
                // Caso especial: item é a regra inicial
                if(regra.left == gramatica.start.left && 
                   regra.right == gramatica.start.right) {
                    tabelaLR0[mapaEstadoAutomatoGramaticaInt[estado]]["$"] = {4, 0};
                }
                // Caso geral: REDUCE
                else {
                    for(auto simboloTerminal : gramatica.terminais) {
                        tabelaLR0[mapaEstadoAutomatoGramaticaInt[estado]][simboloTerminal] = 
                            {2, mapaRegraInt[regra]};
                    }
                    tabelaLR0[mapaEstadoAutomatoGramaticaInt[estado]]["$"] = 
                        {2, mapaRegraInt[regra]};
                }
                estadoReduce = true;
                break;
            }
        }
        
        // Caso estado não seja de REDUCE faz SHIFT ou GOTO
        if(!estadoReduce) {
            for(auto [string, nextEstado] : automato.adjMap[estado]) {
                // GOTO
                if(gramatica.interminais.find(string) != gramatica.interminais.end()) {
                    tabelaLR0[mapaEstadoAutomatoGramaticaInt[estado]][string] = 
                        {3, mapaEstadoAutomatoGramaticaInt[nextEstado]};
                }
                // SHIFT
                else {
                    tabelaLR0[mapaEstadoAutomatoGramaticaInt[estado]][string] = 
                        {1, mapaEstadoAutomatoGramaticaInt[nextEstado]};
                }
            }
        }
    }
}

void LR0::imprimirRegras() {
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

void LR0::imprimirTabela() {
    cout << "\n=== TABELA DE PARSING LR(0) ===\n";
    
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
    
    for(int i = 0; i < tabelaLR0.size(); i++) {
        cout << left << setw(6) << i << "|";
        
        for(auto t : colsTerminais) {
            string celula = "";
            if(tabelaLR0[i].count(t)) {
                pair<int, int> acao = tabelaLR0[i][t];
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
            if(tabelaLR0[i].count(nt)) {
                pair<int, int> acao = tabelaLR0[i][nt];
                celula = to_string(acao.second);
            }
            cout << setw(w) << celula << "|";
        }
        cout << "\n";
    }
    
    cout << "Legenda: sN = Shift para estado N, rN = Reduce pela regra N, acc = Aceita\n";
    cout << "===============================\n";
}