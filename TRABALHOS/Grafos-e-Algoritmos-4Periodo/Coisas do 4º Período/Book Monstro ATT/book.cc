// AQUI COMECA A IMPLEMENTACAO DO BOOK
// TERÁ ALGORITMOS VARIADOS, ESTUDADOS AO DECORRER DO TEMPO
// CONTAREMOS COM COMPLEXIDADE DO CODIGO E ALGUMAS APLICACOES DO MESMO
// ALEM DE UMA BREVE EXPLICACAO DE APLICACOES JÁ FEITAS

#include <bits/stdc++.h>
#define INF 1e9
#define MAXN 100000
#define VISITED 1
#deifne UNVISITED -1
#define TAMANHO_MAXIMO  MAXN
#define f first
#define s second
#define DEBUG(char * a) printf(" %s\n",a)
#define INF_1 0x7fffffff
#define INF_2 0x3F3F3F3F
using namespace std;
typedef vector<int> vi;
typedef pair<int,int> ii;
typedef pair<int,ii> iii;



void indice(){
	
	
	puts("PD_MAX SUM 1D RANGE subarray(kanade)			pagina 	 "); // ok
	
	puts("PD_MOCHILA BOOLEANA							pagina 	 "); // ok
	
	puts("PD_LCS recursivo(subsequencia)				pagina 	 "); // ok
	puts("PD_LCS iterativo(subsequencia)				pagina 	 "); // ok
	puts("PD_LCS(substring) 							pagina 	 ");
	puts("PD_LIS										pagina 	 ");
	puts("PD_COIN CHANGE 								pagina	 "); 
	puts("PD_Transformar uma palavra em outra (editDist)pagina 	 "); // ok
	 
	puts("GRAPH_Dijkstra								pagina 	 "); // ok		
	puts("GRAPH_Kruskal									pagina 	 "); // ok
	puts("GRAPH_Prim									pagina 	 "); // ok
	puts("GRAPH_Topological Sort1(bfs)					pagina   "); // ok	
	puts("GRAPH_Topological Sort2(dfs)					pagina 	 "); // ok
	puts("GRAPH_Comp. Fortemente Conectadas(TARJAN)		pagina 	 "); // ok
	puts("GRAPH_ArticulationPointAndBridge				pagina 	 "); // ok
	puts("GRAPH_Floyd Warshall							pagina 	 "); // ok
	puts("GRAPH_BellmanFord								pagina 	 "); // ok
	puts("GRAPH_TSP										pagina 	 "); // ok 


	puts("STRUCTURE_Union Find							pagina	 "); // ok
	puts("STRUCTURE_Segment Tree						pagina 	 "); // ok
	puts("STRUCTURE_Segment Tree with Lazy Propagation	pagina 	 "); // ok
	puts("STRUCTURE_Fenwick								pagina	 "); // ok
}


// ______________________ PD COIN CHANGE ____________________________


int pd[MAXN];
int Moeda[50];
// quantas maneiras para atingir certo valor!
int Coin_Change(int disp,int idx){
		
	if(disp == 0) return 1;
	if(disp < 0) return 0;
	
	int &ref = pd[disp][idx];
	
	if(ref != -1) return ref;
	
	return ref = Coin_Change(disp-Moeda[idx],  idx  )+ 	
				 Coin_Change(disp-Moeda[idx],idx + 1);	
}

// numero minimo de moedas para atingir certo valor
int MIN_Moedas(int disp){
	if(disp == 0) return 0;
	if(disp < 0) return INF;
	
	int &ref = pd[disp];
	
	if(ref != -1) return ref;
	
	for(int i = 0 ; i  < NUM_MOEDAS ; ++i){
		ref = min(ref, MIN_Moedas(disp-Moeda[i]) + 1);
	}
	return ref
		
}
//____________________________________________________________







//____________ TRANSFORMAR UMA PALAVRA EM OUTRA __________________


int dp[MAXN][MAXN];

