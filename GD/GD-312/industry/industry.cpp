#include<bits/stdc++.h>
using namespace std;

int n,m,s,t,ox,oy,r;
vector<int> e[100010];

void dfs(int u,int fa,int p){
	for(auto v:e[u])if(v!=fa){
		dfs(v,u,p);
		
	}
}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;
	cin>>c>>n;
	if(c>=3&&c<=11){
		for(int i = 1,u,v;i < n;i++) cin>>u>>v,e[u].push_back(v),e[v].push_back(u);
		for(int i = 1;i <= n;i++) dfs(i,0,i);
		cin>>m;
		while(m--){
			cin>>s>>t>>ox>>oy>>r;
		}
	}
	
	return 0;
}

