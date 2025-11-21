#include <bits/stdc++.h>
using namespace std;

/*
sintaxe de uma gramatica vai ser
& para simbolo terminal e # para interminal e divide regras por \n, / é o ->
#A \ &a#A*/

void printSet(string nome, set<string> s){
        cout << nome << ": { ";
        for(auto el : s) cout << el << " ";
        cout << "}\n";
    }
struct Regra{
    string left;
    vector<string> right;    
    Regra(string regra){
        bool equalBool=0;
        string atual="";
        for(auto x:regra){
            if(x=='/'&&!equalBool){
                left=atual;
                equalBool=1;
                atual="";
            }
            else if((x=='#'||x=='&')&&equalBool&&atual.size()!=0){
                right.push_back(atual);
                atual="";
                atual+=x;
            }
            else{
                atual+=x;
            }
        }
        if (!atual.empty())
            right.push_back(atual);
    }
    vector<string> getTerminais(){

        vector<string> res;
        for(auto x:right){
            if(x[0]=='&')res.push_back(x);
        }
        return res;
    }

    vector<string> getInterminais(){
        vector<string> res;
        res.push_back(left);
        for(auto x:right){
            if(x[0]=='#')res.push_back(x);
        }
        return res;
    }
    vector<string> getInterminaisR(){
        vector<string> res;
        for(auto x:right){
            if(x[0]=='#')res.push_back(x);
        }
        return res;
    }

    bool ehAnulavel(){
        if(right.size()==0) return 1;
        else return 0;
    }
    Regra(){
        return;
    }

};


class Grammar{
    public:
    set<string> terminais;
    set<string> interminais;
    set<string> anulavelSet;

    vector<Regra> regras;
    map<string, set<string>> firstSet, followSet;
    map<string, vector<Regra>> mapaSimRegras;//regra pertence mapa[X]<=>X= X/exp
    map<string, vector<Regra>> mapaSimRegrasLeft;//regra pertence mapa[X]<=>regra= Simbolo/alfa,X,beta
    Regra start;
    void first(){
        for(auto simboloNTermianis:interminais){
            map<string, bool> visitados;
            dfsFirst(simboloNTermianis,visitados);
        }
        return;

    }
    void follow(){
        followSet[regras[0].left].insert("$");//talvez add como  &$
        for(auto simboloNTermianis:interminais){
            map<string, bool> visitados;
            dfsFollow(simboloNTermianis,visitados);
        }
        return;
    }
    void anulavel(){
        map<string, bool> visitados;//usei map pq sou beta
        //se usar o mesmo vis do jeito q fiz pressuponho q não tem risco de visitar nó ruim duas vezes
        //tipo uma memoização num problema de dp
        //deve até dar de implementar um algoritimo de detecção de partes fortemente conexas com essa ideia
        //se já não for a ideia do q não é do Tarzan 
        //só sei o do tarzan e não quis implementyar o do tarzan pq como simbolos ia ficar ruim aglutinar
        //enfim.
        for(auto simboloNTermianis:interminais){
            dfsAnulavel(simboloNTermianis,visitados);
        }
        return;
    }
    bool dfsAnulavel(string simbolo, map<string, bool> &visitados){
        if(visitados[simbolo]) return anulavelSet.count(simbolo); 
        visitados[simbolo]=1;        
        if(anulavelSet.find(simbolo)!=anulavelSet.end()){
                    return true;
        }

        auto regrasSimAtual=mapaSimRegras[simbolo];
        for(auto regra:regrasSimAtual){
            if(regra.right.size()==0){
                anulavelSet.insert(simbolo);
                return true;
            }

            auto ehAnulavel=1;
            for(auto simbolosRegraAtual:regra.right){
                if(simbolosRegraAtual[0]=='&'){
                    ehAnulavel= false;
                    break;
                }


                else if(!visitados[simbolosRegraAtual]){
                    if(anulavelSet.find(simbolosRegraAtual)!=anulavelSet.end()){
                        continue;
                    }
                    else{ehAnulavel&=dfsAnulavel(simbolosRegraAtual,visitados);}
                }

                else if(anulavelSet.find(simbolosRegraAtual)!=anulavelSet.end()) continue;

                else ehAnulavel=0;
            }
            if(ehAnulavel){
                anulavelSet.insert(simbolo);
                return true;
            }
        }
        return false;
    }

