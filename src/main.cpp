#include "Tests.cpp"
#include "SLRParser.h"
#include <vector>
#include <string>
#include <fstream>
using namespace std;

void testarParserSLR(string regras, vector<pair<string, string>> tokens) {
    cout << "\n=== TESTE 4: Parser SLR ===\n";
    
    Grammar g(regras, true);
    automatoGramatica automato(g);
    SLR slr(automato, g);
    SLRParser parser(slr);
    
    parser.parse(tokens);
}

std::string readRule(string ruleNumber) {
    std::ifstream file("rules/rule" + ruleNumber + ".txt");
    std::string production, rule = "";
    while (file >> production) rule += production + "\n";
    return rule;
}

vector<pair<string, string>> readTokens(string tokensNumber) {
    std::ifstream file("tokens/tokens" + tokensNumber + ".txt");
    std::string tokenName, tokenType;
    std::vector<std::pair<std::string, std::string>> tokens;
    while (file >> tokenName >> tokenType) {
        tokenName.erase(0, 1); tokenName.pop_back(); tokenType.pop_back();
        tokens.push_back(make_pair(tokenName, tokenType));
    }
    return tokens;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        cout << "Uso: ./main numero_do_testcase";
        return 1;
    }

    string testcaseNum = argv[1];

    string regra = readRule(testcaseNum);    
    testarAutomatoSLR(regra);

    vector<pair<string, string>> tokens = readTokens(testcaseNum);    
    testarParserSLR(regra, tokens);
    
    return 0;
}