#include<stdio.h>

int main(void){
	int i,m,n,cont1,cont2;//declaracao de contadores e marcadores
	int A[100],B[100],novo[200];//declaracao dos vetores
	
	printf("Numero de Termos VetorA : "); // baitolagem
	scanf("%d",&m);
	for(i=0; i<m ;i++){ 
		scanf("%d",&A[i]);// leitura vetor A
	}

	printf("Numero de Termos VetorB : ");// baitolagem
	scanf("%d",&n);
	for(i=0; i<n ;i++){
		scanf("%d",&B[i]); // leitura vetor B
	}
		
	cont1=0;
	cont2=0;
	for(i=0 ; cont1 < m && cont2 < n ; i++){ // INTERCALANDO E ORDENADO  ATE UM VETOR ACABAR	
		if(A[cont1] < B[cont2]){
			novo[i] = A[cont1];
			cont1++;
		}
		else{
			novo[i] = B[cont2];
			cont2++;
		}	
	}
	
		for(;cont1<m; cont1++,i++){ // TERMINA DE COLOCAR OS ELEMNTOS DO OUTRO VETOR Q NAO ACABOU
			novo[i] = A[cont1];
		}
		
		for(;cont2<n; cont2++,i++){ // TERMINA DE COLOCAR OS ELEMNTOS DO OUTRO VETOR Q NAO ACABOU
			novo[i] = B[cont2];
		}
		
		cont2 = m+n;
	
	printf("\nVETOR 'A' E VETOR 'B' ORDENADOS E INTERCALADOS : \n");
	for(cont1 = 0; cont1 < cont2 ; cont1++){ // EXIBE O VETOR ORDENADO E INTERCALADO
		printf("%d ",novo[cont1]);
	}
	
	printf("\n\n");
	
	
	
}
