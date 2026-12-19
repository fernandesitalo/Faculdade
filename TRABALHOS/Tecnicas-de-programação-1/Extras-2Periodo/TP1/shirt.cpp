#include <stdio.h>



int main()
{
	
	
	
	float xg,yg,xc,yc,x,y,distc,distg;
	int n;
	bool aux;
	
	while(scanf(" %d%f%f%f%f",&n,&xg,&yg,&xc,&yc) != EOF)
	{
	scanf(" %d %f %f %f %f",&n,&xg,&yg,&xc,&yc);		
		aux = false;
		
		for(;n;n--)
		{
			scanf(" %f %f",&x,&y);
			
			distg = (x-xg)*(x-xg) + (y-yg)*(y-yg);
			distc = (x-xc)*(x-xc) + (y-yc)*(y-yc);
			
			if(2*distg <= distc)
			{
				printf("The gopher can escape through the hole at (%.3f,%.3f).\n\n",x,y);
				
				aux = true;			
			}
			
		}
		
		if(!aux)		
			printf("The gopher cannot escape.\n\n");
	}
	return 0;
}