int editDist(string str1 , string str2 , int m ,int n)
{
    // If first string is empty, the only option is to
    // insert all characters of second string into first
    if (m == 0) return n;
 
    // If second string is empty, the only option is to
    // remove all characters of first string
    if (n == 0) return m;
    
    if(pd[m][n] != -1) return pd[m][n];
 
    // If last characters of two strings are same, nothing
    // much to do. Ignore last characters and get count for
    // remaining strings.
    if (str1[m-1] == str2[n-1])
        return pd[m][n] = editDist(str1, str2, m-1, n-1);
 
    // If last characters are not same, consider all three
    // operations on last character of first string, recursively
    // compute minimum cost for all three operations and take
    // minimum of three values.
    return  pd[m][n] =1 + min ( editDist(str1,  str2, m, n-1),    // Insert
								editDist(str1,  str2, m-1, n),   // Remove
								editDist(str1,  str2, m-1, n-1) // Replace
							  );
}

		/// iterativo 
		
int editDistDP(string str1, string str2, int m, int n)
{
    // Create a table to store results of subproblems
    int dp[m+1][n+1];
 
    // Fill d[][] in bottom up manner
    for (int i=0; i<=m; i++)
    {
        for (int j=0; j<=n; j++)
        {
            // If first string is empty, only option is to
            // isnert all characters of second string
            if (i==0)
                dp[i][j] = j;  // Min. operations = j
 
            // If second string is empty, only option is to
            // remove all characters of second string
            else if (j==0)
                dp[i][j] = i; // Min. operations = i
 
            // If last characters are same, ignore last char
            // and recur for remaining string
            else if (str1[i-1] == str2[j-1])
                dp[i][j] = dp[i-1][j-1];
 
            // If last character are different, consider all
            // possibilities and find minimum
            else
                dp[i][j] = 1 + min(dp[i][j-1],  // Insert
                                   dp[i-1][j],  // Remove
                                   dp[i-1][j-1]); // Replace
        }
    }
 
    return dp[m][n];
}

// ______________________________________________________________















//======================= Bellman Ford =========================	
// complexidade:  O(VE)
vi dist(V,INF);
dist[inicio] = 0;
	
	for(int i = 0 ; i < V-1 ; ++i)
		for(int u = 0 ; u < V ; ++u)
			for(int j = 0 ; j < (int)G.size() ; ++j){
				ii v = G[u][j];
				dist[v.first] = min(dist[v.first],dist[u] + v.second);
			}
				
// PARA VERIFICAR SE TEM CICLO NEGATIVO, depois de rodar o bellmanford, fazer..
	bool ciclo = false;
	
	for(int u = 0 ; u < V ; ++u)
		for(int j = 0 ; j < (int)G.size() ; ++j){
			ii v = G[u][j];
			if(dist[v.first] > dist[u] + v.second)
			{ ciclo = true; break;}
		}				
//==============================================================




//_______________ LCS recursivo ______________________________

//SUBSEQUENCIA COMUM, NAO PRECISA SER CONSEULTIVO COMO SUBSTRING...
// EX.:  ASDF   SPOF   LCS  = 2
string a, b;
int dp[MAXN][MAXN]
int LcsRecursivo(int i, int j,int n1, int n2)
{
	if(i >= n1 || j>= n2) return 0;
	
	if(dp[i][j] != -1 ) return dp[i][j];
	
	if(a[i] == b[j]) dp[i][j] = 1 + LcsRecursivo(i+1,j+1,n1,n2);
	else dp[i][j] = max(LcsRecursivo(i,j+1,n1,n2),LcsRecursivo(i+1,j,n1,n2));
	
	return dp[i][j];
}

				///LCS iterativo
