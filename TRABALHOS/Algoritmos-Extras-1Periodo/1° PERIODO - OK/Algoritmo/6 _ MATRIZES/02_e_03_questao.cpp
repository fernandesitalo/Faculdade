#include <iostream>

using namespace std;

int main()
{
	int B[100][200],
	i,j,soma;
	
	cout << "Digite os dados da matriz 100x200 na qual a questao se refere: "<<endl; // obtencao dos dados de entrada 
	for(i = 0 ; i < 100 ; i++)
	{
		for(j = 0 ; j < 200 ; j++)
		{ 
			cout << "B["<<i<<"]["<<j<<"] :";
			cin >> B[i][j];
		}
	}
	
	
	j = 40 - 1 ; // 40 coluna(contagem a partir do zero)
	
	for(i = 0,soma = 0; i < 100 ; i++)
	{
		soma += B[i][j];
	} 
	
	cout << "Soma dos elementos da COLUNA 40: "<<soma<<endl;
	
	
	
	i = 30 - 1 ; // linha 30 da matriz (contagem a partir do zero)
	
	for(j = 0,soma = 0; j < 100 ; j++)
	{
		soma += B[i][j];
	} 
	
	cout << "Soma dos elementos da LINHA 30: "<<soma<<endl;
}
