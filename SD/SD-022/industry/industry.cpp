#include<bits/stdc++.h>
using namespace std;
using ll=long long;
namespace Elaina{
	vector<int>g[100005];
	vector<int>tp[100005];//0:emptyset
	int c[100005];
	int fa[100005][18],f[100005],dep[100005],rnk[100005];
	void dfs(int u){
		for(int i=1;i<=17;i++)fa[u][i]=fa[fa[u][i-1]][i-1];
		for(auto v:g[u])if(v!=fa[u][0])fa[v][0]=u,dep[v]=dep[u]+1,dfs(v);
	}
	int lca(int u,int v){
		for(int i=17;i>=0;i--)if(dep[u]-(1<<i)>=dep[v])u=fa[u][i];
		for(int i=17;i>=0;i--)if(dep[v]-(1<<i)>=dep[u])v=fa[v][i];
		if(u==v)return u;
		for(int i=17;i>=0;i--)if(fa[u][i]!=fa[v][i])u=fa[u][i],v=fa[v][i];
		return fa[u][0];
	}
	void dfs2(int u){
		rnk[u]=0;
		for(auto v:g[u])if(v!=f[u])f[v]=u,dfs2(v),rnk[u]=max(rnk[u],rnk[v]+1);
	}
	bool cmp(int u,int v);
	int cmp3(int u,int v){
		if(rnk[u]!=rnk[v])return rnk[u]>rnk[v]?1:-1;
		if(rnk[u]==0)return 0;
		vector<int>cu(0),cv(0);
		for(auto i:g[u])if(i!=f[u])cu.push_back(i);
		for(auto i:g[v])if(i!=f[v])cv.push_back(i);
		sort(cu.begin(),cu.end(),cmp);
		sort(cv.begin(),cv.end(),cmp);
		for(int i=0;i<min(cu.size(),cv.size());i++){
			int res=cmp3(cu[i],cv[i]);
			if(res)return res;
		}
		return cu.size()<cv.size()?-1:cu.size()==cv.size()?0:1;
	}
	bool cmp(int u,int v){
		return cmp3(u,v)>0;
	}
	void main(){
		freopen("industry.in","r",stdin);
		freopen("industry.out","w",stdout);
		ios::sync_with_stdio(0);cin.tie(0);
		int tc,n;
		cin>>tc>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		dfs(1);
		int m;
		cin>>m;
		for(int i=1;i<=m;i++){
			int s,t,x,y,r;
			cin>>s>>t>>x>>y>>r;
			if(r==1){
				if(x==1&&y==1)cout<<dep[s]+dep[t]-2*dep[lca(s,t)]+1<<'\n';
				else if(x==0&&y==0&&s!=t) cout<<0<<'\n';
				else cout<<1<<'\n';
			}
			else if(x==0&&y==0){
				for(int i=1;i<=n;i++)f[i]=0;
				dfs2(s);
				int ans=1;
				for(int i=1;i<=n;i++)if(cmp(i,t))ans++;
				cout<<(ans<=r)<<'\n';
			}
		}
	}
}
int main(){
	Elaina::main();
}

