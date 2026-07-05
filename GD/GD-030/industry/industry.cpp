#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,n,q,u,v,ox,oy,r,dg[100005],fa[100005],dep[100005],f[25][100005],g[100005],p[100005],o[100005];
vector<int>ve[100005],ve2[100005],ve3[100005];
void dfs(int u,int fa){f[0][u]=fa,dep[u]=dep[fa]+1;for(int v:ve[u])if(v!=fa)dfs(v,u);}
int lca(int u,int v){
	if(dep[u]<dep[v])swap(u,v);
	for(int i=20;~i;i--)if(dep[f[i][u]]>=dep[v])u=f[i][u];if(u==v)return u;
	for(int i=20;~i;i--)if(f[i][u]!=f[i][v])u=f[i][u],v=f[i][v];return f[0][u];
}
void dfs1(int u,int fa){
	g[u]=1,::fa[u]=fa;
	for(int v:ve[u])if(v!=fa)dfs1(v,u),g[u]=max(g[u],g[v]+1);
}
signed main(){
	freopen("industry.in","r",stdin);freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>c>>n;
	for(int i=1;i<n;i++)cin>>u>>v,ve[u].emplace_back(v),ve[v].emplace_back(u),dg[u]++,dg[v]++;cin>>q;
	if(c==1){
		int rt=0;
		for(int i=1;i<=n;i++)if(dg[i]==n-1)rt=i;
		for(int i=1;i<=n;i++)fa[i]=i==rt?0:rt;
		for(int i=1;i<=n;i++)dep[i]=i==rt?0:1;
		while(q--){
			cin>>u>>v>>ox>>oy>>r;
			vector<int>p,q,r;int U=u,V=v;
			if(dep[u]<dep[v])swap(u,v);while(dep[u]>dep[v])r.emplace_back(u),u=fa[u];
			while(u!=v)r.emplace_back(u),r.emplace_back(v),u=fa[u],v=fa[v];r.emplace_back(u);
			if(ox)p=r;else p={U};if(oy)q=r;else q={V};int ans=0;
			for(int x:p)for(int y:q){
				int R;
				if(n==2)R=x==y?1:2;
				else if(x==rt)R=x==y?1:2;
				else if(x==y)R=1;else if(y==rt)R=2;else R=3;
				ans+=R<=::r;
			}
			cout<<ans<<"\n";
		}
		return 0;
	}
	if(c==2){
		dfs(1,0);for(int i=1;i<=20;i++)for(int j=1;j<=n;j++)f[i][j]=f[i-1][f[i-1][j]];
		while(q--){
			cin>>u>>v>>ox>>oy>>r;
			if(!ox&&!oy){cout<<(u==v)<<"\n";continue;}
			if(!ox||!oy){cout<<"1\n";continue;}
			cout<<dep[u]+dep[v]-2*dep[lca(u,v)]+1<<"\n";
		}
		return 0;
	}
	if(c>=5&&c<=8){
		while(q--){
			cin>>u>>v>>ox>>oy>>r;int m=0;
			for(int i=1;i<=n;i++)ve2[i].clear();dfs1(u,0);
			for(int i=1;i<=n;i++)ve2[g[i]].emplace_back(i);
			for(int i=1;i<=n;i++){
				for(int v:ve2[i]){
					ve3[v].clear();
					for(int w:ve[v])if(w!=fa[v])ve3[v].emplace_back(o[w]);
					sort(ve3[v].begin(),ve3[v].end(),greater<int>());
				}
				sort(ve2[i].begin(),ve2[i].end(),[&](int x,int y){return ve3[x]<ve3[y];});
				for(int v:ve2[i]){
					if(!m||ve3[v]!=ve3[p[m-1]])p[++m]=v;
					o[v]=m;
				}
			}
			int cnt=0;for(int i=1;i<=n;i++)cnt+=o[i]>o[v];
			cout<<(cnt+1<=r)<<"\n";
		}
	}
}
