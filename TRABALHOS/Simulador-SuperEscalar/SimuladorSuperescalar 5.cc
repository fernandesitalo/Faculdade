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

  instrucao(int id, int nc, set<int> dependentes)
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

  ciclo()
  : numCiclo(0)
  {}

  // verifica se acabaram os ciclos
  bool finished() const{
    // cerr << " ## "<< IF.empty() << ' ' << ID.empty() << ' ' << EX.empty() << ' ' << W.empty() << endl;
    return IF.empty() && ID.empty() && EX.empty();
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
      int pos = -1;
      int prior = 1e9;
      for(auto p : IF){
        if(p.second < prior){
          pos = p.first;          prior = p.second;
        }
      }
      assert(pos >= 0);

      // procura posicao livre em ID
      int i;
      for(i = 0; i < M && ID.count(i); ++i);

      // insere a instrucao
      ID[i] = prior;
      IF.erase(pos);
    }
  }

  // checa se a instrucao na posicao i pode ser executada
  /// falta arrumar!!!
  /************** in-in / in-out so interessa aqui **************/
  bool podeExecutar(int i){
    // verifica se os dependentes foram executados
    for(auto d : buffer[i].dependentes){
      if(buffer[d].terminouCiclo == -1 || (buffer[d].terminouCiclo == numCiclo && !fowarding)){
        return false;
      }
    }

    // verifica se tem que sair em ordem
    /// assume que vetor buffer comeca com 1
    if(in_in && i > 1){
      int anterior = i - 1;
      if(buffer[anterior].terminouCiclo == -1){ // anterior nao terminou
        // checa se ta executando
        bool flag = false;
        for(auto ex : EX){
          int inst = ex.second.first;
          if(anterior == inst){
            int nciclos = ex.second.second;
            if(buffer[inst].nc - nciclos > buffer[i].nc){
              return false;
            }
            flag = true;
            break;
          }
        }
        if(!flag){
          return false;
        }
      }
    }

    // verifica se quando terminar vai sair
    return numGravacoes[numCiclo + buffer[i].nc] < O;
  }

  // ID -> EX
  void execute()
  {
    auto it = ID.begin();
    while((int)EX.size() < N && it != ID.end())
    {
      int inst = it->second;
      cerr << " $$ " << inst << ' ' << podeExecutar(inst) << endl;
      if(podeExecutar(inst)){
        // acha o lugar pra executar a instrucao
        int i;
        for(i = 0; i < N && EX.count(i); ++i);
        assert(i < N);

        // executa a instrucao
        EX[i] = ii(inst, 1);  // ii(posicao, ciclos executados)
        ID.erase(it);
        it = ID.begin();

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
    W.clear();// ja foram gravadas, pode ignorar

    // quem ta pronto DEVE sair
    for(auto ex = EX.begin(); ex != EX.end();)
    {
      int i = ex->second.first; // posicao da instrucao atual
      int& ciclos = ex->second.second;  // numero de ciclos ja executados
      cerr << " 99 " << i << ' ' <<ciclos << endl;
      assert(ciclos <= buffer[i].nc);  // nao pode ficar ocupando EX
      if(ciclos == buffer[i].nc){ // acabou!
        assert((int)W.size() < O);  // tem que sair!

        int pos = W.size();
        W[pos] = i; // indice da intrucao que acabou
        buffer[i].terminouCiclo = numCiclo;
        ex = EX.erase(ex);
      }
      else{
        ++ex;
        ++ciclos;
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

void print(ciclo c){
  cout << '|';
  for(int i = 0; i < M; ++i){
    if(c.IF.count(i)) cout << c.IF[i] << '|';
    else cout << " |";
  }
  cout << " # |";
  for(int i = 0; i < M; ++i){
    if(c.ID.count(i)) cout << c.ID[i] << '|';
    else cout << " |";
  }
  cout << " # |";
  for(int i = 0; i < N; ++i){
    if(c.EX.count(i)) cout << c.EX[i].first << '|';
    else cout << " |";
  }
  cout << " # |";
  for(int i = 0; i < O; ++i){
    if(c.W.count(i)) cout << c.W[i] << '|';
    else cout << " |";
  }
  cout << "\n";
}

void simula(deque<int> instrucoes)
{
  vector<ciclo> ciclos(1, ciclo());
  while(!instrucoes.empty() || !ciclos.back().finished()){
    ciclos.push_back(ciclos.back().proximoCiclo(instrucoes));
  }

  for(auto c : ciclos)
  {
    print(c);
  }
}

int main(){
  M = 2; // id if
  N = 4;// ex
  O = 2; // wb

  buffer[1] = instrucao(1, 1, {});
  buffer[2] = instrucao(2, 1, {1});
  buffer[3] = instrucao(3, 3, {});
  buffer[4] = instrucao(4, 1, {2});
  buffer[5] = instrucao(5, 4, {1,2,3});
  buffer[6] = instrucao(6, 2, {});


  deque<int> instrucoes = {1,2,3};
  in_in = 1;
  fowarding = 1;
  simula(instrucoes);

  return 0;
}
