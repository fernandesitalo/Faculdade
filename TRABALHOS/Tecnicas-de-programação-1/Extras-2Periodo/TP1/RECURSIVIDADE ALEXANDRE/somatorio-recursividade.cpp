#include <stdio.h>


int somatorio(int n)
{
	if(n == 0)
		return 0;
	
	return somatorio(n - 1)+n;
}

int main()
{
	int num;
	
	scanf("%d",&num);
	
	printf("somatorio:  %d ",somatorio(num));
}
