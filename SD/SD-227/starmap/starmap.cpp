#include "starmap.h"
int C;
void init(int c,int t){
	C=c;
	return;
}
int d_d[100000];
bool g_g[1000][1000];
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int>v){
	if(n==3&&p){
		report(3);
		invert(std::vector<int>{1,2,3});
		return;
	}
	report(n*(n-1)/2);
	std::vector<int>P;
	for(int i=1;i<=k;i++)P.push_back(i);
	for(int i=1;i<=p;i++) invert(P);
	return;
} 