    bool dfsFirst(string simbolo, map<string, bool>&visitado){
        if(visitado[simbolo]==1) return 1;
        visitado[simbolo]=1;

        for(auto regraAtual:mapaSimRegras[simbolo]){
            for(auto simbAtual:regraAtual.right){
                if(simbAtual[0]=='&'){
                    firstSet[simbolo].insert(simbAtual);
                }
                else{
                    dfsFirst(simbAtual,visitado);
                    for(auto a:firstSet[simbAtual]){
                        firstSet[simbolo].insert(a);
                    }
                }
                if(anulavelSet.find(simbAtual)==anulavelSet.end()){
                        break;
                    }

            }
        }
        return 1;

    }

    bool dfsFollow(string simbolo, map<string, bool> visitado){
        if(visitado[simbolo]==1) return 1;
        visitado[simbolo]=1;

        auto regrasSimAparece=mapaSimRegrasLeft[simbolo];

        for(auto regraSimAparece:regrasSimAparece){

            for(int i=0; i<regraSimAparece.right.size();i++){

                if(regraSimAparece.right[i]==simbolo){

                    for(int j=i+1;j<regraSimAparece.right.size()+1;j++){
                        if(j==regraSimAparece.right.size()){

                            dfsFollow(regraSimAparece.left,visitado);
                            for(auto a:followSet[regraSimAparece.left]){
                                followSet[simbolo].insert(a);
                            }
                        }

                        else{
                            if(regraSimAparece.right[j][0]=='&'){
                                followSet[simbolo].insert(regraSimAparece.right[j]);
                            }
                            else{
                                for(auto a : firstSet[regraSimAparece.right[j]]){
                                    followSet[simbolo].insert(a);
                                }
                            }
                            if(anulavelSet.find(regraSimAparece.right[j])==anulavelSet.end()){
                                break;
                            }
                        }


                    }
                }

                }
            }
        return 1;

        }


    

    Grammar(){
        return;
    }
    Grammar(string textoRegras, bool extendida=0){
        string atual="";

        for(auto x: textoRegras){
            if(x=='\n'){
                auto regraAtual=Regra(atual);
                if(extendida){
                    extendida=0;
                    auto exten="#START/"+regraAtual.left;
                    regras.push_back(Regra(exten));
                }

                regras.push_back(regraAtual);
                atual="";

            }
            else{
                atual+=x;
            }
        }
        if (atual!=""){
            auto regraAtual=Regra(atual);
            regras.push_back(regraAtual);
            //j[a esqueci a sintexa do join poderoos q usoei no coutro]
        }
        //dava de fazer em um loop só mas enfim
        for(auto regra : regras){
            for(auto simTermina:regra.getTerminais()){
                terminais.insert(simTermina);

            }
            for(auto simNTermina:regra.getInterminais()){ 
                interminais.insert(simNTermina);
            }
            for(auto simNTermina:regra.getInterminaisR()){ 
                mapaSimRegrasLeft[simNTermina].push_back(regra);
            }
            mapaSimRegras[regra.left].push_back(regra);
        }

    
      anulavel();first();follow();
      start=regras[0];

    }
void printRelatorio(){
        cout << "=== RELATORIO DA GRAMATICA ===\n";
        cout << "--- Anulaveis ---\n{ ";
        for(auto s : anulavelSet) cout << s << " ";
        cout << "}\n\n";

        cout << "--- First Set ---\n";
        for(auto p : interminais){
            if(p[0] == '#') { // CORRIGIDO: Filtra por #
                cout << p << ": { ";
                for(auto f : firstSet[p]) cout << f << " ";
                cout << "}\n";
            }
        }

        cout << "\n--- Follow Set ---\n";
        for(auto p : interminais){
            if(p[0] == '#') { // CORRIGIDO: Filtra por #
                cout << p << ": { ";
                for(auto f : followSet[p]) cout << f << " ";
                cout << "}\n";
            }
        }
        cout << "==============================\n\n";
    }
};

typedef set<pair<Regra, int>> estadoAutomatoGramatica;

class automatoGramatica{
    public:

