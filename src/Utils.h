#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <vector>
#include <set>
#include <string>
using namespace std;

// Stream operators for printing
ostream& operator<<(ostream& os, const vector<string>& v);
ostream& operator<<(ostream& os, const set<string>& s);

// Testing utilities
void printSet(string nome, set<string> s);
void assertSet(string nome, set<string> obtido, set<string> esperado);

#endif