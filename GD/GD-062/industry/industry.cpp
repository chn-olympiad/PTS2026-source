#include <bits/stdc++.h>
#define maxn 200005
using namespace std;
int c,n,m,fa[maxn],dep[maxn],du[maxn];
vector<int>g[maxn];
void dfs(int p){
	dep[p]=dep[fa[p]]+1;
	for(auto q:g[p]){
		if(q==fa[p]) continue;
		fa[q]=p;
		dfs(q);
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int u,v;
	int s,t,x,y,r;
	cin>>c>>n;
	for(int i=1;i<=n-1;i++){
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
		du[u]++,du[v]++;
	}
	x=1;
	for(int i=1;i<=n;i++){
		if(du[i]==n-1) x=i;
	}
	dfs(x);
	cin>>m;
	for(int i=1;i<=m;i++){
		cin>>s>>t>>x>>y>>r;
		if(r==1){
			if(x==0&&y==0){
				if(s==t) cout<<"1\n";
				else cout<<"0\n";
			}
			if(x==1&&y==0){
				cout<<"1\n";
			}
			if(x==0&&y==1){
				cout<<"1\n";
			}
			if(x==1&&y==1){
				int ans=0;
				if(dep[s]<dep[t]) swap(s,t);
				while(dep[s]>dep[t]) s=fa[s],ans++;
				while(s!=t) ans+=2,s=fa[s],t=fa[t];
				cout<<ans+1<<"\n";
			}
		}
		else{
			if(x==0&&y==0){
				if(dep[s]<dep[t]) swap(s,t);
				if(t==x){
					if(r==1) cout<<"0\n";
					else cout<<"0\n";
				}
				else{
					if(r<=2) cout<<"0\n";
					else cout<<"1\n";
				}
			}
		}
		
	}
	cout.flush();
	fclose(stdin);
	fclose(stdout);
} 
