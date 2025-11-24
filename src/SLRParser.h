#ifndef SLRPARSER_H
#define SLRPARSER_H

#include "SLR.h"
#include <vector>
#include <stack>
#include <string>

using namespace std;

class SLRParser {
public:
    SLRParser(const SLR& slrTable);
    bool parse(const vector<pair<string, string>>& tokens); // tokens: (lexema, tipo)

private:
    SLR slr;
};

#endif