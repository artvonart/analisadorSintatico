#include "Grammar.h"
#include "AutomatoGramatica.h"
#include "LR0.h"
#include "SLR.h"

#include "Utils.h"
#include <iostream>
using namespace std;

void testarGramaticaExpressao(string regras) {
    cout << "\n=== TESTE 1: Gramatica de Expressao (First/Follow/Anulavel) ===\n";
    
    Grammar g(regras, false);
    
    // 1. Teste de Anuláveis
    set<string> anulaveisEsperados = {"#E'", "#T'"};
    assertSet("Anulaveis (Nullable)", g.anulavelSet, anulaveisEsperados);
    
    // 2. Teste de First
    assertSet("First(#E)", g.firstSet["#E"], {"&(", "&id"});
    assertSet("First(#E')", g.firstSet["#E'"], {"&+"});
    
    // 3. Teste de Follow
    assertSet("Follow(#E)", g.followSet["#E"], {"$", "&)"});
    assertSet("Follow(#E')", g.followSet["#E'"], {"$", "&)"});
    assertSet("Follow(#T)", g.followSet["#T"], {"&+", "$", "&)"});
}

void testarAutomatoLR0(string regras) {
    cout << "\n=== TESTE 2: Automato LR(0) ===\n";
    
    Grammar g(regras, true);
    
    cout << "Construindo automato...\n";
    automatoGramatica automato(g);
    automato.imprimirAutomato();
    
    cout << "Numero de estados gerados:\n";
    size_t qtdEstados = automato.estadosSet.size();
    cout << "Valor obtido: " << qtdEstados << " estados.\n";
    
    if(qtdEstados > 0) {
        cout << "   [OK] Automato gerado com sucesso (nao vazio).\n";
    } else {
        cout << "   [ERRO] Automato vazio.\n";
    }
    
    if(!automato.adjMap.empty()) {
        cout << "   [OK] Transicoes calculadas.\n";
    }
    
    LR0 lr0(automato, g);
    cout << "Tabela LR0 construida. Tamanho da tabela: " << lr0.tabelaLR0.size() << "\n";
    lr0.imprimirRegras();
    lr0.imprimirTabela();
    cout << "--------------------------------------------------\n";
}



void testarAutomatoSLR(string regras) {
    cout << "\n=== TESTE 3: Automato SLR ===\n";
    
    Grammar g(regras, true);
    
    cout << "Construindo automato...\n";
    automatoGramatica automato(g);
    automato.imprimirAutomato();
    
    cout << "Numero de estados gerados:\n";
    size_t qtdEstados = automato.estadosSet.size();
    cout << "Valor obtido: " << qtdEstados << " estados.\n";
    
    if(qtdEstados > 0) {
        cout << "   [OK] Automato gerado com sucesso (nao vazio).\n";
    } else {
        cout << "   [ERRO] Automato vazio.\n";
    }
    
    if(!automato.adjMap.empty()) {
        cout << "   [OK] Transicoes calculadas.\n";
    }
    
    SLR slr(automato, g);
    cout << "Tabela SLR construida. Tamanho da tabela: " << slr.tabelaSLR.size() << "\n";
    slr.imprimirRegras();
    slr.imprimirTabela();
    cout << "--------------------------------------------------\n";
}