int lcs_iterativo( char *X, char *Y, int m, int n )
{
   int L[m+1][n+1];
   int i, j;
  
   /* Following steps build L[m+1][n+1] in bottom up fashion. Note 
      that L[i][j] contains length of LCS of X[0..i-1] and Y[0..j-1] */
   for (i=0; i<=m; i++)
   {
     for (j=0; j<=n; j++)
     {
       if (i == 0 || j == 0)
         L[i][j] = 0;
  
       else if (X[i-1] == Y[j-1])
         L[i][j] = L[i-1][j-1] + 1;
  
       else
         L[i][j] = max(L[i-1][j], L[i][j-1]);
     }
   }
   /* L[m][n] contains length of LCS for X[0..n-1] and Y[0..m-1] */
   return L[m][n];
}


	// PRINTING LCS _ COLOCAR ISSO ANTES DE ENCERRAR A FUNCAO ITERATIVA
	
   // Following code is used to print LCS
   int index = L[m][n];
 
   // Create a character array to store the lcs string
   char lcs[index+1];
   lcs[index] = '\0'; // Set the terminating character
 
   // Start from the right-most-bottom-most corner and
   // one by one store characters in lcs[]
   int i = m, j = n;
   while (i > 0 && j > 0)
   {
      // If current character in X[] and Y are same, then
      // current character is part of LCS
      if (X[i-1] == Y[j-1])
      {
          lcs[index-1] = X[i-1]; // Put current character in result
          i--; j--; index--;     // reduce values of i, j and index
      }
 
      // If not same, then find the larger of two and
      // go in the direction of larger value
      else if (L[i-1][j] > L[i][j-1])
         i--;
      else
         j--;
   }
 
   // Print the lcs
   cout << "LCS of " << X << " and " << Y << " is " << lcs;
}	


//-----------------------------------------------------------------












//======================= Dijktra ================================
// complexidade: 
vi dist(V, INF); dist[s] = 0; 
priority_queue< ii, vector<ii>, greater<ii> > pq; pq.push(ii(0, s));
                             
while (!pq.empty()) {                                           
	int d = pq.top().first;
	int u = pq.top().second;
	pq.pop();
	
	if (d > dist[u]) continue;  

	for (int j = 0; j < (int)AdjList[u].size(); j++) {
		ii v = AdjList[u][j]; 
		
		if (dist[u] + v.second < dist[v.first]) {
			dist[v.first] = dist[u] + v.second;    
			pq.push(ii(dist[v.first], v.first));
		} 
	} 
}
// ==================================================================



//=============== ARTICULATION_POINT_AND_BRIDGE ====================
void ArticulationPointAndBridge( int u){
	dfs_low[u] = dfs_num[u] = descoberta++;
	
	for(int j = 0 ; j < (int)G[u].size() ; ++j){
		ii v = G[u][j];
		
		if(dfs_num[v.first] == NAOVISITADO)
			dfs_pai[v.first] = u;
		if(u == dfsRoot) rootChildren++; // caso especial
		
		ArticulationPointAndBridge(v.first);
		
		if(dfs_low[v.first] >= dfs_num[u]) // ponto de articulacao
			articulation_vertex[u] = true;
			
		if(dfs_low[v.first] > dfs_num[u]) // pontes
			printf("PONTE: %d %d\n",u,v.first);
		
		dfs_low[u] = min(dfs_low[u],dfs_low[v.first]);	// att
	}	
	else if(v.first != dfs_pai[u]){
		dfs_low[u] = min(dfs_low[u],dfs_num[v.first]); // att
	}
}

~ INSIDE INT MAIN()
	
	descoberta = 0; dfs_num.assign(V,NAOVISITADO); dfs_low.assign(V,0);
	dfs_pai.assign(V,0); articulation_vertex.assign(V,0);
	
	printf("PONTES... :\n");
	for(int i = 0 ; i < V ; ++i)
		if(dfs_num[i] == NAOVISITADO){
			dfsRoot = i; rootChildren = 0; articulationPointAndBridge(i);
			articulation_vertex[dfsRoot] = (rootChildren > 1); // CASO ESPECIAL
		}
	// em 'articulation_vertex' estara marcado os vertices de corte...
	
//==================================================================




//----------------------------- Floyd Warshall -----------------------
// Complexidade: O(V³)
// MATRIZ DE ADJACENCIA!
	
	for(int k = 0 ; k < V ; ++k)
		for(int i = 0 ; i < V ; ++i)
			for(int j = 0; j < V ; ++j)
				G[i][j] = min(G[i][j],G[i][k] + G[k][j]);	
//--------------------------------------------------------------------




//=========================  TARJAN ===================================
// complexidade : O(V+E)
vi dfs_num,dfs_low,S,visited;

