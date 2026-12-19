#include <iostream>

using namespace std;

int main()
{
	int n,fat = 1,x;
	double termo = 1,soma;
	
	
	cout << "Digite um numero X: ";
	cin >>x;
	


	soma = x;
	
	for(n = 1 ; n < 20; n++)
	{
		cout <<termo<<endl;
	
		fat = fat * (2 * n) * (2 * n + 1) ;
			
		termo = termo * (x * x) / fat * -1;
		
		
		soma += termo;
	}
	
	cout << "Valor calculado pela serie: "<<soma<<endl;
	
}
