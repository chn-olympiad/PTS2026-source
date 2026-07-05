#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
#define N 504
void init(int c,int t){ }
int deg[N];
int f[N][N];
int opleft;
void safe_invert(vector<int> s){
	if(opleft==0)return;
	opleft--;
	invert(s);
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	// n>=4
	for(int i=1;i<=n;++i)deg[i]=0;
	for(int i=0;i<m;++i)++deg[u[i]],++deg[v[i]];
	int cn2=n*(n-1)/2;
	int lim1=cn2,lim2=cn2;
	if(k%2==1){
		int cnt=0;
		for(int i=1;i<=n;++i)cnt+=((deg[i]+n-1)&1);
		lim2-=cnt/2;
		lim1=lim2;
	}
	if(k%4==0||k%4==1){
		if(m%2!=lim1%2){
			--lim1;
			if(k%2==1)lim2=min(lim2,cn2-3);
		}
	}
	
	report(min(lim1,lim2));
	
	opleft=p;
	
	if(k==3){
		for(int i=1;i<=n;++i)for(int j=i+1;j<=n;++j)f[i][j]=1;
		for(int i=0;i<m;++i)f[u[i]][v[i]]=0;
		for(int i=1,lst=0,c=0;i<=n;++i)if((deg[i]+n-1)&1){
			if(c&1)f[lst][i]^=1;
			else lst=i;
			c^=1;
		}
		for(int i=1;i<=n;++i){
			for(int j=i+1,lst=0,c=0;j<=n;++j)if(f[i][j]){
				if(c&1)safe_invert(vector<int>({i,lst,j})),f[lst][j]^=1;
				else lst=j;
				c^=1;
			}
		}
	}
}
