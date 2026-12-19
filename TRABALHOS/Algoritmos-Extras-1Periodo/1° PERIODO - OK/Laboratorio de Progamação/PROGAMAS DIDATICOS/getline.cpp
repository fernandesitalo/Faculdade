#include <iostream>
using namespace std;

int main ()
{
  string name; // declaracao da variavel literal string

  cout << "Digite seu nome completo e tecle 'Enter': ";
  getline (cin,name);   // comando getline
  cout << "Ola, " << name << "!\n";

  return 0;
}
