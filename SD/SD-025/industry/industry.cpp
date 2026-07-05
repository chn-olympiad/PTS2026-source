#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
vector<int>e[N],node[N],g[N];
int c,m,n,dis[N],id[N],fa[N][20],dep[N],maxn[N][2];
void init(int u,int f){
	fa[u][0]=f;
	for(int i=1;i<20;i++)
		fa[u][i]=fa[fa[u][i-1]][i-1];
	dep[u]=dep[f]+1;
	for(auto v:e[u]){
		if(v==f)
			continue;
		init(v,u);
	}
}
int lca(int u,int v){
	if(dep[u]<dep[v])
		swap(u,v);
	for(int i=19;i>=0;i--)
		if(dep[fa[u][i]]>=dep[v])
			u=fa[u][i];
	if(u==v)
		return u;
	for(int i=19;i>=0;i--)
		if(fa[u][i]!=fa[v][i]){
			u=fa[u][i];
			v=fa[v][i];
		}
	return fa[u][0];
}
int get_dis(int u,int v){
	return dep[u]+dep[v]-2*dep[lca(u,v)];
}
void dfs(int u,int fa){
	g[u]=e[u];
	if(fa)
		g[u].erase(find(g[u].begin(),g[u].end(),fa));
	dis[u]=1;
	for(auto v:g[u]){
		dfs(v,u);
		dis[u]=max(dis[u],dis[v]+1);
	}
	node[dis[u]].push_back(u);
}
inline int cmp(int u,int v){
	int minn=min(g[u].size(),g[v].size());
	for(int i=0;i<minn;i++){
		if(id[g[u][i]]<id[g[v][i]])
			return -1;
		else if(id[g[u][i]]>id[g[v][i]])
			return 1;
	}
	return g[u].size()<g[v].size()?-1:g[u].size()==g[v].size()?0:1;
}
int calc(int x,int y,int r){
	for(int i=1;i<=n;i++)
		node[i].clear();
	dfs(x,0);
	int cnt=0,sum=0;
	for(int i=1;i<=n;i++){
		for(auto u:node[i])
			sort(g[u].begin(),g[u].end(),[&](int x,int y){
				return id[x]>id[y];
			});
		sort(node[i].begin(),node[i].end(),[&](int x,int y){
			return cmp(x,y)==-1;
		});
		int last=0;
		for(auto u:node[i]){
			if(!last||cmp(last,u)==-1)
				id[u]=++cnt;
			else
				id[u]=cnt;
			last=u;
		}
	}
	for(int i=1;i<=n;i++)
		sum+=(id[i]>id[y]);
	return sum<r;
}
int pos=1;
void init1(){
	for(int i=1;i<=n;i++)
		if(e[i].size()>1)
			pos=i;
}
vector<int>rd(int u,int v){
	int l=lca(u,v);
	vector<int>res({l});
	while(u!=l){
		res.push_back(u);
		u=fa[u][0];
	}
	while(v!=l){
		res.push_back(v);
		v=fa[v][0];
	}
	return res;
}
int calc1(int i,int j){
	if(i==j)
		return 1;
	if(i==pos)
		return 2;
	else
		return 2+(j!=pos);
}
int solve1(int s,int t,int ox,int oy,int r){
	vector<int> x,y;
	x=rd(s,(ox==0?s:t));
	y=rd(t,(oy==0?t:s));
	int res=0;
	for(auto i:x)
		for(auto j:y)
			if(calc1(i,j)<=r)
				res++;
	return res;
}
int dfn[N],ed[N],tim,val[N<<2],lazy[N<<2];
void dfs2(int u,int fa){
	dfn[u]=++tim;
	for(auto v:e[u]){
		if(v==fa)
			continue;
		dfs2(v,u);
	}
	ed[u]=tim;
}
void push_down(int u){
	val[u<<1]+=lazy[u];
	val[u<<1|1]+=lazy[u];
	lazy[u<<1]+=lazy[u];
	lazy[u<<1|1]+=lazy[u];
	lazy[u]=0;
}
void add(int u,int l,int r,int x,int y,int k){
	if(x<=l&&r<=y){
		val[u]+=k;
		lazy[u]+=k;
		return ;
	}
	push_down(u);
	int mid=(l+r)>>1;
	if(x<=mid)
		add(u<<1,l,mid,x,y,k);
	if(y>mid)
		add(u<<1|1,mid+1,r,x,y,k);
	val[u]=max(val[u<<1],val[u<<1|1]);
}
void dfs3(int u,int fa){
	maxn[u][0]=val[1];
	for(auto v:e[u]){
		if(v==fa)
			continue;
		add(1,1,n,dfn[v],ed[v],-1);
		add(1,1,n,1,dfn[v]-1,1);
		add(1,1,n,ed[v]+1,n,1);
		dfs3(v,u);
		add(1,1,n,dfn[v],ed[v],1);
		add(1,1,n,1,dfn[v]-1,-1);
		add(1,1,n,ed[v]+1,n,-1);
	}
}
void solve2(){
	dfs2(1,0);
	for(int i=1;i<=n;i++)
		add(1,1,n,dfn[i],dfn[i],dep[i]-1);
	dfs3(1,0);
	for(int i=1;i<=n;i++)
		if(maxn[i][0]<maxn[pos][0])
			pos=i;
	int cnt=0;
	for(int i=1;i<=n;i++)
		if(maxn[i][0]==maxn[pos][0])
			cnt++;
	calc(pos,0,0);
	int val=0;
	for(int i=1;i<=n;i++)
		val=max(val,id[i]);
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(s==t)
			cout<<1<<'\n';
		else if(r==1)
			cout<<0<<'\n';
		else if(s==pos)
			cout<<(id[t]>=val-1)<<'\n';
		else if(fa[s][0]!=t&&fa[t][0]!=s)
			cout<<0<<'\n';
		else
			cout<<(maxn[t][0]<=maxn[s][0])<<'\n';
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	init(1,0);
	if(c==1)
		init1();
	if(3<=c&&c<=4){
		solve2();
		return 0;
	}
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(5<=c&&c<=8)
			cout<<calc(s,t,r)<<'\n';
		else if(c==1)
			cout<<solve1(s,t,ox,oy,r)<<'\n';
		else if(c==2){
			if(ox==0&&oy==0)
				cout<<0<<'\n';
			else if(ox==0||oy==0)
				cout<<1<<'\n';
			else
				cout<<dep[s]+dep[t]-2*dep[lca(s,t)]+1<<'\n';
		}
	}
	return 0;
}
