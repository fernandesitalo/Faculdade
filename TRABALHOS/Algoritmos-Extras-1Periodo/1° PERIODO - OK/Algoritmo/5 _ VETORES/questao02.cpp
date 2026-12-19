#include <iostream>

using namespace std;

int main()
{
	char frase[80]; // declaracao do vetor 
	int n,a=0,b=0,i,cont;  // declaracao das variaveis inteiras necessarias 
	
	cout << "Digite uma frase contendo 80 caracteres : "<<endl;
	
	cin.getline(frase,81);	
	
	for(n = 0 ; n < 80 ; n++)  
	{
		if(frase[n] == 32)
		{ b++; }
		
		if(frase[n] == 'a' || frase [n] == 'A')
		{ a++; }
	}
	
	cout <<"===>A frase possui "<<b<<" espacos em branco"<<endl;  //exibicao dos dados de saida 
	cout <<"===>A frase possui "<<a<<" letras 'A'"<<endl;//exibicao dos dados de saida 
}
