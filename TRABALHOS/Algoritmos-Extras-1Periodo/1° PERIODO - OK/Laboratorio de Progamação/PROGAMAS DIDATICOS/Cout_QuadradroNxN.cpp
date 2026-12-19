#include <iostream>

using namespace std;

int main ()
{
	int num,n,i;
	char var;
	
	cout << "Informe um numero: "; 
	cin >> num;
	
	cout << "Digite uma UNICA letra ou caracter: ";
	cin >> var;
	
	for(n = 1; n <= num ; n++)// repete o laco "num" vezes formando "num" linhas e "num" colunas 
	{	
		for(i = 1; i <= num ; i++)
		{
			cout <<" "<<var<<" ";  // este laco imprime uma linha completa 
		}
		cout << endl; // comando para pular de linhas
	} 
}
