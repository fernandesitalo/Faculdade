#include <iostream>

using namespace std;

int main()
{
	// declaracao das variaveis necessarias 
	float n1,n2,media;
	
	// obtencao dos dados de entrada
	cout << "Digite a nota 1 e tecle 'Enter': ";
	cin >> n1;	
	cout << "Digite a nota 2 e tecle 'Enter': ";
	cin >> n2;
	
	//calculos 	
	media = ((n1*4) + (n1*6)) / 10;  
	
	//exibicao dos resultados de saida 
	cout << "\nA media eh "<<media<<endl;
	
	return 0;
}
