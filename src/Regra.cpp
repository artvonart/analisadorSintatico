#include "Regra.h"

Regra::Regra() {}

Regra::Regra(string regra) {
    bool equalBool = 0;
    string atual = "";
    
    for(auto x : regra) {
        if(x == '/' && !equalBool) {
            left = atual;
            equalBool = 1;
            atual = "";
        }
        else if((x == '#' || x == '&') && equalBool && atual.size() != 0) {
            right.push_back(atual);
            atual = "";
            atual += x;
        }
        else {
            atual += x;
        }
    }
    
    if (!atual.empty())
        right.push_back(atual);
}

vector<string> Regra::getTerminais() {
    vector<string> res;
    for(auto x : right) {
        if(x[0] == '&') res.push_back(x);
    }
    return res;
}

vector<string> Regra::getInterminais() {
    vector<string> res;
    res.push_back(left);
    for(auto x : right) {
        if(x[0] == '#') res.push_back(x);
    }
    return res;
}

vector<string> Regra::getInterminaisR() {
    vector<string> res;
    for(auto x : right) {
        if(x[0] == '#') res.push_back(x);
    }
    return res;
}

bool Regra::ehAnulavel() {
    return right.size() == 0;
}

bool operator<(const Regra& a, const Regra& b) {
    if (a.left != b.left) return a.left < b.left;
    return a.right < b.right;
}

bool operator==(const Regra& a, const Regra& b) {
    return a.left == b.left && a.right == b.right;
}