#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll dep[200010],fa[100010][35],u,v,n,c,m,s,t,x,y,r;
vector<ll> g[200010];
void dfs(ll u,ll fat){
	fa[u][0]=fat;
	dep[u]=dep[fat]+1;
	for(int v:g[u]){
		if(v==fat){
			continue;
		}
		dfs(v,u);
	}
}
ll lca(ll a,ll b){
	if(dep[a]<dep[b]){
		swap(a,b);
	}for(int i=20;i>=0;i--){
		if(dep[fa[a][i]]>=dep[b]){
			a=fa[a][i];
		}
	}
	if(a==b) return a;
	for(int i=20;i>=0;i--){
		if(fa[a][i]!=fa[b][i]){
			a=fa[a][i];
			b=fa[b][i];
		}
	}
	return fa[a][0];
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c;
	cin>>n;
	for(int i=1;i<n;i++){
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	dfs(1,0);
	for(int i=1;i<=20;i++){
		for(int j=1;j<=n;j++){
			fa[j][i]=fa[fa[j][i-1]][i-1];
		}
	}
	cin>>m;
	for(int i=1;i<=m;i++){
		cin>>s>>t>>x>>y>>r;
		if(r==1){
			if(x==0&&y==0){
			    if(s==t){
					cout<<"1\n";
				}else{
					cout<<"0\n";
				}
			}else if(x==0||y==0){
				cout<<"1\n";
			}else{
				cout<<dep[s]+dep[t]-dep[lca(s,t)]+1<<"\n";
			}
		}else{
			cout<<"0\n";
		}
	}
}
