#include <bits/stdc++.h>
using namespace std;

template <class T>
void Merge(T * arr, int middle, int l, int r){
	
	int aux[r - l + 1]; // vai ser maior <- menor -> maior
	
	int f = 0, i = 0;
	
	for(int k = l ; k <= middle ; ++k) aux[f++] = arr[k]; 
	for(int k = r ; k > middle; --k) aux[f++] = arr[k];
	f--;
	// i -> inicio do vetor auxiliar/ f -> final do vetor auxiliar
	while(f >= i){
		if(aux[i] > aux[f]) arr[l++] = aux[f--];
		else arr[l++] = aux[i++];
	}
}


template <class T>
void MergeSort(T * arr, int l, int r){
	
	if(l >= r) return;
	
	int middle = (l+r)/2;
	MergeSort(arr,  l   ,middle);
	MergeSort(arr,middle+1,   r  );
	Merge(arr,middle,l,r);
}



int main(){
	freopen("Aleatorio.txt","r",stdin);
	int n;
	scanf("%d",&n);
	long double *arr = new long double[n+1];
	for(int i = 0 ; i < n ; ++i) scanf(" %Lf",&arr[i]);
	MergeSort(arr,0,n-1);
}