void tarjanSCC(int u){
	dfs_low[u] = dfs_num[u] = descoberta++; // dfs_low[u] <= dfs_num[u]
	S.push_back(u); // ordem de visitação
	visited[u] = 1
	
	for(int j = 0 ; j < (int)G.size(); ++j){
		ii v = G[u][j];
		if(dfs_num[v.first] == NAOVISITADO)
			tarjanSCC(v.first);
		if(visited[v.first])
			dfs_low[u] = min(dfs_low[u] , dfs_low[v.first]);
	}
	
	if(dfs_low[u] == dfs_num[u]){ // raiz da SCC
		printf("SCC %d:",++numSCC);
		while(1){
			int v = S.back();
			S.pop_back();
			visited[v] = 0;
			printf(" %d",v);
			if(u == v) break;
		}printf("\n");
	}
}

// INSIDE INT MAIN()

	dfs_num.assign(V,NAOVISITADO);
	dfs_low.assign(V,0);
	visited.assign(V,0);
	descoberta = numSCC = 0;

	for(int i = 0 ; i < V ; ++i)
		if(dfs_num[i] == NAOVISITADO)
			tarjanSCC(i);
//====================================================================




//============================= PRIM ===============================
///complexidade: O(E log V)
vi taken;  			   // global
priority_queue<ii> pq; // global < peso_da_aresta , visinho>

void process(int vtx){
	taken[vtx] = 1; 
	for(int j = 0; j < (int) G[vtx].size() ; ++j){
		ii v = G[vtx][j];
		if(!taken[v.first]) 
			pq.push(ii(-v.second,-v.first));
	}
}

int PRIM(){ // coloca isso na main mesmo
	taken.assign(V,0);
	process(0); // processa o primeiro vertice
	int mst_cost = 0;
	
	while(!pq.empty()){
		ii front = pq.top(); pq.pop();
		int u = -front.second;
		int w = -front.first;
		
		if(!taken[u]) // processa a caraiada toda
			mst_cost += w,process(u);
	}
	
	return mst_cost;
}
//==================================================================


/*_________________________________________________________________*/
// int N = Numero maximo de elementos na mochila

int pd[MAX_DISP][MAX_IDX];
int peso[QTD_PESO],preco[QTD_PRECO]

// disp -> peso disponivel
int mochila(int disp, int idx){
	
	if(disp == 0 || idx == N) return 0;
	
	int &ref = pd[disp][idx];
	
	if(ref != -1) return ref;
	
	if(disp >= peso[idx])
		return ref = max(preco[idx]+mochila(disp-peso[i],idx+1) ,
						 mochila(disp,idx+1));
	return ref = mochila(disp,idx+1);					 
}
/*_________________________________________________________________*/




///_______________________________________________________________________
int KADANE(int* arr,int tam){
	
	int soma = 0;
	int soma_maxima = -INF;
	
	int inicio = 0; // posicoes de inicio e 
	int fim = 0; // fim do subarray de soma maxima
	int s = 0; // marca o inicio temporario do subarray
	
	for(int i = 0 ; i < tam ; ++i){
		soma += arr[i];
		
		if(soma > soma_maxima){
			soma_maxima = soma; // atualiza a soma maxima	
			inicio = s;
			fim = i;
		}		
		if(soma < 0){
			 soma = 0; // se negativou a soma, zera	
			s = i+1;
		}	
	}	
	// inicio: posicao onde  subarray começa
	// fim: posicao onde o subarray termina
	
	return soma_maxima;
}
/// _____________________________________________________________________




/*_______________________________Union_Find___________________________*/
	
vi pai(TAMANHO_MAXIMO);

void inicializa_UnionFind(int TAM){
	for(int i = 0 ; i < TAM ; ++i){
		pai[i] = i;
	}
}
	
int findSet(int i)	{
	return (pai[i] == i? i : pai[i] = findSet(pai[i]));	
}
	
void UnionSets(int i , int j){
	int x = findSet(i);
	int y = findSet(j);
	if(x != y){ 		// somente se pertencerem a 
		pai[x] = y;		// conjuntos diferentes que faremos a uniao
	}
}

bool isSameSet(int i, int j){
	return findSet(i) == findSet(j);
}
/*_________________________________________________________________________*/




