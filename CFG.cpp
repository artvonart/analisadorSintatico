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

bool operator<(const Regra& a, const Regra& b) {
    if (a.left != b.left) return a.left < b.left;
    return a.right < b.right;
}

bool operator==(const Regra& a, const Regra& b) {
    return a.left == b.left && a.right == b.right;
}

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
        int lastSize=0;
        while(lastSize<res.size()){
            lastSize=res.size();
            for(auto x : estados){
                auto resParc=fechamento(x);
                for(auto y:resParc){
                    res.insert(y);
                }
            }
            estados=res;

        }
        return res;
    }

    set<estadoAutomatoGramatica> geraSucessores(estadoAutomatoGramatica estado){
            set<estadoAutomatoGramatica> res;
            map<string, estadoAutomatoGramatica> transicoes;

            for(auto [regra, pos] : estado){
                if(pos < regra.right.size()){
                    string simbolo = regra.right[pos];
                    transicoes[simbolo].insert({regra, pos + 1});
                }
            }

            for(auto [simbolo, kernel] : transicoes){
                estadoAutomatoGramatica proxEstado = fechamento(kernel);
                
                adjMap[estado][simbolo] = proxEstado;
                res.insert(proxEstado);
            }
            
        return res;
    }





    automatoGramatica(Grammar gramatica){
        gramaticaBase=gramatica;
        auto primeiraRegra=gramatica.regras[0];
        start=fechamento({{primeiraRegra,0}});
        set<estadoAutomatoGramatica>vistos;
        queue<estadoAutomatoGramatica> q; q.push(start);
        vistos.insert(start);estadosSet.insert(start);
        while(!q.empty()){
            auto atual=q.front();q.pop();
            auto succ=geraSucessores(atual);

            for(auto succCand:succ){
                if(vistos.find(succCand)==vistos.end()){
                    q.push(succCand);
                    vistos.insert(succCand);estadosSet.insert(succCand);

                }
            }
        }
    }
    automatoGramatica(){}
    //debbuggin do gemini
    void imprimirAutomato() {
            cout << "\n=== VISUALIZACAO DO AUTOMATO ===\n";
            
            // Vamos dar IDs temporários para facilitar a leitura
            map<estadoAutomatoGramatica, int> ids;
            int id = 0;
            for(auto e : estadosSet) ids[e] = id++;

            for(auto estado : estadosSet) {
                int estadoID = ids[estado];
                cout << "--------------------------------------------------\n";
                cout << "ESTADO " << estadoID << ":\n";
                
                // Imprimir os Itens do estado (Regras com o ponto)
                for(auto [regra, pos] : estado) {
                    cout << "  " << regra.left << " -> ";
                    for(int i = 0; i < regra.right.size(); i++) {
                        if(i == pos) cout << ". "; // O ponto atual
                        cout << regra.right[i] << " ";
                    }
                    if(pos == regra.right.size()) cout << "."; // Ponto no final
                    cout << "\n";
                }

                // Imprimir Transições
                if(adjMap.count(estado)) {
                    cout << "  Transicoes:\n";
                    for(auto [simbolo, proxEstado] : adjMap[estado]) {
                        cout << "    --(" << simbolo << ")--> Estado " << ids[proxEstado] << "\n";
                    }
                } else {
                    cout << "  (Sem transicoes)\n";
                }
            }
            cout << "--------------------------------------------------\n";
            cout << "Total de Estados: " << estadosSet.size() << "\n\n";
        }
};

