#include <iostream>
#include <math.h>

using namespace std;

int main()
{
	int a,b,soma = 0,n;
	
	cout << "Digite 2 valores em orde crescente , e para cada um tecle'Enter': "; // mensagem
	// leitura dos dados de entrada do progama 
	cin >> a; 
	cin >> b;
	
	for(n = a; n <= b;n++ ) 
	{
		if((n % 2)== 0) // elevar ao cubos os numeros pares compreendidos entre dois numeros fornecidos pelo usuario 
		{
			soma += pow(n,3);
		}
	}
	cout <<"Soma de todos numeros pares elevados ao cubo: "<<soma<<endl; // exibicao dos dados de entrada 	
}
