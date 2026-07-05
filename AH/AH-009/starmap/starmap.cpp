#include "starmap.h"
#include "bits/stdc++.h"
using namespace std;
void init(int c, int t){return;}
const int N=505;
int ps[N][N],tot=0;
int G[N][N],n,m,K,P;
void work2(){
	report(n*(n-1)/2);
	for(int i=1;i<=n;i++)
	for(int j=i+1;j<=n;j++){
		if(!G[i][j]){
			invert(vector<int>{i,j});
			G[i][j]=1;
		}
	}
}
void work3(){
	tot=0;
	while(P>0){
		int a=0,b=0,c=0;
		for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)for(int k=j+1;k<=n;k++)
		if(!G[i][j]&&!G[i][k]){a=i,b=j,c=k;break;}
		if(!a)break;
		++tot,P--;
		ps[tot][1]=a,ps[tot][2]=b,ps[tot][3]=c;
		G[a][b]^=1,G[a][c]^=1,G[b][c]^=1;
	}
	m=0;
	for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)
		m+=G[i][j];
	report(m);
	for(int i=1;i<=tot;i++){
		invert(vector<int>{ps[i][1],ps[i][2],ps[i][3]});
	}
}
void starmap(int nn,int mm,int KK,int PP,vector<int>U,vector<int>V){
	n=nn,m=mm,K=KK,P=PP;
	for(int i=1;i<=n;i++)
	for(int j=1;j<=n;j++)
		G[i][j]=0;
	for(int i=0;i<m;i++){
		int u=U[i],v=V[i];
		if(u>v)swap(u,v);
		G[u][v]=1;
	}
	if(K==2)return work2();
	if(K==3)return work3();
	report(0);
}