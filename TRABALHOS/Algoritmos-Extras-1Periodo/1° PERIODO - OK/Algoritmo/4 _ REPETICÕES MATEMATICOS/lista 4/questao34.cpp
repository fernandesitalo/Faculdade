#include <iostream>

using namespace std;

int main()
{
	int num,den,sinal; // declaracao das variaveis inteiras 
	long double soma,termo;  // variaveis reais 
	
	//variaveis de inicializacao
	termo = 1.0/225.0;
	soma = termo;
	sinal = -1 ;
	num = 2;	

	for( den = 14 ; den >= 1 ; den-- , num *= 2) // estrutuara de repeticao progamada 
	{
		termo = (float)num / (den*den)* sinal;  // termos 
		soma += termo;	//somatorio dos termos	
		sinal *= -1;  // alternacia dos sinais 
	}
	cout <<"A soma dos termos e igual "<<soma<<endl;
	

}
