#include <bits/stdc++.h>
#define pb push_back
using namespace std;
const int N=1e5+5;
int n,k;
vector<vector<int>> G(N);
int ff(int x,int y)
{
	if(x==k) {
		if(y==k) return 1;
		return 2;
	}
	if(x==y) return 1;
	if(y==k) return 2;
	return 3;
}
void work1()
{
	k=0;
	for(int i=1;i<=n;i++) if(G[i].size()==n-1) {k=i;break;}
	int q;cin>>q;
	int cnt=0;
	while(q--)
	{
		int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
		cnt++;
		vector<int> s1,s2;
		if(!ox) s1.pb(s);
		else {
			if(s==t) s1.pb(s);
			else {
				s1.pb(s),s1.pb(t);
				if(s!=k&&t!=k) s1.pb(k);
			}
		}
		if(!oy) s2.pb(t);
		else {
			if(s==t) s2.pb(s);
			else {
				s2.pb(s),s2.pb(t);
				if(s!=k&&t!=k) s2.pb(k);
			}
		}
		int ans=0;
		for(auto it:s1){
			for(auto itt:s2){
				if(ff(it,itt)<=r) ans++;
			}
		}
		cout<<ans<<'\n';
	}
}
int dep[N],f[N][20];
void dfs(int u,int fa)
{
	dep[u]=dep[fa]+1,f[u][0]=fa;
	for(int i=1;i<20;i++) f[u][i]=f[f[u][i-1]][i-1];
	for(auto v:G[u]){
		if(v==fa) continue;
		dfs(v,u);
	}
}
int LCA(int x,int y)
{
	if(dep[x]<=dep[y]) swap(x,y);
	for(int i=19;i>=0;i--) if(dep[f[x][i]]>=dep[y]) x=f[x][i];
	if(x==y) return x;
	for(int i=19;i>=0;i--) if(f[x][i]!=f[y][i]) x=f[x][i],y=f[y][i];
	return f[x][0];
}
int Dis(int x,int y) {return dep[x]+dep[y]-2*dep[LCA(x,y)];}
void work2()
{
	dfs(1,0);
	int q;cin>>q;
	while(q--)
	{
		int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
		if(!ox&&!oy) cout<<(s==t)<<'\n';
		else if(!ox||!oy) cout<<1<<'\n';
		else cout<<Dis(s,t)+1<<'\n';
	}
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin.tie(nullptr);
	ios::sync_with_stdio(false);
	
	int c;cin>>c>>n;
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		G[u].pb(v);
		G[v].pb(u);
	}
	if(c==1) work1();
	else if(c==2) work2(); 
} 
