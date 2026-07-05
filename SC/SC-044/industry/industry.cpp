#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int c,n,m,root;
int s,t,o1,o2,r;
int deg[N],dep[N],Fa[N],fa[N],son[N],sz[N],dfn[N],rnk[N],top[N],idx=0;
int val[N];
struct SegmentTree{
	int tr[N],tag[N];
	inline void init(){memset(tag,255,sizeof tag);}
	inline void pushup(int k){tr[k]=tr[k<<1]+tr[k<<1|1];}
	inline void add(int k,int l,int r,int v){tag[k]=v,tr[k]=v*(val[r]-val[l-1]);}
	inline void pushdown(int k,int l,int r)
	{
		if(~tag[k])
		{
			int mid=l+r>>1;
			add(k<<1,l,mid,tag[k]);
			add(k<<1|1,mid+1,r,tag[k]);
			tag[k]=-1;
		}
	}
	void update(int k,int l,int r,int L,int R,int v)
	{
		if(L<=l&&r<=R) return add(k,l,r,v),void();
		int mid=l+r>>1;
		pushdown(k,l,r);
		if(L<=mid) update(k<<1,l,mid,L,R,v);
		if(mid<R) update(k<<1|1,mid+1,r,L,R,v);
		pushup(k);
	}
	int query(int k,int l,int r,int L,int R)
	{
		if(L<=l&&r<=R) return tr[k];
		int mid=l+r>>1,res=0;
		pushdown(k,l,r);
		if(L<=mid) res+=query(k<<1,l,mid,L,R);
		if(mid<R) res+=query(k<<1|1,mid+1,r,L,R);
		return res;
	}
}segtree;
vector<int> G[N];
void dfs1(int u,int f)
{
	fa[u]=f,dep[u]=dep[f]+1,sz[u]=1;
	for(auto v:G[u])
	{
		if(v==f) continue;
		dfs1(v,u);
		sz[u]+=sz[v];
		if(sz[son[u]]<sz[v]) son[u]=v;
	}
}
void dfs2(int u,int topf)
{
	top[u]=topf;
	rnk[dfn[u]=++idx]=u;
	if(!son[u]) return ;
	dfs2(son[u],topf);
	for(auto v:G[u]) if(v!=fa[u]&&v!=son[u]) dfs2(v,v);
}
int lca(int x,int y)
{
	while(top[x]!=top[y])
	{
		if(dep[top[x]]<dep[top[y]]) swap(x,y);
		x=Fa[top[x]];
	}
	return (dep[x]>dep[y]?y:x);
}
int ck(int x,int y)
{
	if(x==y) return 1;
	if(x==root) return r<=2;
	if(x!=root&&y==root) return r<=2;
	return r<=3;
}
void solve1()
{
	int u1=s,v1=(o1?t:s),u2=(o2?s:t),v2=t,w1=lca(u1,v1),w2=lca(u2,v2);
	int res=0,u;
	for(;u1!=w1;u1=fa[u1])
	{
		u=u2;
		for(;u!=w2;u=fa[u]) res+=ck(u1,u);
		u=v2;
		for(;u!=w2;u=fa[u]) res+=ck(u1,u);
		res+=ck(u1,w2);
	}
	for(;v1!=w1;v1=fa[v1])
	{
		u=u2;
		for(;u!=w2;u=Fa[u]) res+=ck(v1,u);
		u=v2;
		for(;u!=w2;u=Fa[u]) res+=ck(v1,u);
		res+=ck(v1,w2);
	}
	u=u2;
	for(;u!=w2;u=fa[u]) res+=ck(w1,u);
	u=v2;
	for(;u!=w2;u=fa[u]) res+=ck(w1,u);
	res+=ck(w1,w2);
	cout<<res<<'\n';
}
void update(int x,int y,int f)
{
	while(top[x]!=top[y])
	{
		if(dep[top[x]]<dep[top[y]]) swap(x,y);
		segtree.update(1,1,n,dfn[top[x]],dfn[x],f);
		x=Fa[top[x]];
	}
	if(dep[x]>dep[y]) swap(x,y);
	segtree.update(1,1,n,dfn[x],dfn[y],f);
}
int query(int x,int y)
{
	int res=0;
	while(top[x]!=top[y])
	{
		if(dep[top[x]]<dep[top[y]]) swap(x,y);
		res+=segtree.query(1,1,n,dfn[top[x]],dfn[x]);
		x=Fa[top[x]];
	}
	if(dep[x]>dep[y]) swap(x,y);
	res+=segtree.query(1,1,n,dfn[x],dfn[y]);
	return res;
}
int num[N],id[N];
int cnt=0,tot;
vector<int> S[N];
bool equal(int x,int y)
{
	if(S[x].size()!=S[y].size()) return false;
	for(int i=0;i<S[x].size();i++) if(!equal(S[x][i],S[y][i])) return false;
	return true;
}
bool cmp(int x,int y)
{
	for(int i=0;i<min(S[x].size(),S[y].size());i++) if(!equal(S[x][i],S[y][i])) return cmp(S[x][i],S[y][i]);
	return S[x].size()>S[y].size();
}
void dfs3(int u,int f)
{
	S[u].clear();
	fa[u]=f;
	for(auto v:G[u])
	{
		if(v==f) continue;
		dfs3(v,u);
		S[u].emplace_back(v);
	}
	sort(S[u].begin(),S[u].end(),cmp);
}
int st,ed,w;
long long ans=0;
void getans(int u,int to)
{
	while(u!=to)
	{
		if(num[id[u]]<=r) ans++;
		u=Fa[u];
	}
}
void dfs5(int u,int to)
{
	while(u!=to)
	{
		dfs3(u,0);
		sort(num+1,num+1+n,cmp);
		for(int i=1,j=1;i<=n;i++) id[num[i]]=j,j+=(i==n||!equal(num[i+1],num[i]));
		w=lca(st,ed);
		getans(st,w);
		getans(ed,w);
		if(id[w]<=r) ans++;
		u=Fa[u];
	}
}
inline void solve()
{
	cin>>s>>t>>o1>>o2>>r;
	if(c==1) return solve1(),void();
	if(r==1)
	{
		update(s,(o1?t:s),1);
		cout<<query((o2?s:t),t)<<'\n';
		update(s,(o1?t:s),0);
		return ;
	}
	ans=0;
	st=(o2?s:t),ed=t;
	int st2=s,ed2=(o1?t:s),w2=lca(st2,ed2);
	dfs5(st2,w2),dfs5(ed2,w2);
	dfs3(w2,0);
	sort(num+1,num+1+n,cmp);
	for(int i=1,j=1;i<=n;i++) id[num[i]]=j,j+=(i==n||!equal(num[i+1],num[i]));
	w=lca(st,ed);
	getans(st,w);
	getans(ed,w);
	if(id[w]<=r) ans++;
	cout<<ans<<'\n';
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false),cin.tie(0);
	cin>>c>>n;
	for(int i=1,u,v;i<n;i++)
	{
		cin>>u>>v;
		G[u].emplace_back(v);
		G[v].emplace_back(u);
		deg[u]++,deg[v]++;
	}
	for(int i=1;i<=n;i++) num[i]=i,root=(deg[i]==(n-1)?i:root);
	dfs1(1,0),dfs2(1,1);
	for(int i=1;i<=n;i++) Fa[i]=fa[i],val[i]=val[i-1]+(deg[rnk[i]]==1);
	segtree.init();
	cin>>m;
	while(m--) solve();
	return 0;
}