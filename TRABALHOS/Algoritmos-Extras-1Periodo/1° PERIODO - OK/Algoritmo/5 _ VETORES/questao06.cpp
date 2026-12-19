#include <iostream>

using namespace std;

int main()
{
	int vet_a[250],vet_b[250]; // declaracao dos vetores 

	int i,numa,numb,a;//declaracao das variaveis necessarias 

	string clss,id; // variaveis literais 
	
	cout << "======= Para parar o progama, digite 'vazio' em identificacao ======\n\n\n";
	cout << ">>Identificacao: ";
	cin >> id;   
	
	while(id != "vazio") // condicao de parada do progama
	{
		clss = " e disjunto !!";
		
		cout << "\n       -_-_-_ ATENCAO OS VETORES PODEM TER NO MAX 250 ELEMENTOS!!! _-_-_- \n\n"; // max de elementos do vetor
		
		cout << "Numero de eletemntos do vetor A: "; 
		cin >> numa;	
		
		cout << "==>Digite os elementos: "<<endl;
		for(i = 0 ; i < numa ; i++)
		{
			cin >> vet_a[i];  // leitura dos elementos do vetor  A
		}
		
		cout << "==>Numero de eletemntos do vetor B: ";
		cin >> numb;
		
		cout << "DIgite os elementos: "<<endl;
		for(i = 0 ; i < numb ; i++)
		{
			cin >> vet_b[i]; // leitura dos elementos do vetor  B
		}
		
		
		for(i = 0 ; i < numa ; i++)
		{
			for(a = 0 ; a < numb && vet_a[i] != vet_b[a] ; a++) // se for encontrado um elemento igual entre os termos o for e encerrado 
			{}
			
			if(a < numb) // se o for e encerrado antecipadamente , ele entra desse if e execulta os comandos 
			{
				i = numa;
				a = numb;
				clss = " nao e disjuntos !!";
			}
		}
		cout << "O conjunto "<<id<<" "<<clss<<endl; // exibicao dos dados de saida 
		
	cout << "\n>>Identificacao: "; // leitura de um novo par de conjunto 
	cin >> id; 
	}
	
	
	
	
	
	
	
}