///----------------------------------------------------------------------------
int Kruskal(int qtdVertices){
	// vector<iii> G; <peso,vertice inicio, vertice final>
	// pair<int, ii> iii;					
	
	// da o reset na UniaoFind, isto é, pai[i] = i;
	
	sort(G.begin(),G.end()); // ordena os vertices
	
	int mst_cost = 0;
	
	inicializa_UnionFind(G.size());
	
	for(int i = 0 ; i < (int) G.size() ; ++i){
		iii front = G[i];
		if(!isSameSet(front.second.first,front.second.second)){
			mst_cost += front.first;
			UnionSets(front.second.first,front.seconf.second);
		}
	}
	return mst_cost;	
}
///------------------------------------------------------------------------------





///---------------------------------------------------------------------------		
vi grauentrada;				/// grau de entrada de cada vertice
vector<vi> G; 				/// GRAFO G[u].push_back(v); u -> v
int N; 						/// NUMERO DE VERTICES
vi ts;						/// ORDENACAO TOPOLOGICA
bool TOPOLOGICAL_SORT1(){
	
	queue<int> q; 
	for(int i = 0 ; i < N ; ++i)			/// colocar na fila todos
		if(grauentrada[i] == 0) q.push(i);	/// que podem ser visitados
											/// sem pre-requisitos de visita
										    /// (sem ter que visitar outros)

	int explorados = 0;	/// total de vertices explorados ate o final do BFS
		
	while(!q.empty()){
		int u = q.front();
		q.pop();
		
		ts.push_back(u); /// aqui e formada a ordenacao topologica
		
		for(int i = 0 ; i < (int) G[u].size() ; ++i){
			int v = G[u][i];
			if(--grauentrada[v] == 0){ // estamos "retirando" o vertice u do grafo
				q.push(v);			   // entao vamos "tirar" suas conexoes, isto é
			}						   // decrementar o grau de entrada de seus vizinhos
		}
		
		explorados++; // ao final do for, o vertice 'u' foi explorado
	}	
	
	return (explorados == N); /// returna TRUE caso nao tenha ciclo
							  /// return FALSE caso tenha ciclo
	
	/*	INSIDE MAIN
	int N = 100;
	G.assign(N,vi());
	grauentrada.assign(N,0);
	ts.clear();*/						  			  
}
///---------------------------------------------------------------------



///=====================================================================
vi ts;
//vector<vii> G; <vertice vizinho, custo p/ chegar ao vertice vizinho>
// se nao for ponderado usa só um vi mesmo.
// ideia de ordenacao por etapa, "Pre-Requisitos" para materias...
bool TOPOLOGICAL_SORT2(){
	dfs_num[u] = VISTED;
	for(int j = 0 ; i < G[u].size() ; ++j){
		ii v = G[u][j];
		if(dfs_num[v.first] == UNVISITED) 
			TOPOLOGICAL_SORT2(v.first);
	}
	ts.push_back(u);
	
	/* 	INSIDE INT MAIN()
	 * 	ts.clear();
	 * 	memset(dfs_num,UNIVISITED,sizeof dfs_num);
	 * 	for(int i = 0 ; i < V ; ++i){
	 * 		if(dfs_num[i] == UNIVISITED)
	 * 			TOPOLOGICAL_SORT2(i);
	 *	}
	 * 
	 * for(int i = ts.size()-1 ; i >= 0 ; --i){
	 *		printf("%d ",ts[i]);
	 * }puts("");
	 */
}


///=====================================================================







//-------------------------- SEGMENT TREE ---------------------------------------
int vet[MAXN];		// global
int st[4*MAXN];		// global
 
void build(int root, int l, int r) {	// 'vet' ja deve estar lido
    if(l == r) {
        st[root] = vet[l];
        return;
    }
    int noL = 2*no,noR = 2*no+1;
    int middle = (l+r)/2;
    
    build(noL, l, middle);
    build(noR, middle+1, r);
    st[root] = st[noL] + st[noR];
}

// atualiza uma unica posicao 'pos'
void update(int no, int l, int r, int pos, int valor) {
    if(!(l <= pos && pos <= r))return; 
    
    if(l == r && l == pos) {
        st[no] = valor; return;
    }
    
    int noL = 2*no, noR = 2*no+1;
    int middle = (l+r)/2;
    update(noL, l, middle, pos, valor);
    update(noR, middle+1, r, pos, valor);
    st[root] = st[noL] + st[noR];
}
 
