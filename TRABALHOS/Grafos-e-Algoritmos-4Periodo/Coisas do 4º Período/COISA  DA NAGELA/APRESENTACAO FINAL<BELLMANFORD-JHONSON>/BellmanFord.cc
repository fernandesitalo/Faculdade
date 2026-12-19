#include <bits/stdc++.h>
using namespace std;


/*
	
	
	3 etapas.... 
	
	
	1ª INICIALIZACAO DO VETOR DISTANCIA
	2ª EXECUÇÃO DO ALGORITMO
	3ª VERIFICACAO DE CICLOS NEGATIVOS

	IDEIA CHAVE DO ALGORITMO: relaxar todos os Vertices V-1 vezes em ordem arbitraria...


	O Algoritmo de Bellman-Ford é um algoritmo de busca de caminho mínimo 
	* em um dígrafo ponderado, ou seja, cujas arestas têm peso, inclusive
	*  negativo. O Algoritmo de Dijkstra resolve o mesmo problema, num 
	* tempo menor, porém exige que todas as arestas tenham pesos 
	* positivos. Portanto, o algoritmo de Bellman-Ford é normalmente usado
	*  apenas quando existem arestas de peso negativo.[1]
	
O algoritmo de Bellman-Ford executa em tempo O(v^³) onde v é o número de vértices






	: da pra calcular p caminho minimo com pesos negativos com o dijkstra.... fazendo pequenas alteracoes...
	: transformar as arestas de peso negativo para peso positivo.... pegar o menor valor negativo e somar seu modulo a todas arestas
	: caso existisse ciclo negativo com pesos negativos no dijkstra, a cada "relaxamento" do vertice, seria inserido um novo  node na PQ
	: e como podemos passar infiniramente no ciclo nagativo, entrariamos em loop infinito e posteriomente uma falha de segmentacao
	
	
	VANTAGEM: simples implementacao
	DESVANTAGENS: maior tempo de execucao comparado ao algoritmo de dijkstra
								alto custo de processamento qndo o algoritmo guloso retorna a solucao otima
	
	

*/


#define  MAXN 1009
#define  INF 1e9
typedef pair<int,int> ii;

vector<ii> G[MAXN];
vector<int> dist;




bool BellmanFord(int numVert){
	int i,j,k;
	ii v;
	
	//inicializacao
	dist.assign(numVert,INF);
	
	for(i = 0 ; i < numVert-1 ; ++i)														
		for(j = 0 ; j < numVert ; ++j)
			for(k = 0 ; k < (int)G[j].size() ; ++k){
				v = G[j][k];
				dist[v.first] = min(dist[v.first],dist[j] + v.second );
			}
		
	
	
	
	
	// verificacao de ciclos nagativos
	for(i = 0 ; i < numVert ; ++i){
		for(j = 0 ; j < (int)G[i].size() ; ++j){
			v = G[i][j];
			if(dist[v.first] > dist[i] + v.second) return 0;
		}
	}
	
	return 1;
	
}





int main(){

	//~ freopen("in","r",stdin);

	int v,a,t,a1,a2,cust;
	
	cin >> t;
	
	
	while(t--){
		cin>>v>>a;	
		for(int i = 0 ; i <= v ; ++i) G[i].clear();
		// grafo... vetor de vector de pair... first e o vizinho , second e o peso
		while(a--){
			cin>>a1>>a2>>cust; // vertice1, vertice2, custo da aresta
			G[a1].push_back(ii(a2,cust));// insere no grafo
		}
		puts(!BellmanFord(v)?"possible":"not possible");
	}
	
	return 0;
}
