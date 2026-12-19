#include <iostream>
#include <cmath>

using namespace std;

int main()
{
	int f,n,fat = 1; //declaracao e atricuicao de valores as variaveis inteiras 
	float termo = 1,soma = 63;	// declaracao e atricuicao de valores as variaveis reais
	
	for(f = 1,n = 61; fabs(termo) >= 0.0000001; f++ , n = n-2)
	{
		fat *= f; // calculo fatorial
		termo = (float) n/fat; 
		soma += termo;
	}	
	f=f+1;
	//exibicao dos dados de saida 
	cout << "vezes: "<<f<<endl;
	cout << "soma: "<<soma<<endl;
}
