#include <iostream>

using namespace std;

int main()
{
    int i,k,e,n; // declaracao das variaveis necessarias 
	float Y,x[10],coef[20];
	long long double P;
		cout << "Digite 10 valores para x : "<<endl;;
		for(i = 0 ; i < 10 ; i++)
		{	
			cout << "Digite o valor de X: "; //obtencao dos dados de entradas 
			cin >> x[i];
		}

		cout << "Digite o numero de termos 'N' (N <= 20): "; //obtencao dos dados de entradas 
		cin >> n;
		
		for(k = 0 ; k < n ; k ++)
		{
			cout << "Digite o valor do coeficiente do termo "<<k+1<<": "; // leitura dos oeficientes 
			cin >> coef[k];
		}
		
	for(i = 0 ; i < 10 ; i++)
	{	
		P = coef[0]; // primeito termo sempre e igual ao primeiro coeficiente segundo a equacao 
		Y = 1; //Facilitar o progama a calcular X elevado a N
		
		for (e = 1 ; e < n  ; e++ )
		{
			Y *= x[i];
						
			P += (Y * coef[e]);	
		}
		
		cout << "  ==> Valor de X: "<<x[i]<<endl;
		cout << "  ==> Valor de P: "<<P<<endl;
		cout << "-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-"<<endl;
	}
}