    Grammar gramaticaBase;
    estadoAutomatoGramatica start;
    set<estadoAutomatoGramatica> estadosSet;
    map<estadoAutomatoGramatica,map<string, estadoAutomatoGramatica>> adjMap;

    estadoAutomatoGramatica fechamento(pair<Regra, int> parRegraPos){
        auto regra=parRegraPos.first;auto pos=parRegraPos.second;
        estadoAutomatoGramatica res={parRegraPos};
        if(pos==regra.right.size()){
            return {parRegraPos};
        }
        else{
            for(auto regraAdd:gramaticaBase.mapaSimRegras[regra.right[pos]]){
                res.insert({regraAdd, 0});
            }
        }
        return res;
    }
    estadoAutomatoGramatica fechamento(estadoAutomatoGramatica estados){
        estadoAutomatoGramatica res=estados;
        for(auto x : estados){
            auto resParc=fechamento(x);
            for(auto y:resParc){
                res.insert(y);
            }
        }
        return res;
    }

    set<estadoAutomatoGramatica>geraSucessores(estadoAutomatoGramatica estado){
        set<estadoAutomatoGramatica> res;
        for(auto [regra,cont]:estado){
            //só progride uma por vez, tem q concertar
            if(regra.right.size()==cont) continue;
            else{
                estadoAutomatoGramatica a=fechamento({regra,cont+1});
                adjMap[estado][regra.right[cont]]=a;
                res.insert(a);
            }
        }
        return res;
    }






    automatoGramatica(Grammar gramatica){
        gramaticaBase=gramatica;
        auto primeiraRegra=gramatica.regras[0];
        start=fechamento({primeiraRegra,0});
        set<estadoAutomatoGramatica>vistos;
        queue<estadoAutomatoGramatica> q; q.push(start);
        while(!q.empty()){
            auto atual=q.front();
            vistos.insert(atual);
            estadosSet.insert(atual);

            auto succ=geraSucessores(atual);

            for(auto succCand:succ){
                if(vistos.find(succCand)==vistos.end()){
                    q.push(succCand);
                }
            }
        }
    }
    automatoGramatica(){}

};

class LR0{
    public:
    Grammar gramatica;
    automatoGramatica automato; 
    map<Regra,int> mapaRegraInt;
    map<estadoAutomatoGramatica,int> mapaEstadoAutomatoGramaticaInt;
    //0, any é rejeita; 1,n é sn; 2,n é rn, 3,n é GOTO N e 4,any é A
    vector<map<string, pair<int,int>>>tabelaLR0;
    LR0(automatoGramatica aut, Grammar gramatica){
        auto contR=0;
        for(auto regra : gramatica.regras){
            mapaRegraInt[regra]=contR++;
        }
        auto contEstado=0;
        for(auto estado : automato.estadosSet){
            mapaEstadoAutomatoGramaticaInt[estado]=contEstado++;
        }
        tabelaLR0=vector<map<string, pair<int,int>>>(contEstado);
        //aq nmoidifica para fazer SLTR
        for(auto estado : automato.estadosSet){
            int estadoReduce=0;
            for(auto [regra,cont] : estado){
                if(regra.right.size()==cont){
                    for(auto simboloTerminal : gramatica.terminais){
                        //melhorar legibilidade dessa linha q ta foda
                        tabelaLR0[mapaEstadoAutomatoGramaticaInt[estado]][simboloTerminal]={
                            (regra.left==gramatica.start.left&&
                                regra.right==gramatica.start.right)?
                                    4:2,mapaRegraInt[regra]};
                                    //não vou criar operador de igual pq o c++ ´pe chato e não faz por default
                                    //loucura
                    }
                    estadoReduce=1;
                    break;
                }
            }
            if(!estadoReduce){
                for(auto [string, nextEstado]:automato.adjMap[estado]){
                    if(gramatica.interminais.find(string)!=gramatica.interminais.end()){
                        tabelaLR0[mapaEstadoAutomatoGramaticaInt[estado]][string]
                            ={3,mapaEstadoAutomatoGramaticaInt[nextEstado]};
                    }
                    
                    else{
                        tabelaLR0[mapaEstadoAutomatoGramaticaInt[estado]][string]
                            ={1,mapaEstadoAutomatoGramaticaInt[nextEstado]};

                    }

                }
            }
        }
    }
};

int main(){
    return 0;
}