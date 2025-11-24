#ifndef REGRA_H
#define REGRA_H

#include <string>
#include <vector>
using namespace std;

struct Regra {
    string left;
    vector<string> right;
    
    Regra();
    Regra(string regra);
    
    vector<string> getTerminais();
    vector<string> getInterminais();
    vector<string> getInterminaisR();
    bool ehAnulavel();
};

bool operator<(const Regra& a, const Regra& b);
bool operator==(const Regra& a, const Regra& b);

#endif