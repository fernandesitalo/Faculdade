#include <bits/stdc++.h>
using namespace std;




int main(){
	
	freopen("Aleatorio.txt","w",stdout);
	
	int n = 10000000;
	printf("%d\n",n);
	for(int i = 1 ; i <= n ; ++i){
		printf("%d\n",(int)rand()%10000);
	}
	return 0;
}
