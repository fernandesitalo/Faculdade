/*
  FIZEMOS SOMENTE IN-OUT

  FALTA IN-IN

  FALTA OUT-OUT (DEIXA EU FAZER FATORIAL QUE VAI FICAR PIKA PRA CARALEO)
*/

#include <bits/stdc++.h>
using namespace std;

typedef pair<int,int> ii; // first -> intrucao , second -> quantidade de ciclos executados

struct instrucao{
  int id; // numero da instrucao
  int nc; // numero de ciclos
  set<int> dependentes; // lista dos id's de dependencias desta instrução
  bool jafoi;

  instrucao()
  : id(-1),
    nc(-1),
    dependentes(),
    jafoi(false)
  {}

  instrucao(int id,int nc,set<int> dependentes)
  : id(id),
    nc(nc),
    dependentes(dependentes),
    jafoi(false)
  {}
};

bool in_in, in_out, out_out, fowarding;
int M,N,O;
// M é de IF
// M é de ID
// N é de EX
// O é de W

map<int,instrucao> buffer;

struct ciclo{
  map<int,int> IF, ID, W;
  map<int,ii> EX;

  bool finished() const{
    return IF.empty() && ID.empty() && EX.empty() && W.empty();
  }

  // instruções -> IF
  void fetch(deque<int>& instrucoes){
    while((int)IF.size() < M && !instrucoes.empty()){
      int i;
      for(i = 0 ; i < M && IF.count(i); ++i); // for do cachorro

      IF[i] = instrucoes.front();
      instrucoes.pop_front();
    }
  }

  // IF -> ID
  void decode(){
    while((int)ID.size() < M && !IF.empty()){
      int i;
      for(i = 0 ; i < M && IF.count(i) ; ++i);
      ID[i] = IF.begin()->second;
      IF.erase(IF.begin());
    }
  }

  bool pode(int id){
    return id + 1;
  }

  // ID -> EX
  void execute(){
    auto it = ID.begin();
    while((int)EX.size() < N && !ID.empty() && it != ID.end()){
      if(pode(it->first)){
        int x = it->second;
        int i;
        for(i = 0 ; i < N && EX.count(i) ; ++i); // acha o lugar pra executar a instrucao
        EX[i] = ii(x,0);
        ID.erase(it);
      }else{
        ++it;
      }
    }
  }

  // EX -> W
  void write()
  {
    W.clear();
    vector<int> tirar; // indices das intrucoes que acabaram de executar

    // quem ta pronto?
    for(auto ex : EX)
    {
      auto& inst = ex.second;
      assert(inst.second < buffer[inst.first].nc);
      if(++inst.second == buffer[inst.first].nc){ // acabou!
        assert((int)W.size() < O);  // tem que sair!

        tirar.push_back(ex.first);  // vai tirar esta instrucao
        W[W.size()] = inst.first; // indice da intrucao que acabou
        buffer[inst.first].jafoi = true;
      }
    }
    for(auto i : tirar){
      EX.erase(i);
    }
  }

  ciclo proximo(deque<int>& instrucoes) const{
    ciclo c = *this;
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
    ciclos.push_back(ciclos.back().proximo(instrucoes));
  }
}

int main(){
  deque<int> instrucoes;
  simula(instrucoes);

  return 0;
}
