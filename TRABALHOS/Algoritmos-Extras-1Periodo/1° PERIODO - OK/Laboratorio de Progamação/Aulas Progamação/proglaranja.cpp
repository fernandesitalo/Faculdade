#include <iostream>
using namespace std;

int main()
{
	//inicio do progama
	
	int nlaranjas,unidadescaixa,sobra,totalcaixas;  //declaracao das variaveis necessarias
	float precocaixa,arrecadado; 
	

	//entrada de dados
    cout << "Favor, digite a quantidade de laranjas produzidas e tecle 'Enter': " ; 
	cin >> nlaranjas;
	
	cout << "\n\nFavor, digite o preco da caixa de laranja e tecle 'Enter':  ";  
	cin>>precocaixa;
	
	cout << "\n\nFavor, digite a quantidade de laranjas por caixa : ";        
	cin >> unidadescaixa;      		
		
	// inicio calculos 	
	totalcaixas=nlaranjas/unidadescaixa;	
	sobra=nlaranjas%unidadescaixa;	
	arrecadado=precocaixa*totalcaixas;
	
	// exibicao dos resultados de saida
	cout << "\n\nSe obteve "<<totalcaixas<<" caixas de laranja ,\ncada uma com "<<unidadescaixa<<" unidades e sobrando "<<sobra<<" laranja(s)";
	cout << "\n\nArrecadando um total de R$"<<arrecadado;        
	
	return 0;	//fim do progama	
}
