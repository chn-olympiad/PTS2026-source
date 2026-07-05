#include<bits/stdc++.h>
using namespace std;
const int N=2e5+9;
int c,n,q,rl[2009][2009];
int tot,h[N],to[N],ne[N];
void add(int u,int v){
	tot++;to[tot]=v;ne[tot]=h[u];h[u]=tot;
}
int id[N];
vector <int> vec[N];
int d[N];
void dfs(int u,int fa){
	d[u]=0;
	for(int i=h[u];i;i=ne[i]){
		int v=to[i];
		if(v==fa) continue;
		dfs(v,u);
		d[u]=max(d[u],d[v]+1);
	}
	vec[d[u]].emplace_back(u);
}
vector <int> val[N],tw[N];
bool cmp(int u,int v){
	int ulen=val[u].size(),vlen=val[v].size();
	for(int i=0;i<min(ulen,vlen);i++){
		if(val[u][i]!=val[v][i]) return val[u][i]<val[v][i];
	}
	return ulen<vlen;
}
bool sm(int u,int v){
	int ulen=val[u].size(),vlen=val[v].size();
	if(ulen!=vlen) return 0;
	for(int i=0;i<ulen;i++)
		if(val[u][i]!=val[v][i]) return 0;
	return 1;
}
bool cp(int x,int y){
	return x>y;
}
int dep[N],f[N][21];
void dfs2(int u,int fa){
	for(int i=h[u];i;i=ne[i]){
		int v=to[i];
		if(v==fa) continue;
		dep[v]=dep[u]+1;
		f[v][0]=u;
		for(int j=1;j<=20;j++) f[v][j]=f[f[v][j-1]][j-1];
		dfs2(v,u);
	}
}
int lca(int u,int v){
	if(dep[u]<dep[v]) swap(u,v);
	for(int i=20;i>=0;i--)
		if(dep[f[u][i]]>=dep[v]) u=f[u][i];
	if(u==v) return u;
	for(int i=20;i>=0;i--)
		if(f[u][i]!=f[v][i]){
			u=f[u][i];
			v=f[v][i];
		}
	return f[u][0];
}
int ps,ds[N];
int calc(int u,int v){
	if(u==ps){
		if(v==ps) return 1;
		return 2;
	}
	if(v==u) return 1;
	if(v==ps) return 2;
	return 3;
}
vector <int> lj,lj2;
void solve(){
	for(int i=1;i<=n;i++)
		if(ds[i]>ds[ps]) ps=i;
	dep[1]=1;
	dfs2(1,0);
	cin>>q;
	while(q--){
		int u,v,ox,oy,r;
		cin>>u>>v>>ox>>oy>>r;
		if(ds[ps]==n-1){
			int ans=0;
			lj.clear();lj2.clear();
			lj.emplace_back(u);
			lj2.emplace_back(v);
			if(u!=v){
				if(ox){
					lj.emplace_back(v);
					if(u!=ps&&v!=ps) lj.emplace_back(ps);
				}
				if(oy){
					lj2.emplace_back(u);
					if(u!=ps&&v!=ps) lj2.emplace_back(ps);
				}
			}
			for(auto p:lj)
				for(auto q:lj2)
					if(calc(p,q)<=r) ans++;
			cout<<ans<<'\n';
			continue;
		}
		if(!ox&&!oy){
			if(u==v) cout<<1<<'\n';
			else cout<<0<<'\n';
		}
		else if(ox&&oy) cout<<dep[u]+dep[v]-2*dep[lca(u,v)]+1<<'\n';
		else cout<<1<<'\n';
	}
}
void solve0(){
	int now=0;
	for(int rt=1;rt<=n;rt++){
		now=0;
		for(int u=1;u<=n;u++) vector<int>().swap(val[u]);
		dfs(rt,0);
		for(int i=0;i<=d[rt];i++){
			if(i){
				for(auto u:vec[i]){
					for(int j=h[u];j;j=ne[j]){
						int v=to[j];
						if(d[v]<d[u]) val[u].emplace_back(id[v]);
					}
					sort(val[u].begin(),val[u].end(),cp);
				}
			}
			sort(vec[i].begin(),vec[i].end(),cmp);
			for(int j=0;j<vec[i].size();j++){
				int u=vec[i][j];
				if(!j||!sm(u,vec[i][j-1])) id[u]=++now;
				else id[u]=now;
			}//cout<<now<<' ';
		}//cout<<'\n';
		//for(int i=1;i<=n;i++) cout<<id[i]<<' ';cout<<'\n';
		for(int i=1;i<=n;i++) tw[id[i]].emplace_back(i);
		int num=0;
		for(int i=now;i>=1;i--){
			for(auto j:tw[i]) rl[rt][j]=num+1;
			num+=tw[i].size();
		}
		for(int i=1;i<=now;i++) vector <int>().swap(tw[i]);
		for(int i=0;i<=d[rt];i++) vector <int>().swap(vec[i]);
	}
	cin>>q;
	int ct;
	while(q--){
		int u,v,ox,oy,r;
		cin>>u>>v>>ox>>oy>>r;
		ct++;
		//if(ct==210) cout<<u<<' '<<v<<' '<<rl[u][v]<<' '<<r<<'\n';
		if(rl[u][v]<=r) cout<<1<<'\n';
		else cout<<0<<'\n';
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		add(u,v);
		add(v,u);
		ds[u]++;ds[v]++;
	}
	if(n<=2000) solve0();
	else solve();
	return 0;
}