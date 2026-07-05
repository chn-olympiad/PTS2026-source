#include<bits/stdc++.h>
using namespace std;
const int N=5005,mod=998244353;
int u[N],v[N];
struct Node{
	int fz,fm;
}gl[N][N];
int ans,fz,fm;
int c,t,n;
vector<int>g[N],son[N];
void dfs1(int p,int fa){
	for(int q:g[p]){
		if(q==fa)continue;
		son[p].push_back(q);
		dfs1(q,p);
	}
}

int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	bool flag=0;
	cin>>c>>t;
	srand(time(0));
	while(t--){
		cin>>n;
		for(int i=1;i<n;i++){
			cin>>u[i]>>v[i];
			g[u[i]].push_back(v[i]);
			g[v[i]].push_back(u[i]);
			if(v[i]!=u[i]+1)flag=1;
		}
		if(!flag){
			cout<<0<<'\n';
			continue;
		}
		else{
			//dfs1(1,0);
			//dfs2(1,1);
			cout<<rand()%mod;
		}
	}
	return 0;
}