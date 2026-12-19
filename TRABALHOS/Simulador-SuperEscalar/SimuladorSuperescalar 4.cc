/*
  FIZEMOS SOMENTE IN-OUT

  FALTA IN-IN

  FALTA OUT-OUT (DEIXA EU FAZER FATORIAL QUE VAI FICAR PIKA PRA CARALEO)
*/

#include <bits/stdc++.h>
using namespace std;

#define maxCiclos 100000

typedef pair<int,int> ii; // first -> intrucao , second -> quantidade de ciclos executados

struct instrucao{
  int id; // numero da instrucao
  int nc; // numero de ciclos
  int terminouCiclo;  // ciclo que esta instrucao terminou
  set<int> dependentes; // lista dos id's de dependencias desta instrução

  instrucao()
  : id(-1),
    nc(-1),
    terminouCiclo(-1),
    dependentes()
  {}

  instrucao(int id,int nc,set<int> dependentes)
  : id(id),
    nc(nc),
    terminouCiclo(-1),
    dependentes(dependentes)
  {}
};

bool in_in, in_out, out_out, fowarding;
int M,N,O;
// M é de IF
// M é de ID
// N é de EX
// O é de W

map<int,instrucao> buffer;
int numGravacoes[maxCiclos]; // quantidade de instrucoes que serao gravadas no ciclo i

struct ciclo{
  int numCiclo;   // numero do ciclo atual
  map<int,int> IF, ID, W;
  map<int,ii> EX;

  // verifica se acabaram os ciclos
  bool finished() const{
    return IF.empty() && ID.empty() && EX.empty() && W.empty();
  }

  // instruções -> IF
  void fetch(deque<int>& instrucoes){
    while((int)IF.size() < M && !instrucoes.empty()){
      // procura posicao para ler instrucao
      int i;
      for(i = 0 ; i < M && IF.count(i); ++i);

      // le a instrucao
      IF[i] = instrucoes.front();
      instrucoes.pop_front();
    }
  }

  // IF -> ID
  void decode(){
    while((int)ID.size() < M && !IF.empty()){
      // para a instrucao nao ficar esperando, pega a que entrou primeiro
      int prior = 1e9;
      for(auto p : IF){
        prior = min(prior, p.first);
      }

      // procura posicao livre em ID
      int i;
      for(i = 0; i < M && IF.count(i); ++i);

      // insere a instrucao
      ID[i] = IF[prior];
      IF.erase(prior);
    }
  }

  // checa se a instrucao na posicao i pode ser executada
  /// falta arrumar!!!
  /************** in-in / in-out so interessa aqui **************/
  bool podeExecutar(int i){
    // verifica se os dependentes foram executados
    for(auto d : buffer[i].dependentes){
      if(buffer[d].terminouCiclo == -1
        || (buffer[d].terminouCiclo == numCiclo && !fowarding)){
        return false;
      }
    }

    // verifica se quando terminar vai sair
    return numGravacoes[numCiclo + buffer[i].nc] < O;
  }

  // ID -> EX
  void execute(){
    auto it = ID.begin();
    while((int)EX.size() < N && it != ID.end()){
      int inst = it->second;
      if(podeExecutar(inst)){
        // acha o lugar pra executar a instrucao
        int i;
        for(i = 0; i < N && EX.count(i); ++i);

        // executa a instrucao
        EX[i] = ii(inst, 0);  // ii(posicao, ciclos executados)
        it = ID.erase(it);

        // havera +1 a ser gravado nesse ciclo
        ++numGravacoes[numCiclo + buffer[inst].nc];
      }else{
        ++it;
      }
    }
  }

  // EX -> W
  void write()
  {
    W.clear();  // ja foram gravadas, pode ignorar

    // quem ta pronto DEVE sair
    for(auto ex = EX.begin(); ex != EX.end(); )
    {
      int i = ex->second.first; // posicao da instrucao atual
      int& ciclos = ex->second.second;  // numero de ciclos ja executados
      assert(ciclos < buffer[i].nc);  // nao pode ficar ocupando EX
      if(++ciclos == buffer[i].nc){ // acabou!
        assert((int)W.size() < O);  // tem que sair!

        W[W.size()] = i; // indice da intrucao que acabou
        buffer[i].terminouCiclo = numCiclo;
        ex = EX.erase(ex);
      }
      else{
        ++ex;
      }
    }
  }

  ciclo proximoCiclo(deque<int>& instrucoes) const{
    ciclo c = *this;
    ++c.numCiclo;
    c.write();
    c.execute();
    c.decode();
    c.fetch(instrucoes);
    return c;
  }
};

void simula(deque<int> instrucoes)
{
  vector<ciclo> ciclos(1, ciclo());
  while(!instrucoes.empty() || !ciclos.back().finished()){
    ciclos.push_back(ciclos.back().proximoCiclo(instrucoes));
  }
}

int main(){
  deque<int> instrucoes;
  simula(instrucoes);

  return 0;
}
