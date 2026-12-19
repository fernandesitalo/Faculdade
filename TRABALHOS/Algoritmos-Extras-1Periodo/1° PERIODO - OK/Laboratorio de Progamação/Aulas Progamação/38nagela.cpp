#include <iostream>

#include <cmath>

using namespace std;

int main()
{
	int n,a;
	float x,funcao,soma = 0,termo = 1;
	long long int den=1;
	
	cout << "Sendo e^x\nDigite um numero x: ";
	cin >>x;
	
	funcao = exp(x);
		
	
	for(n = 1 ;  abs(funcao-termo) >= 0.1 ; n++)
//  for(n = 1 ;  abs(funcao-termo) >= 0.0001 ; n++)
	{		
		
		soma=soma+termo;
		den=den * n;
		termo= pow(x,n)/den;
		cout<<soma<<endl;
		cin>>a;
		//termo *= (float)x/n;		
		//soma += termo;
	}
	
	cout << "O valor de x e: "<<x<<endl;
	cout << "Valor calculado atraves da serie: "<<soma<<endl;
	cout << "Valor calculado pela funcao EXP: "<<funcao<<endl;
	cout << "Numero de Termos utilizados na serie: "<<n<<endl;	
}
