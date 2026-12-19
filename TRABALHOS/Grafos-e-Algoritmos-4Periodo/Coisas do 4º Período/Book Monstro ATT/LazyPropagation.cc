// SEGMENT TREE LAZE PROPAGATION __________


/*
	Podemos atualizar intervalos completos em O(N)... evitando TLE
	ao atualizar cada posicao do um intervalo...

*/


#include <bits/stdc++.h>
#define MAXN 100001
#define INF_1 0x7fffffff
#define INF_2 0x3F3F3F3F
using namespace std;


int vet[MAXN];
int lazy[MAXN*4];
int st[MAXN*4];


void buildLazy(int root, int l, int r){
	
	if(l == r){ st[root] = vet[l]; return;}
	
	int noL = root<<1;
	int noR = noL +1;
	int middle = (l+r)/2;
	
	buildLazy(noL,l,middle);
	buildLazy(noR,middle+1,r);
	
	st[root] = st[noR] + st[noL];
}

void prop(int root, int l, int r){
	
	int noL = root<<1;
	int noR = noL+1;
	int middle = (l+r)/2;
	
	// propagando a atualização de root para os filhos noR e noL...
	lazy[noL] += lazy[root]; 
	lazy[noR] += lazy[root]; 
	// entao quando chegar em noL e noR, se for necessario atualizaremos seus fihos
	
	// atualiza somente os filhos de root...
	st[noL] += lazy[root] * (middle - l + 1); // (valor de atualização)*(qtd de filhos) // todos os filhos deste nó
	st[noR] += lazy[root] * (r - (middle+1) + 1);// (valor de atualização)*(qtd de filhos) // todos filhos deste nó
	
	lazy[root] = 0;	// propagou o que tinha em root, entao zera...
}


void updateLazy(int root, int l, int r, int posL, int posR, int value){
	
	// base
	if(posL > r || posR < l) return; // fora do intervalo de atualização que queremos
	
	
	if(posL <= l && posR >= r){ // o intervalo entre [l,r] pertente ao intervalo de [posL,posR]
		
		st[root] += (r-l+1)*value; // todos os filhos * valor de atualizacao para cada filho
		
		/// meio que acumula a atualização.. deixa pra depois
		lazy[root] += value;// temos que atualizar os filhos desse cara agora, cada um deve receber value
		
		return;		
	}
	
	int noL = root<<1;
	int noR = noL+1;
	int middle = (l+r)/2;
	
	if(lazy[root]){ prop(root,l,r); } 
	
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
	
	if(lazy[root]){ prop(root,l,r); }
	
	return queryLazy(noL,l,middle,i,j) + queryLazy(noR,middle+1,r,i,j);
}


int main(){
	
	memset(lazy,0,sizeof lazy);
	
	int n;
	
	scanf(" %d",&n);
	
	for(int i = 0 ; i < n ; ++i) scanf(" %d",&vet[i]);
	buildLazy(1,0,n-1);
	
	char op;
	int i,j,aux;
	
	while(1){
		scanf(" %c %d %d",&op,&i,&j);
		
		if(op == 'A'){
			scanf(" %d",&aux);			
			updateLazy(1,0,n-1,i,j,aux);			
		}
		else{
			printf("consulta = %d\n",queryLazy(1,0,n-1,i,j));
		}
	
	}
	return 0;
}
