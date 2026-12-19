#include<iostream>

using namespace std;

int main ()
{
	char resp;
	float valor;
	
	cout << "Informe o valor basico do carro : R$";
	cin >> valor;
	
	
	cout << "\n\n------------------ ADCIONAIS ------------------"<<endl;
	
	cout << "     Ar condicionado       R$ 3.000,00"<<endl;
	cout << "     Direcao Hidraulica    R$ 2.500,00"<<endl;
	cout << "     Pintura Metalica      R$  800,00"<<endl;
	cout << "     Vidros Eletricos      R$ 1.000,00"<<endl;
	cout << "-----------------------------------------------"<<endl;
	
	
	cout << "\nAdicionar ao carro ar condionado ? (s/n)"<<endl;
	cin >> resp;
	
	if(resp == 's' || resp == 'S')
	{
		valor = valor + 3000;
	}
	
	while(resp != 'S' && resp != 's' && resp != 'N' && resp != 'n')
	{
		cout << "FAVOR DIGITE UMA RESPOSTA VALIDA: ";
		cin >>resp;
	}
	
	cout << "Adicionar ao carro Direcao Hidraulica ? (s/n)"<<endl;
	cin >> resp;

		if(resp == 's' || resp == 'S')
		{
			valor = valor + 2500;
		}
		
		while(resp != 'S' && resp != 's' && resp != 'N' && resp != 'n')
		{
			cout << "FAVOR DIGITE UMA RESPOSTA VALIDA: ";
			cin >>resp;
		}
		
		
		
		
	
	cout << "Adicionar Pintura Metalica ao carro ? (s/n)"<<endl;
	cin >> resp;
	
			if(resp == 's' || resp == 'S')
			{
				valor = valor + 800;
			}	
			while(resp != 'S' && resp != 's' && resp != 'N' && resp != 'n')
			{
				cout << "FAVOR DIGITE UMA RESPOSTA VALIDA: ";
				cin >>resp;
			}
	
	cout << "Adcionar Vidros Eletricos ao carro ? (s/n)"<<endl;
	cin >> resp;
	
				if(resp == 's' || resp == 'S')
				{
					valor = valor + 1000;
				}
				
				while(resp != 'S' && resp != 's' && resp != 'N' && resp != 'n')
				{
					cout << "FAVOR DIGITE UMA RESPOSTA VALIDA: ";
					cin >>resp;
				}
	cout << "\nO preco total do carro eh R$"<<valor<<endl;
}
