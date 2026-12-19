#include <iostream>
#include <stack>
#include <cctype>
using namespace std;

bool isOperator(char currentChar)
{
    if(currentChar == '+' || currentChar == '-' || currentChar == '*' || currentChar == '/' || currentChar == '^' || currentChar == '%') return true;
	return false;
}
    
bool precedence(char operator1, char operator2)
{
    if ( operator1 == '^' )
       return true;
    else if ( operator2 == '^' )
       return false;
    else if ( operator1 == '*' || operator1 == '/' )
       return true;
    else if ( operator1 == '+' || operator1 == '-' )
       if ( operator2 == '*' || operator2 == '/' )
          return false;
       else
          return true;

    return false;
}
    
string convertPosFixo(string infix)
{
	stack<char> myStack;
	string posFixa;
	
	myStack.push('(');
	for(size_t i = 0; i < infix.size(); i++)
	{
		if(isdigit(infix[i]) || isspace(infix[i])) 
			posFixa.push_back(infix[i]);
		else if(infix[i] == '(')
			myStack.push(infix[i]);
		else if (isOperator(infix[i])) {
			char oper = infix[i];
			if (isOperator(myStack.top())) {
				while(!myStack.empty() && precedence(oper, myStack.top())) {
					posFixa.push_back(myStack.top());
					myStack.pop();
				}
			}
			myStack.push(oper);	
		} else if (infix[i] == ')') {
			while(myStack.top() != '(') {
				posFixa.push_back(myStack.top());
				myStack.pop();
			}
			myStack.pop();
		}
	}
	while (!myStack.empty()) {
		posFixa.push_back(myStack.top());
		myStack.pop();
	}
	
	return posFixa;
}

int main()
{
	while(1)
	{
		string str;
		getline(cin, str);
		cout << convertPosFixo(str) << endl;
	}
	return 0;
}
