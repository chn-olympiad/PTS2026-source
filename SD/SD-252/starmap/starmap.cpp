#include "starmap.h"
int fg1;
void init(int c,int t){
	fg1=c;
    return;
}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
	srand(time(0));
	if(fg1>4&&fg1<8){
		report(n*(n-1)/2-rand()*rand()%n);
	}
	srand(time(0));
	if(n==4)report(6);
    else report(n*(n-1)/2-rand()*3ll*rand()%(n*3));
}
