#include <iostream>

using namespace std;

int main()
{
	int i,j; // contadores (i_linha e j_coluna)
//inicializacao das matrizes de acordo com a questao	
	int A[2][4] = {7,8,4,9,2,1,7,3},
		B[2][4] = {6,9,11,15,32,19,3,4},
		C[2][4];
		
// exibicao da matriz A		
	cout << "SEJA A MATRIZ 'A'\n\n";
	for(i = 0 ; i < 2 ; i++) 
	{
		for(j = 0 ; j < 4 ; j++)
		{
			cout <<"\t"<<A[i][j];
		}
		cout <<"\n\n";
	}
	
// exibicao da matriz B	
	cout << "SEJA A MATRIZ 'B'\n\n";
	for(i = 0 ; i < 2 ; i++)
	{
		for(j = 0 ; j < 4 ; j++)
		{
			cout <<"\t"<< B[i][j];
		}
		cout <<"\n\n";
	}
	
	cout << "================================="<<endl;
	cout << "MATRIZ 'C', SENDO C = A + B \n\n";
	
// exibicao da matriz C	
	for(i = 0 ; i < 2 ; i++) 
	{
		for(j = 0 ; j < 4 ; j++)
		{
			C[i][j] = A[i][j] + B[i][j];
			cout <<"\t"<<C[i][j];
		}
		cout <<"\n\n";
	}
	
	
	
		
		
}
