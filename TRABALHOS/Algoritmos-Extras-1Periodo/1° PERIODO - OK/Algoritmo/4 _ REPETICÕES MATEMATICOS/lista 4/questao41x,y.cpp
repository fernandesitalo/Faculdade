#include<iostream>
#include <math.h>

using namespace std;

int main()
{
	float x,y;	
	
	cout << "Digite o valor de x: "; // obtencao dos dados de entrada
	cin >> x;	
	while(x >= 0)
	{
		y = 2.5 * cos(x/2.0);		// calculo de y de acordo com a funcao da questao 41
		cout << "x = "<<x<<"    y = "<<y<<endl;
		
		cout << "Digite o valor de x: "; // exibicao dos dados de saida 
		cin >>x;		
	}	
}