// consulta uma faixa de indices[i,j] (soma, mult...) 
int query(int no, int l, int r, int i, int j) {
    if(l > j || r < i)  return 0;
    
    if(l >= i && r <= j) return st[no];    

    int noL = 2*no, noR = 2*no+1;
    int middle = (l+r)/2;
 
    return 	query(noL, l , middle, i, j)+
			query(noR, middle+1,r, i, j);
}   
//----------------------------------------------------------------------------------




// =============== SEGMENT TREE WITH LAGY PROPAGATION  ===========
int vet[MAXN];		// global
int lazy[MAXN*4];	// global
int st[MAXN*4];		// global


void buildLazy(int root, int l, int r){
	
	if(l == r){ st[root] = vet[l]; return;}
	
	int noL = root<<1;
	int noR = noL +1;
	int middle = (l+r)/2;
	
	buildLazy(noL,l,middle);
	buildLazy(noR,middle+1,r);
	
	st[root] = st[noR] + st[noL];
}

void prop(int root,int noL,int noR, int middle,int l, int r){
	
	// propagando a atualização de root para os filhos noR e noL...
	lazy[noL] += lazy[root]; 
	lazy[noR] += lazy[root]; 
	// entao quando chegar em noL e noR, se for necessario atualizaremos seus fihos
	
	// atualiza somente os filhos de root...
	st[noL] += lazy[root] * (middle - l + 1); // (valor de att)*(qtd de filhos)
											  // todos os filhos deste nó
	st[noR] += lazy[root] * (r - (middle+1) + 1);// (valor de att)*(qtd de filhos) 
												 // todos filhos deste nó 				
	lazy[root] = 0;	// propagou o que tinha em root, entao zera...
}


void updateLazy(int root, int l, int r, int posL, int posR, int value){
	
	if(posL > r || posR < l) return; // fora do intervalo de atualização que queremos
	
	if(posL <= l && posR >= r){ // o intervalo entre [l,r] pertente ao intervalo de [posL,posR]
		
		st[root] += (r-l+1)*value; // todos os filhos * valor de atualizacao para cada filho
		/// meio que acumula a atualização.. deixa pra depois
		lazy[root] += value;
		// temos que atualizar os filhos desse cara agora, cada um deve receber value
		return;		
	}
	
	int noL = root<<1;
	int noR = noL+1;
	int middle = (l+r)/2;
	
	if(lazy[root]){ prop(root,noL,noR,middle,l,r); } 
	
	updateLazy(noL,l,middle,posL,posR,value);
	updateLazy(noR,middle+1,r,posL,posR,value);
	
	st[root] = st[noL] + st[noR];
}

// ---l-----r--
//-----i--j---

int queryLazy(int root, int l , int r , int i, int j){
	
	if(i > r || j < l) return 0;
	
	if(l >= i && r <= j) return st[root];
	
	int noL = root<<1;
	int noR = noL+1;
	int middle = (l+r)/2;
	
	if(lazy[root]){ prop(root,noL,noR,middle,l,r); }
	
	return queryLazy(noL,l,middle,i,j) + queryLazy(noR,middle+1,r,i,j);
}
// ==============================================================


//---------------------------------- fenwick -------------------------

int v[MAXN];
int ft[MAXN];
 
void update(int pos, int valor) {
    for(	; pos < MAXN ; pos += (pos&-pos))
        ft[pos] += valor;
}
 
int query(int pos) {
    int soma = 0;
    for(	; pos > 0; pos -= (pos&-pos))
        soma += ft[pos];
    return soma;
}
// -------------------------------------------------------------------


// =================== TSP ========================================
const int N = 20;
const int inf = 12345678;
 
int dis[N][N];
int pd[N][1 << N];
int n, s;
 
int f(int x, int mask) {
    if(mask == (1 << n) - 1 && x == s) return 0;
    if(pd[x][mask] != -1) return pd[x][mask];
    pd[x][mask] = inf;
    for(int i = 0; i < n; ++i) {
        if(dis[x][i] == inf) continue;
        pd[x][mask] = min(pd[x][mask],
        dis[x][i] + f(i, mask | (1 << i)));
    }
    return pd[x][mask];
}
 
int main() {
    memset(pd, -1, sizeof pd);
    f(s, 1 << s);
    return 0;
}
//==================================================================


















int main(){}





