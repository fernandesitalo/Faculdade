/*
	FIZEMOS SOMENTE IN-OUT
	
	FALTA IN-IN
	IDEIA GENIAL DO ADOLFO PARA ESTE: COLOCAR A INSTRUCAO ANTERIOR COMO DEPENDENCIA
	
	
	FALTA OUT-OUT (DEIXA EU FAZER FATORIAL QUE VAI FICAR PIKA PRA CARALEO)
	
*/


#include <bits/stdc++.h>
using namespace std;

typedef pair<int,int> ii; // first -> intrucao , second -> quantidade que falta de ciclo para executar

struct instrucao{
	int id;	// numero da instrucao
	int nc; // numero de ciclos	
	set<int> dependentes; // lista dos id's de dependencias desta instrução
	bool jafoi;
	
	instrucao()
	: id(-1),
	  nc(-1),
	  dependentes(),
	  jafoi(false)
	{}
	
	instrucao(int id,int nc,set<int> dependentes): id(id),nc(nc),dependentes(dependentes),jafoi(false){}
	
};	



struct ciclo{
	map<int,int> IF,ID,W;
	map<int,ii> EX;
	
	void write(){
	}
	
	void execute(){
	}
	
	void decode(){
	}
	
	void fetch(deque<int>& instrucoes){
	}
};

bool in_in, in_out, out_out;
size_t M,N,O;
// M é de IF
// M é de ID
// N é de EX
// O é de W

map<int,instrucao> buffer;


bool pode(int id){ // verifica se todas dependencias ja foram executadas!!!!!!!!!!
	for(auto i : buffer[id].dependentes){
		if(buffer[i].jafoi == false){
			return false;
		}
	}
	return true;
}


/*
	IN -> OUT
	a ordem de escrita e pela que acaba primeiro!!
*/
ciclo proximoCiclo(ciclo a){
	// shift para dir
	a.W.clear();
	
	//########################### EX -> W #############################

	vector<int> tirar; // indices das intrucoes que acabaram de executar
	// quem ta pronto?
	for(auto x : a.EX){
		if(++x.second.second >= buffer[x.second.first].nc){ // e pq acabou!
			if(a.W.size() < O){
				tirar.push_back(a.W.size());
				a.W[ a.W.size() ] = x.second.first; // indice da intrucao que acabou				
			}
			buffer[x.second.first].jafoi = true;
		}
	}
	for(auto i : tirar){
		a.EX.erase(i);
	}

	//########################### ID -> EX ###############################
	/// Posso ser executar a instrucao ou nao??????? Olhar dependencias 

	map<int,int>::iterator it = a.ID.begin();

	while(a.EX.size() < N && !a.ID.empty() && it != a.ID.end() ){
		if(pode(it->first)){
			int x = it->second; 
			size_t i;
			for(i = 0 ; i < N && a.EX.count(i) ; ++i); // acha o lugar pra executar a instrucao
			a.EX[i] = ii(x,0);
			a.ID.erase(it);
		}else{
			++it;
		}
	}


	//########################### IF -> ID ###############################
	while(a.ID.size() < M && !a.IF.empty()){
		size_t i;
		for(i = 0 ; i < M && a.IF.count(i) ; ++i);
		a.ID[i] = a.IF.begin()->second;
		a.IF.erase(a.IF.begin());  	
	}	
	
	return a;
}





void escalona1(){ // N!
		///
}

void escalona2(){ // o +/- nlgn	
		///
}






vector< ciclo > pse; // pepiline super escalar

// I -> indices das instrucoes

void simulaIN_IN(deque<int> I){
	pse.push_back(ciclo());
	
	// IF 			ID 				EX 		W
	//	1 2 		1 2				1	2 		
	//								1		2
	//								1			
	//										1

	while(true){	
		ciclo temp = proximoCiclo(pse.back());
				
		// vamo colocar o que a gente quer da instrucao atual
		
		while(temp.IF.size() < M && !I.empty()){
			size_t i;
			for(i = 0 ; i < M && temp.IF.count(i); ++i); // for do cachorro
			
			temp.IF[i] = I.front();
			I.pop_front();
		}			
	}
	// retunr 
}


void init(){
	pse.clear();
}


void print(){ // imprime o simulador superescalar.....
}


/*
	precessador superescalar	
	IF -> ID -> EX -> W

	JEITO 1 - bosta
	N!

	JEITO 2 - prof falou
	1º ordena pelas 'nc' 
	2º verifica dependencias 

*/


// IN IN 	-> pura simulacao
// IN OUT 	-> escalonador
// OUT OUT	-> escalonador


int main(){
			
	
	
	return 0;
}
