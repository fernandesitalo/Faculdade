#include <iostream>
#include <fstream>
#include <stdio.h>
#include <stdlib.h>

using namespace std;

class Aluno{
	public:
	char nome[40];
	int mat,fr;
	float n1;
};




int main()
{
	Aluno A;
	
	ifstream ARQ3("ARQ3.dat");	
		
    while(ARQ3.read((char*)&A,sizeof(Aluno)))
	{
		
		
		cout<<A.nome<<"\n"<<A.mat<<"\n"<<A.fr<<"\n"<<A.n1<<"\n\n\n";
	}
	
	ARQ3.close();

}
