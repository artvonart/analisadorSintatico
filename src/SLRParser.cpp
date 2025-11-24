#include "SLRParser.h"
#include <iostream>
#include <stack>

using namespace std;

SLRParser::SLRParser(const SLR& slrTable) : slr(slrTable) {}

bool SLRParser::parse(const vector<pair<string, string>>& tokens) {
    stack<int> stateStack;
    stateStack.push(0); // estado inicial

    int index = 0; // índice do token atual
    vector<pair<string, string>> input = tokens;
    input.push_back({"$", "$"}); // fundo de pilha

    while (true) {
        int currentState = stateStack.top();
        string currentTokenType = input[index].second;
        
        // Adiciona & para os terminais (não adiciona para o fundo de pilha '$')
        string terminal = (currentTokenType != "$") ? "&" + currentTokenType : "$";

        // Verifica se o terminal existe na tabela do estado currentState
        if (slr.tabelaSLR[currentState].count(terminal) == 0) {
            // Erro: ação não definida
            cout << "Erro de sintaxe no token: " << input[index].first << " (tipo: " << currentTokenType << ")" << endl;
            return false;
        }

        pair<int, int> action = slr.tabelaSLR[currentState][terminal];
        int actionType = action.first;
        int actionValue = action.second;

        if (actionType == 1) { // shift
            stateStack.push(actionValue);
            index++;
        } else if (actionType == 2) { // reduce
            Regra rule;
            for (auto& r : slr.mapaRegraInt) {
                if (r.second == actionValue) {
                    rule = r.first;
                    break;
                }
            }
            // Desempilha estados
            for (int i = 0; i < rule.right.size(); i++) {
                stateStack.pop();
            }
            // Novo estado: goto[estado no topo da pilha, rule.left]
            int newState = stateStack.top();
            // Verifica se existe goto para rule.left no estado newState
            if (slr.tabelaSLR[newState].count(rule.left) == 0) {
                cout << "Erro de goto após reduce no estado " << newState << " para " << rule.left << endl;
                return false;
            }
            pair<int, int> gotoAction = slr.tabelaSLR[newState][rule.left];
            if (gotoAction.first != 3) { // deve ser goto
                cout << "Erro: esperado goto após reduce" << endl;
                return false;
            }
            stateStack.push(gotoAction.second);
        } else if (actionType == 4) { // accept
            cout << "Aceito!" << endl;
            return true;
        } else {
            cout << "Erro de sintaxe!" << endl;
            return false;
        }
    }
}