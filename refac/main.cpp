#include "Tests.cpp"
#include <vector>
#include <string>
using namespace std;

int main() {
    vector<string> regras = { 
        "#E/#T#E'\n"
        "#E'/&+#T#E'\n"
        "#E'/\n"
        "#T/#F#T'\n"
        "#T'/&*#F#T'\n"
        "#T'/\n"
        "#F/&(#E&)\n"
        "#F/&id",
        
        "#S/#C#C\n"
        "#C/&c#C\n"
        "#C/&d"
    };
    
    for(string a : regras) {
        cout << "NOVA GRAMATICA::: \n";
        //testarGramaticaExpressao(a);
        //testarAutomatoLR0(a);
        testarAutomatoSLR(a);
    }
    
    return 0;
}