class LR0{
    public:
    Grammar gramatica;
    automatoGramatica automato; 
    map<Regra,int> mapaRegraInt;
    map<estadoAutomatoGramatica,int> mapaEstadoAutomatoGramaticaInt;
    //0, any é rejeita; 1,n é sn; 2,n é rn, 3,n é GOTO N e 4,any é A
    vector<map<string, pair<int,int>>>tabelaLR0;
    LR0(automatoGramatica aut, Grammar grama){
        gramatica=grama;
        automato=aut;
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
                    if(regra.left==gramatica.start.left&&
                                regra.right==gramatica.start.right){
                        tabelaLR0[mapaEstadoAutomatoGramaticaInt[estado]]["$"]={4,0};
                    }

                    else {for(auto simboloTerminal : gramatica.terminais){
                        //melhorar legibilidade dessa linha q ta foda
                            tabelaLR0[mapaEstadoAutomatoGramaticaInt[estado]][simboloTerminal]={2,mapaRegraInt[regra]};
                        }
                        
                        tabelaLR0[mapaEstadoAutomatoGramaticaInt[estado]]["$"]={2,mapaRegraInt[regra]};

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
    void imprimirRegras() {
        cout << "\n--- Mapeamento de Regras (ID -> Regra) ---\n";
        // O mapa original é Regra -> Int. Vamos inverter para imprimir ordenado.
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



    void imprimirTabela() {
        cout << "\n=== TABELA DE PARSING LR(0) ===\n";
        
        // 1. Coletar colunas (Terminais e Não-Terminais)
        set<string> colsTerminais = gramatica.terminais;
        colsTerminais.insert("$"); // Adiciona fim de cadeia
        set<string> colsNaoTerminais = gramatica.interminais;

        // Largura da coluna para formatação
        int w = 10;

        // 2. Imprimir Cabeçalho
        cout << left << setw(6) << "Est" << "|";
        for(auto t : colsTerminais) cout << setw(w) << t << "|";
        for(auto nt : colsNaoTerminais) cout << setw(w) << nt << "|";
        cout << "\n";

        // Linha separadora
        string linhaSep(6 + (colsTerminais.size() + colsNaoTerminais.size()) * (w + 1), '-');
        cout << linhaSep << "\n";

        // 3. Imprimir Linhas (Estados)
        for(int i = 0; i < tabelaLR0.size(); i++) {
            cout << left << setw(6) << i << "|";

            // Colunas de AÇÃO (Terminais)
            for(auto t : colsTerminais) {
                string celula = "";
                if(tabelaLR0[i].count(t)) {
                    pair<int, int> acao = tabelaLR0[i][t];
                    int tipo = acao.first;
                    int valor = acao.second;
                    
                    if(tipo == 1) celula = "s" + to_string(valor);      // Shift
                    else if(tipo == 2) celula = "r" + to_string(valor); // Reduce
                    else if(tipo == 3) celula = "g" + to_string(valor); // Goto (tecnicamente nao ocorre em terminal)
                    else if(tipo == 4) celula = "acc";                  // Accept
                }
                cout << setw(w) << celula << "|";
            }

            // Colunas de DESVIO/GOTO (Não-Terminais)
            for(auto nt : colsNaoTerminais) {
                string celula = "";
                if(tabelaLR0[i].count(nt)) {
                    pair<int, int> acao = tabelaLR0[i][nt];
                    // Normalmente GOTO é tipo 3, e mostramos apenas o número do estado
                    celula = to_string(acao.second); 
                }
                cout << setw(w) << celula << "|";
            }
            cout << "\n";
        }
        cout << "Legenda: sN = Shift para estado N, rN = Reduce pela regra N, acc = Aceita\n";
        cout << "===============================\n";
    }
};

ostream& operator<<(ostream& os, const vector<string>& v) {
    os << "[ ";
    for (const auto& s : v) os << s << " ";
    os << "]";
    return os;
}

ostream& operator<<(ostream& os, const set<string>& s) {
    os << "{ ";
    for (const auto& el : s) os << el << " ";
    os << "}";
    return os;
}





// Função auxiliar para validar sets
void assertSet(string nome, set<string> obtido, set<string> esperado) {
    cout << ">> Testando " << nome << ":\n";
    bool equal = (obtido == esperado);
    
    if(equal) {
        cout << "   [OK] Sucesso.\n";
    } else {
        cout << "   [ERRO] Divergencia!\n";
        cout << "   Valor esperado: " << esperado << "\n";
        cout << "   Valor obtido:   " << obtido << "\n";
    }
    cout << "--------------------------------------------------\n";
}

// ==========================================
// CASOS DE TESTE
// ==========================================

vector<string> regras ={ 
        "#E/#T#E'\n"
        "#E'/&+#T#E'\n"
        "#E'/\n"           // Epsilon
        "#T/#F#T'\n"
        "#T'/&*#F#T'\n"
        "#T'/\n"           // Epsilon
        "#F/&(#E&)\n"
        "#F/&id",         
        "#S/#C#C\n"
        "#C/&c#C\n"
        "#C/&d"
};


void testarGramaticaExpressao(string regras) {
    cout << "\n=== TESTE 1: Gramatica de Expressao (First/Follow/Anulavel) ===\n";
    

    Grammar g(regras, false); 
    for(auto simboloInterminal: g.interminais){
    cout<<"===SIMBOLO : "<<simboloInterminal<<"\n";
    cout<<((g.anulavelSet.find(simboloInterminal)==g.anulavelSet.end())?"NOT ":" ")<<"ANULAVEL"<<"\n";
    cout<<":::FIRST:::\n";for(auto simbFirst:g.firstSet[simboloInterminal])cout<<simbFirst<<" ";
    cout<<"\n";
    cout<<":::FOLLOW:::\n";for(auto simbFollow:g.followSet[simboloInterminal])cout<<simbFollow<<" ";
    cout<<"\n";
    }
}

void testarAutomatoLR0(string regras) {
    cout << "\n=== TESTE 2: Automato LR(0) ===\n";
    /*
        Gramática S' -> S
                  S -> C C
                  C -> c C
                  C -> d
    */
    // Usando true para criar a regra estendida #START -> #S
    Grammar g(regras, true); 
    
    cout << "Construindo automato...\n";
    automatoGramatica automato(g);
    automato.imprimirAutomato();

    cout << "Numero de estados gerados:\n";
    // O numero exato depende da implementação do fechamento, mas para esta gramática
    // geralmente se espera em torno de 7 a 9 estados dependendo se funde estados iguais.
    // Vamos apenas imprimir para verificação visual se não crasha e se gera algo > 0.
    
    size_t qtdEstados = automato.estadosSet.size();
    cout << "Valor obtido: " << qtdEstados << " estados.\n";
    
    if(qtdEstados > 0) {
        cout << "   [OK] Automato gerado com sucesso (nao vazio).\n";
    } else {
        cout << "   [ERRO] Automato vazio.\n";
    }

    // Verificar se existe transição para 'c' a partir do estado inicial
    // (Como é dificil pegar o estado inicial exato sem getter, verificamos se o mapa não é vazio)
    if(!automato.adjMap.empty()) {
         cout << "   [OK] Transicoes calculadas.\n";
    }
    
    LR0 lr0(automato, g);
    cout << "Tabela LR0 construida. Tamanho da tabela: " << lr0.tabelaLR0.size() << "\n";
    lr0.imprimirRegras();lr0.imprimirTabela();
    cout << "--------------------------------------------------\n";
}



class SLR {
public:
    Grammar gramatica;
    automatoGramatica automato;
    map<Regra, int> mapaRegraInt;
    map<estadoAutomatoGramatica, int> mapaEstadoAutomatoGramaticaInt;
    // 0, any = rejeita; 1,n = sn; 2,n = rn, 3,n = GOTO N e 4,any = A
    vector<map<string, pair<int, int>>> tabelaSLR;
    
    SLR(automatoGramatica aut, Grammar grama);
    
    void imprimirRegras();
    void imprimirTabela();
};
SLR::SLR(automatoGramatica aut, Grammar grama) {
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
    
    tabelaSLR = vector<map<string, pair<int,int>>>(contEstado);
    
    for(auto estado : automato.estadosSet) {
        int estadoReduce = 0;
        for(auto [regra, cont] : estado) {
            if(regra.right.size() == cont) {
                if(regra.left == gramatica.start.left && 
                   regra.right == gramatica.start.right) {
                    tabelaSLR[mapaEstadoAutomatoGramaticaInt[estado]]["$"] = {4, 0};
                }
                else {
                    for(auto simboloTerminal : gramatica.terminais) {
                        if(gramatica.followSet[regra.left].find(simboloTerminal)
                            !=gramatica.followSet[regra.left].end())
                                tabelaSLR[mapaEstadoAutomatoGramaticaInt[estado]][simboloTerminal] = 
                                    {2, mapaRegraInt[regra]};
                    }
                    if(gramatica.followSet[regra.left].find("$")
                        !=gramatica.followSet[regra.left].end())
                            tabelaSLR[mapaEstadoAutomatoGramaticaInt[estado]]["$"] = 
                                {2, mapaRegraInt[regra]};
                }
                estadoReduce = 1;
                break;
            }
        }
        
        if(!estadoReduce) {
            for(auto [string, nextEstado] : automato.adjMap[estado]) {
                if(gramatica.interminais.find(string) != gramatica.interminais.end()) {
                    tabelaSLR[mapaEstadoAutomatoGramaticaInt[estado]][string] = 
                        {3, mapaEstadoAutomatoGramaticaInt[nextEstado]};
                }
                else {
                    tabelaSLR[mapaEstadoAutomatoGramaticaInt[estado]][string] = 
                        {1, mapaEstadoAutomatoGramaticaInt[nextEstado]};
                }
            }
        }
    }
}

void SLR::imprimirRegras() {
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

void SLR::imprimirTabela() {
    cout << "\n=== TABELA DE PARSING SLR ===\n";
    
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
    
    for(int i = 0; i < tabelaSLR.size(); i++) {
        cout << left << setw(6) << i << "|";
        
        for(auto t : colsTerminais) {
            string celula = "";
            if(tabelaSLR[i].count(t)) {
                pair<int, int> acao = tabelaSLR[i][t];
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
            if(tabelaSLR[i].count(nt)) {
                pair<int, int> acao = tabelaSLR[i][nt];
                celula = to_string(acao.second);
            }
            cout << setw(w) << celula << "|";
        }
        cout << "\n";
    }
    
    cout << "Legenda: sN = Shift para estado N, rN = Reduce pela regra N, acc = Aceita\n";
    cout << "===============================\n";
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


class Parser {
public: 
    Grammar gramatica;
    automatoGramatica automato;
    map<Regra, int> mapaRegraInt;
    map<int, Regra> mapaIntRegra; 
    map<estadoAutomatoGramatica, int> mapaEstadoAutomatoGramaticaInt;
    
    vector<map<string, pair<int, int>>> tabela;
    int estadoInicial;

    Parser(Grammar gra, automatoGramatica aut, SLR tabelaSLR) {
        init(gra, aut, tabelaSLR.mapaRegraInt, tabelaSLR.mapaEstadoAutomatoGramaticaInt, tabelaSLR.tabelaSLR);
    }

    Parser(Grammar gra, automatoGramatica aut, LR0 tabelaLR0) {
        init(gra, aut, tabelaLR0.mapaRegraInt, tabelaLR0.mapaEstadoAutomatoGramaticaInt, tabelaLR0.tabelaLR0);
    }

    void init(Grammar gra, automatoGramatica aut, 
              map<Regra, int> regraInt, 
              map<estadoAutomatoGramatica, int> estadoInt,
              vector<map<string, pair<int, int>>> tab) {
        gramatica = gra;
        automato = aut;
        mapaRegraInt = regraInt;
        mapaEstadoAutomatoGramaticaInt = estadoInt;
        tabela = tab;
        
        estadoInicial = mapaEstadoAutomatoGramaticaInt[automato.start];

        for(auto [regra, id] : mapaRegraInt) {
            mapaIntRegra[id] = regra;
        }
    }

    bool simula(deque<string> entrada, bool debug = false) {
        if(entrada.empty() || entrada.back() != "$") {
            entrada.push_back("$");
        }

        deque<int> pilha;
        pilha.push_back(estadoInicial);

        if(debug) cout << "\n--- Iniciando Simulacao ---\n";

        while(true) {
            int estadoTopo = pilha.back();
            string simboloAtual = entrada.front();

            if(debug) {
                cout << "Pilha: [ ";
                for(int s : pilha) cout << s << " ";
                cout << "] | Entrada: " << simboloAtual << " | ";
            }

            if(tabela[estadoTopo].find(simboloAtual) == tabela[estadoTopo].end()) {
                if(debug) cout << "ERRO (Sem transicao definida)\n";
                return false;
            }

            auto [tipo, valor] = tabela[estadoTopo][simboloAtual];

            if(tipo == 1) {
                if(debug) cout << "Shift s" << valor << "\n";
                pilha.push_back(valor);
                entrada.pop_front(); 
            }
            else if(tipo == 2) {
                Regra regra = mapaIntRegra[valor];
                if(debug) cout << "Reduce r" << valor << " (" << regra.left << " -> ...)\n";

                for(size_t i = 0; i < regra.right.size(); i++) {
                    pilha.pop_back();
                }

                int novoTopo = pilha.back();
                string naoTerminal = regra.left;

                if(tabela[novoTopo].count(naoTerminal)) {
                    auto [tipoGoto, estadoGoto] = tabela[novoTopo][naoTerminal];
                    pilha.push_back(estadoGoto);
                } else {
                    if(debug) cout << "ERRO (GOTO indefinido apos reduce)\n";
                    return false;
                }
            }
            else if(tipo == 3) {
                 pilha.push_back(valor);
                 entrada.pop_front(); 
            }
            else if(tipo == 4) {
                if(debug) cout << "ACEITO!\n";
                return true;
            }
            else {
                return false; 
            }
        }
    }
};

int main() {
    return 0;
}