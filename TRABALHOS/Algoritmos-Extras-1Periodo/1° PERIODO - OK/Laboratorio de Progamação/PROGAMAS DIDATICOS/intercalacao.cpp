#include <iostream>		
using namespace std;		
int main()
{
	int num_a,num_b,i,ia,ib;
	int A[100],B[100],C[200];
	
	
	cout << "Quantidade de elementos do Vetor A: ";
	cin >> num_a;
	cout << "Digite os elementos do vetor A, ja orenados"<<endl;	
	for(i=0;i<num_a;i++)
	{
		cin >> A[i];
	}
	
	
	cout << "Quantidade de elementos do Vetor B: ";	
	cin >> num_b;
	cout<<"Digite os elementos do Vetor B,ja ordenados"<<endl;	
	for(i = 0; i < num_b; i++)
	{
		cin>>B[i];
	}
	
	ia = 0; // contador vetor A
	ib = 0;  // contador vetor B
	
	for(i = 0; i <(num_a + num_b); i++)
	{
		
		if((ia < num_a) && (ib < num_b))
		{
			if(A[ia] <= B[ib])
			{
				C[i] = A[ia];
				ia++;
			}
			
			else
			{
					C[i] = B[ib];
					ib++;				
			}
		}
		
		
		else
		{
			if(ia < num_a)
			{
				C[i] = A[ia];
				ia++;
			}
			else
			{
				C[i] = B[ib];
				ib++;				
			}
		}	
	}
	
	for(i = 0 ; i < (num_a+num_b); i++)
	{
		cout<<"   "<< C[i];
	}
}	
