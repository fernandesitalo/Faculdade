#include <bits/stdc++.h>
using namespace std;

//---------------------------------------------------------------------------------------------------------------------

#define MAXN 1111
#define MAXV 1111

int N,disp;
int peso[MAXN];
int valor[MAXN];
int dp[MAXN][MAXV];


int DP[MAXN]; // apenas para a mochila com repetição
int mochilaRepeticao( int disp, int n)
{	// a matriz precisa ser prenchida de -1 antes
	if(disp<=0) return 0;
	if(DP[disp] != -1 ) return DP[disp];
	DP[disp] = 0;
	for(int i = 0; i < n ; i++)
		DP[disp] = max(valor[i] + mochilaRepeticao(disp-peso[i],n),DP[disp]);
	return DP[disp];
}

void rec(int i, int disp) // reconstrução da mochila boleana recursiva
{
	if(i >= N || disp <= 0)	return ;
	if(peso[i] <= disp){
		if( dp[i][disp] == valor[i] + mochila( i+1 , disp-peso[i] ) )
		{
			cout<<i<<endl; // O elemento i faz parte da solução otima
			rec( i+1 , disp-peso[i] );
		}
		else rec( i+1 , disp ); 
	}
	else rec( i+1 , disp-peso[i] );
}

//---------------------------------------------------------------------------------------------------------------------

// ##########################   >>>  Longest incresing subsequence

#define N 111
int vet[N];

int lis(int n) // longest incresing subsequence normal --> O(n^2)
{	// n é o tamanho do vetor
	int L[n];
	for(int i = 0; i < n ; i++)
	{
		L[i] = 1;
		for(int j = i-1 ; j >= 0 ; j--)
		if( vet[j] < vet[i] && L[i] < L[j] +1) L[i] = L[j]+1;
	}
	int maximo = 0;
	for( int i = 0; i < n ; i++ ) maximo = max(maximo,L[i]);
	return maximo;
}

int lisRec1(int n) // Calculo do lis e contrução do vetor de reconstrução
{
	int L[n];
	int filho[n];
	int resp = 0;
	int start;
	
	for(int i = n-1; i >= 0;i--)
	{
		L[i] = 1;
		filho[i] = -1;
		
		for(int j = i+1;j<n ; j++){
			if( vet[i] < vet[j] && L[i] < L[j] +1){ 
				L[i] = L[j]+1;
				filho[i] = j;// define a ordem para a reconstrução
			}
		}	
		if(L[i] > resp){
			resp = L[i];
			start = i;
		}
	}
	
	for(int i = start;i!=-1;i = filho[i]) cout<<i<<endl; // imprime a maior subsequencia, i representa o indice
	return resp;
}

int lisRec2(int n) // Construir a longest increasing subsequence em um vector
{
	vector<	vector<int> >L(n);
	vector<int> maximo;
	
	for(int i = 1;i<n;i++)
	{
		for(int j = 0; j < i; j++)
			if(vet[j] < vet[i] && L[i].size() < L[j].size()+1) L[i] = L[j];
		L[i].push_back(vet[i]);
	}
	maximo = L[0]; 	
	for(int i = 0; i < n;i++)
		if(maximo.size() < L[i].size()) maximo = L[i];
	// é possivel imprimir a sequencia , sendo ela contida dentro do vector maximo
	return maximo.size();
}

//--------------------------------------------------------------------------------------------------------------------

// ##########################   >>>  Longest Comon subsequence



// a[0] = '$'; b[0] = '#'; // a posição inicial das strings devem ser diferentes
int LcsIterativo(int n1, int n2) // bottonup approach -->>> O(n1*n2)
{
	// a matriz precisa ser zerada antes
	for(int i = 1 ; i <=n1  ; i ++)
		for(int j = 1; j <= n2 ;j++)
			if(a[i] == b[j]) dp[i][j] = 1 + dp[i-1][j-1];
			else dp[i][j] = max(dp[i-1][j],dp[i][j-1]);
	return dp[n1][n2];
}

int dp2[MAXN][MAXN];
int CNLCS(int i, int j) // contar o numero de lcs distintas, necessario usar o lcs iterativo(bottonup)
{
	// a matriz precisa ser prenchida de -1 antes
	if( i<=0 || j<= 0) return 1;
	if(dp2[i][j] != -1) return dp2[i][j];
	if(a[i] == b[j]) return dp2[i][j] = CNLCS(i-1,j-1);
	
	if(dp[i-1][j] != dp[i][j-1])
	{
		if(dp[i-1][j] > dp[i][j-1] )return  dp[i][j] = CNLCS(i-1,j);	
		return  dp[i][j] = CNLCS(i,j-1);	
	}
	if(dp[i-1][j] == dp[i-1][j-1]) return  dp[i][j] = CNLCS(i-1,j) + CNLCS(i,j-1) - CNLCS(i-1,j-1);
	return  dp[i][j] = CNLCS(i-1,j) + CNLCS(i,j-1);
}

//-------------------------------------------------------------------------------------------------------------------

// ##########################   >>>  Longest Palindromo

// string a
int LP(int i, int j, int n1, int n2)
{
	if(i == j) return 1;
	if(i+1 == j){
		if(a[i] == a[j]) return 2;
		return 1;	
	}
	if(dp[i][j] != -1) return dp[i][j];
	if(a[i] == a[j]) dp[i][j] = 2 + LP(i+1,j-1,n1,n2);
	else dp[i][j] = max(LP(i,j-1,n1,n2),LP(i+1,j,n1,n2));
	return dp[i][j];
}

//-------------------------------------------------------------------------------------------------------------------

// ##########################   >>>  soma maxima de um vetor 1d

int sm()
{
	int sum = 0,ans = 0;
		
	for(int i = 0; i < N; i++)
	{
		sum += vet[i];
		ans = max(sum,ans);
		if(sum < 0) sum = 0;
	}
	return sum;
}
