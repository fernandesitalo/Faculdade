#include <iostream>
#include <math.h>

using namespace std;

int main()
{
	float x,xsen,xcos,xtan; // declaracao das variaveis 
	
	cout<< "ATENCAO!\nO progama calcula o SENO , COSSENO e a TANGENTE de um angulo X ..."<<endl;   
	
	cout << "\nFavor,digite o valor do angulo em GRAUS e tecle 'Enter': ";
	cin >> x;
	
		// calculos  
		xsen = sin(x*M_PI/180);// conversão de graus para radianos  ''graus*pi/180''
		xcos = cos(x*M_PI/180);
		xtan = tan(x*M_PI/180);
	
	//exibicao dos resultados de saida 
	cout << "\nSeno: "<<xsen<<endl;
	cout << "Cosseno: "<<xcos<<endl;
	cout << "Tangente: "<<xtan<<endl;
	
	return 0;	// fim do progama
}
