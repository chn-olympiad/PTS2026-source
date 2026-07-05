#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int c,n,m,x,y;
vector<int>g[N];
int dep[N];
int dp[N][20];
void dfs(int x,int f){
	dep[x]=dep[f]+1,dp[x][0]=f;
	for(int i=1;i<20;i++)dp[x][i]=dp[dp[x][i-1]][i-1];
	for(int y:g[x])if(y!=f)dfs(y,x);
}
int lca(int x,int y){
	if(dep[x]<dep[y])swap(x,y);
	while(dep[x]>dep[y])x=dp[x][__lg(dep[x]-dep[y])];
	if(x==y)return x;
	for(int i=19;~i;i--)if(dp[x][i]!=dp[y][i])x=dp[x][i],y=dp[y][i];
	return dp[x][0];
}
int dis(int x,int y){return dep[x]+dep[y]-dep[lca(x,y)]*2;}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1;i<n;i++)cin>>x>>y,g[x].push_back(y),g[y].push_back(x);
	dfs(1,0);
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
		if(c==2){
			if(!ox){
				if(!oy)cout<<(s==t)<<'\n';
				else cout<<"1\n";
			}
			else{
				if(!oy)cout<<"1\n";
				else cout<<dis(s,t)+1<<'\n';
			}
			continue;
		}
	}
	return 0;
}