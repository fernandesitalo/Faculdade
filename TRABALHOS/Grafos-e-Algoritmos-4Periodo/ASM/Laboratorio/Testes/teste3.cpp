#include<iostream>
using namespace std;

int main()
{
	int Y;
	
	cout << "Numero: ";
	cin >> Y;
	
	float nAnt = Y/2.0, n;
	
	for(int i = 1; i <= 20; i++){
		n = nAnt - (((nAnt * nAnt) - Y) / (2 * nAnt));
		nAnt = n;
	}
	
	cout << "Raiz = " << n << endl;
}
