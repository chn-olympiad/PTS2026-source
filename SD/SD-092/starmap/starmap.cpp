#include<bits/stdc++.h>
#include<queue>
#define ll long long
#define endl "\n"
#define pb push_back
using namespace std;
//bool bg;
const ll N=1e6+5;
ll n,m,C,T;
//bool ed;
void init(int c,int t){
	C=c,T=t;
}
ll f[600][600],cz[501][501][501];
ll a[4];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++) f[i][j]=0;
	}
	for(int i=1;i<=m;i++) f[u[i-1]][v[i-1]]=f[v[i-1]][u[i-1]]=1;
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			for(int k=1;k<=n;k++){
				if(k==i||k==j)continue;
				if(!f[i][k]&&!f[j][k]){
					f[i][k]=f[j][k]=f[k][i]=f[k][j]=1,f[i][j]^=1,f[j][i]^=1;
					a[1]=i,a[2]=j,a[3]=k;
					sort(a+1,a+1+3);
					cz[a[1]][a[2]][a[3]]^=1;
					
				} 
			}
		}
	}
	ll ans=0;
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			if(f[i][j]) ans++;
		}
	}
}


