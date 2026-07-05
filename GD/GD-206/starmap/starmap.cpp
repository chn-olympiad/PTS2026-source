#include<bits/stdc++.h>
#include "starmap.h"
namespace STARMAP{
	using namespace std;
	#define ve vector<int>
	const int N=502;
	int n,m,k,p,a[N][N];
	void slv(){
		report(0);
		invert(ve());
	}
	#undef ve
}
void init(int c,int t){}
void starmap(int n,int m,int k,int p,std::vector<int>u,std::vector<int>v){
	STARMAP::n=n,STARMAP::m=m,STARMAP::k=k,STARMAP::p=p;
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)STARMAP::a[i][j]=0;
	for(int i=0;i<m;i++)
		STARMAP::a[u[i]][v[i]]=STARMAP::a[v[i]][u[i]]=1;
	STARMAP::slv();
}