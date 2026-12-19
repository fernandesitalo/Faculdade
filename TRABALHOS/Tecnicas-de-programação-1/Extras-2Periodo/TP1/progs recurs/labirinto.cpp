#include <stdio.h>
#include <iostream>
using namespace std;

bool caminho(char ** mat,int i, int j, int xf,int yf,int linha,int coluna)
{
	/// BASE DA BUSCA  //
	if(i == linha || j == coluna || i < 0 || j < 0 || mat[i][j] != ' ') // se for verdade uma dessas condicoes 
		return false;													// paramos a busca
	
	if(i == xf && j == yf)  /// FINALIZA A FUNCAO RECURSIVA, RETORNANDO VERDADEIRO PARA O CAMINHO "PERCORRIDO"
	{
		mat[i][j] = 'M';
		return true;
	}
	
	mat[i][j] = '*'; // "PINTA"
	
	if(caminho(mat,i,j+1,xf,yf,linha,coluna)) /// PREFERENCIA 1 - PIXEL LATERAL DIREITO
		return true;
		
	if(caminho(mat,i+1,j,xf,yf,linha,coluna)) /// PREFERENCIA 2 - PIXEL INFERIOR
		return true;	
		
	if(caminho(mat,i,j-1,xf,yf,linha,coluna)) /// PREFERENCIA 3 - PIXEL LATERAL ESQUERDO
		return true;
	
	if(caminho(mat,i-1,j,xf,yf,linha,coluna)) /// PREFERENCIA 4 - PIXEL SUPERIOR
		return true; 
	
	mat[i][j] = '!'; // "DESPINTA" -- JA PASSOU POR ESE PIXEL, E TA VOLTANDO!!
	
	return false; // FORAM ANALISADAS AS QUATRO DIRECOES, TODAS "BLOQUEADAS", ENTAOO CAMINHO NAO E AQUELE
				  // IREMOS VOLTAR ATE ACHAR UM PIXEL QUE TENHA CAMINHO LIVRE
				  // CADA PIXEL QUE VOLTAMOS, SERAM ANALISADAS AS OUTRAS 3 POSSIBILIDADES POSSIVEIS
				  // JA QUE FORAM ANALISADAS
}
/* 
 * OBS.: A BUSCA E FINALIZADA SE ACHAMOS O MINOTAURO(EM SUAS COORDENANDAS ESPECIFICAS) OU
 * 		 SE APOS PERCORRER TODAS POSSIBILIDADES, VOLTAMOS A POSICAO INICIAL, RETORNANDO FALSE PARA A 1ª FUNCAO, DA RECURSIVDD
 */

int main()
{
	int n,i,j,xi,yi,xf,yf,linha,coluna;
	
	scanf(" %d",&n);	
	for(;n;n--)
	{
		scanf(" %d %d",&linha,&coluna);		
		
		/// ALOCA A MATRIZ DINAMICAMENTE ///
		char **mat = new char*[linha];				
		for(i = 0 ; i < linha ; i++)
		{
			mat[i] = new char[coluna];
		}
		
		
		cin.ignore();
		for(i = 0 ; i < linha ; i++)
		{
			cin.getline(mat[i],coluna+1); /// LEITURA COM GETLINE PARA LER OS ESPAÇOS!!!!!!!
		}					// COLUNA+1 PARA LER O \0 NO FINAL DA CADEIRA DE CARACTERES							
		
		
		// LEITURA DA POSICAO INICIAL E FINAL DO PERSONAGEM
		scanf(" %d %d %d %d",&xi,&yi,&xf,&yf);			
			
		
		if(caminho(mat,xi,yi,xf,yf,linha,coluna))
		{
			printf("\n\nACHAMOS UM CAMINHO !!!\n\n");
			for(i = 0; i < linha ; i++)
			{
				for(j = 0; j < coluna ; j++)
				{
					printf("%c",mat[i][j]);
				}
				printf("\n");
			}
		}
		else
			printf("\nNAO FOI POSSIVEL ENCONTRAR O MINOTAURO.\n");					
		
		/// DESALOCA A MATRIZ ALOCADA DINAMICAMENTE ///
		for(i = 0 ; i < linha ; i++)
			delete mat[i];			
		delete []mat;				
	}
	return 0;
}
