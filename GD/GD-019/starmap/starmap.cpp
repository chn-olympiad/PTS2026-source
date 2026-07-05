#include "starmap.h"
#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=505,M=25000005;
int n,k,e[N][N],a[M];bool vis[N];
vector<vector<int>> g;
vector<int> bl[N][N];
int C(int n,int m){m=min(m,n-m);
	ll sum=1;
	for(int i=1;i<=m;i++)sum=sum*(n-i+1);
	for(int i=1;i<=m;i++)sum/=i;
	return sum;
}
void init(int c, int t) {
    return;
}
int tot;
void dfs(int x,int k){
	if(!k){vector<int> v;
		for(int i=1;i<=n;i++)if(vis[i]){v.push_back(i);
			for(int j=i+1;j<=n;j++)if(vis[j])bl[i][j].push_back(tot);
		} 
		g[tot]=v,a[tot]=0,++tot;
		return ;
	}
	if(x<k)return ;
	vis[x]=1,dfs(x-1,k-1);
	vis[x]=0,dfs(x-1,k);
}
queue<int> q;
void U(int x,int y,int v){for(auto x:bl[x][y])a[x]+=v;}

void starmap(int N, int m, int K, int p, std::vector<int> u,
    std::vector<int> v) {n=N,k=K;
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)e[i][j]=0,bl[i][j].clear();
    g.resize(C(n,k)),tot=0,dfs(n,k);
    for(int i=0;i<m;i++)e[u[i]][v[i]]=e[v[i]][u[i]]=1;
	for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)if(e[i][j])U(i,j,1);
	vector<int> ans;
	int all=n*(n-1)/2,sa=k*(k-1)/2;
	for(int t=1;t<=p;t++){int mn=N*N,pos=0;
		for(int i=0;i<tot;i++)if(a[i]<mn)mn=a[i],pos=i;
		
		if(sa-mn<mn)break ;
		for(auto i:g[pos])for(auto j:g[pos])if(i<j)U(i,j,e[i][j]?-1:1),e[i][j]^=1;
		ans.push_back(pos);
//		cout<<a[pos]<<endl;
	}
//	cerr<<ans.size()<<" "<<p<<endl;
	int sum=0;
	for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)sum+=e[i][j];
//	cerr<<sum<<endl;
	report(sum);
	for(auto x:ans)invert(g[x]);
}
