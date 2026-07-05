#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353;
int siz[5010],tot[5010];
double x[5010];
vector<int> e[5010];
void dfs(int u,int fa){
	siz[u]=1;
	for(auto v:e[u])if(v!=fa){
		dfs(v,u);
		siz[u]=max(siz[u],siz[v]+1);
		tot[u]+=siz[v]; 
	}
}

void dfs2(int u,int fa){
	for(auto v:e[u])if(v!=fa){
		
		dfs2(v,u);
		siz[u]=max(siz[u],siz[v]+1);
	}
}

signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		int n;
		cin>>n;
		for(int i = 1;i <= n;i++) e[i].clear();
		for(int i = 1,u,v;i < n;i++){
			cin>>u>>v;
			e[u].push_back(v);
		}
		dfs(1,0);
		dfs2(1,0);
	} 
	return 0;
} 
