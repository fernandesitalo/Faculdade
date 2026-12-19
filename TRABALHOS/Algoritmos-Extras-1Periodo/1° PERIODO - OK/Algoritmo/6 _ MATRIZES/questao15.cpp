#include <iostream>

using namespace std;

int main()
{
	int mat[20][20];
	
	int indep[20];
	
	float vet_x[20];
	
	int i,j,k,n,aux;
	
	cout << "Quantidade de Equacoes: ";
	cin >> n;
	
	for(i = 0 ; i < n ; i++)
	{
		cout << "Digite os termos da "<<i+1<<" equacao: "<<endl;
		
		for(j = 0 ; j <= i ; j++)
		{
			cin >> mat[i][j];
		}
	
		cout << "Termo Independente Equacao "<<i+1<<" : ";
		cin >> indep[i];
	}
	
	
	for(i = 0 ; i < n ; i++) 
	{
		aux = 0;
							
			for(k = 0 ; k < i ; k++) 
			{				
				aux += (mat[i][k] * vet_x[k]); // somatorio dos termos anteriores 
				cout <<"==="<<aux<<endl;
			}
								
		vet_x[i] = (indep[i] - aux)/ mat[i][i];	
	}
	
	
	for(i = 0; i < n ; i++)
	{
		cout << "Raiz da equacao "<<i+1<<" : "<<vet_x[i]<<endl;		
	}
	

	
	
	
	
	
	
	
}
