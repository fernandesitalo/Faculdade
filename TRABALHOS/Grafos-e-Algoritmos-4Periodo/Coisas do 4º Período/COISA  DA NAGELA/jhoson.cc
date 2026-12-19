#include<bits/stdc++.h>
#define INF 9999999
#define MAXN 1001
#define deb puts("ITALO")
using namespace std;

typedef pair<int,int> ii;
vector<vector<ii> > G,NG;

int distD[MAXN][MAXN];
int distB[MAXN];


bool BellmanFord(int V, int source){ // onde V e o numero de vertice
	
	for(int i = 0 ; i < V ; ++i) distB[i] = INF;
	
	distB[source] = 0;
	
	for(int i = 0 ; i < V-1 ; ++i)
		for(int j = 0 ; j < V ; ++j)
			for(int k = 0 ; k < (int)G[j].size() ; ++k){
				ii v  = G[j][k];
				distB[v.first] = min(distB[v.first],distB[j] + v.second);
			}
			
	for(int j = 0 ; j < V ; ++j)
		for(int k = 0 ; k < (int)G[j].size() ; ++k){
			ii v  = G[j][k];
			if( distB[v.first] > distB[j] + v.second) return false;
		}		
		
	return true;
}


void Dijkstra(int source){
	
	for(int i = 0 ; i < (int)NG.size() ; ++i) distD[source][i] = INF;
	distD[source][source] = 0;
	
	priority_queue<ii,vector<ii>,greater<ii> > pq; // <distancia, vertice>
	pq.push(ii(0,source));
	
	while(!pq.empty()){
		int d = pq.top().first;
		int u = pq.top().second;
		pq.pop();
		
		if(d > distD[source][u]) continue;
		
		for(int i = 0 ; i < (int) NG[u].size() ; ++i){
			ii v = NG[u][i]; // <vizinho,peso>
			
			if(distD[source][v.first] > distD[source][u] + v.second){
				distD[source][v.first] = distD[source][u] + v.second;
				pq.push(ii(distD[source][v.first],v.first));
			}
		}
	}
}

int InsereNovoNode(int V){
	int q = V;
	for(int i = 0 ; i < V ; ++i){
		G[q].push_back(ii(i,0));
	}

	return q;
}

void RemoveNovoNode(){
	int qtd = G.size() - 1;
	G[qtd].clear();
}


void ConstroiNovoGrafo(){
	
	NG.assign(G.size(),vector<ii>());
	
	for(int u = 0 ; u < (int)G.size() ; ++u){
		for(int i = 0 ; i < (int)G[u].size() ; ++i){
			ii v = G[u][i];
			NG[u].push_back(ii(v.first,v.second + distB[u] - distB[v.first]));
		}
	}
}


bool Jhonson(int V){
	
	int q = InsereNovoNode(V);							// primeiro passo do algoritmo
		
	if (!BellmanFord(V+1,q)) return false;	// segundo passo do algoritmo
	
	ConstroiNovoGrafo();										// terceiro passo
	RemoveNovoNode();												// querto passo
	
	for(int i = 0 ; i < V ; ++i){						// quinto passo
		Dijkstra(i);
	}
	
	//~ Concertando os pesos dos caminhos
	for(int i = 0; i < V; i++)
		for(int j = 0; j < V; j++)
			distD[i][j] += distB[j] - distB[i];
	
	return true;
}


/// agora  e o jhoson 
/*
	OBJETIVO DO ALGORITMO		: 	Encontrar caminho minimo entre dois vertices, sendo o grafo de peso negativo
	RESTRIÇOES DO ALGORITMO : 	Não pode haver ciclo negativo!!!!!!!!!!
	
	
	
	APLICACOES : Como ele tem mesma funcionalidade do algoritmo de 
*/

int main(){
	
	
	freopen("in","r",stdin);
	
	int numeroVertices,numeroArestas,a,b,c;
	//~ cout << "NUMERO DE VERTICES: ";
	cin >> numeroVertices;
	//~ cout << "NUMERO DE ARESTAS: ";
	cin >> numeroArestas;	
	G.assign(numeroVertices+2,vector<ii>());
	
	for(int i = 0 ; i < numeroArestas ; ++i){
		cin >> a >> b >> c;
		a--,b--;
		G[a].push_back(ii(b,c));
	}
	
	Jhonson(numeroVertices);
	
	for(int i = 0 ; i < numeroVertices ; ++i){
		for(int j = 0 ; j < numeroVertices ; ++j){
			if(distD[i][j] >= INF) cout << "inf\t";
			else 								   cout << distD[i][j] << "\t";
		}cout << endl;
	}
	
	return 0;	
}
