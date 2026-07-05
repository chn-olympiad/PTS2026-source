#include<bits/stdc++.h>
#define pb emplace_back
using namespace std;
const int N=1e5+10;
int c,n,q;vector<int> E[N];
namespace Sub5_8{
	int rk[N],id[N],dep[N];
	vector<int> son[N],S[N];
	inline int cmp1(int u,int v){
		if(dep[u]!=dep[v])return dep[u]>dep[v];
		if(rk[u]!=rk[v])return rk[u]<rk[v];
		return 2;
	}
	inline int cmp(int u,int v){
		if(dep[u]!=dep[v])return dep[u]>dep[v];
		int L=min(son[u].size(),son[v].size());
		for(int i=0;i<L;++i)if(cmp1(son[u][i],son[v][i])!=2)
			return cmp1(son[u][i],son[v][i])==1;
		if(son[u].size()==son[v].size())return 2;
		return son[u].size()>son[v].size();
	}
	inline bool cmp2(int u,int v){
		return cmp(u,v)==1;
	}
	void dfs(int u,int fa){
		dep[u]=0,son[u].clear();
		for(int v:E[u])if(v!=fa)
			dfs(v,u),dep[u]=max(dep[v]+1,dep[u]),son[u].pb(v);
		S[dep[u]].pb(u);
	}
	void solve(){
		for(int i=1;i<=q;++i){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			dfs(s,0);
			for(int x=0;x<=dep[t];++x){
				for(int v:S[x])sort(son[v].begin(),son[v].end(),cmp1);
				sort(S[x].begin(),S[x].end(),cmp2);
				int len=S[x].size();
				rk[S[x][0]]=1;
				for(int i=1;i<len;++i){
					rk[S[x][i]]=rk[S[x][i-1]]+(cmp2(S[x][i-1],S[x][i]));
				}
			}
			int res=0;			
			for(int i=dep[s];i>dep[t];--i)res+=S[i].size();
			for(int v:S[dep[t]])res+=rk[v]<rk[t];
			cout<<(res<=r)<<'\n';
			for(int i=0;i<=dep[s];++i)S[i].clear();
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>n;
	for(int x,y,i=1;i<n;++i)
		cin>>x>>y,E[x].pb(y),E[y].pb(x);
	cin>>q;
	Sub5_8::solve();
	return 0;
}