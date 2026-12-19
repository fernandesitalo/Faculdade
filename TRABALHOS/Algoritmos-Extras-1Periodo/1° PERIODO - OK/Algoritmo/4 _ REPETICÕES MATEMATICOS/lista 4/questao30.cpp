#include <iostream>
#include <cmath>

using namespace std;

int main ()
{
	float a,i;
	long double seno;
	cout.precision(2);
	cout << "        Angulo      |       Seno      "<<endl;
	cout << "     ---------------|--------------"<<endl;
	
	for(i = 0.0 ; i <= 6.3 ; i = i + 0.1 )
	{
		seno = i - pow(i,3)/6.0 + pow(i,5)/120.0 - pow(i,7)/5040.0;
		
		cout <<fixed<< "         "<<i<<"       |       "<<seno<<endl;
		cout << "     ---------------|--------------"<<endl;
	
	}
}
