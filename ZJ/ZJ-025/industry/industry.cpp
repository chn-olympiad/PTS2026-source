#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
typedef long long ll;
const int N=1e5+5;
namespace sub1
{
int d[N];
void ATRI()
{
	int n;cin>>n;
	for(int i=1,u,v;i<n;++i)cin>>u>>v,++d[u],++d[v];
	int rt=0;
	for(int i=1;i<=n;++i)if(d[i]==n-1)rt=i;
	int m;cin>>m;
	while(m--)
	{
		int x,y,p,q,r;cin>>x>>y>>p>>q>>r;
		vector<int>X,Y,vec;
		X.push_back(x);
		if(p)
		{
			if(x!=y)X.push_back(y);
			if(x!=rt&&y!=rt)X.push_back(rt);
		}
		Y.push_back(y);
		if(q)
		{
			if(x!=y)Y.push_back(x);
			if(x!=rt&&y!=rt)Y.push_back(rt);
		}
		for(int i:X)for(int j:Y)
			if(i==j)vec.push_back(1);
			else if(i==rt)vec.push_back(2);
			else if(j==rt)vec.push_back(2);
			else vec.push_back(3);
		int res=0;
		for(int i:vec)res+=i<=r;
		cout<<res<<"\n";
	}
}
}
namespace sub2
{
vector<int>g[N];
int n,son[N],siz[N],dfn[N],top[N],fa[N],dep[N],len[N<<2],tg[N<<2];
ll s[N<<2];
void gs(int u,int f)
{
	dep[u]=dep[f]+1,fa[u]=f,siz[u]=1;
	for(int v:g[u])if(v!=f)
	{
		gs(v,u),siz[u]+=siz[v];
		if(siz[v]>siz[son[u]])son[u]=v;
	}
}
void gt(int u,int f,int t)
{
	dfn[u]=++dfn[0],top[u]=t;
	if(son[u])gt(son[u],u,t);
	for(int v:g[u])if(v!=f&&v!=son[u])gt(v,u,v);
}
inline void pushup(int p){s[p]=s[p<<1]+s[p<<1|1];}
inline void add(int p,int k){s[p]+=1ll*len[p]*k,tg[p]+=k;}
inline void pushdown(int p){if(tg[p])add(p<<1,tg[p]),add(p<<1|1,tg[p]),tg[p]=0;}
void build(int p,int l,int r)
{
	len[p]=r-l+1;
	if(l==r)return;
	int mid=l+r>>1;
	build(p<<1,l,mid),build(p<<1|1,mid+1,r);
}
void modify(int p,int l,int r,int L,int R,int k)
{
	if(L<=l&&r<=R)return add(p,k);
	int mid=l+r>>1;pushdown(p);
	if(L<=mid)modify(p<<1,l,mid,L,R,k);
	if(R>mid)modify(p<<1|1,mid+1,r,L,R,k);
	pushup(p);
}
ll query(int p,int l,int r,int L,int R)
{
	if(L<=l&&r<=R)return s[p];
	int mid=l+r>>1;ll res=0;pushdown(p);
	if(L<=mid)res+=query(p<<1,l,mid,L,R);
	if(R>mid)res+=query(p<<1|1,mid+1,r,L,R);
	return res;
}
void modify(int u,int v,int k)
{
	while(top[u]!=top[v])
	{
		if(dep[top[u]]<dep[top[v]])swap(u,v);
		modify(1,1,n,dfn[top[u]],dfn[u],k),u=fa[top[u]];
	}
	if(dep[u]>dep[v])swap(u,v);
	modify(1,1,n,dfn[u],dfn[v],k);
}
ll query(int u,int v)
{
	ll res=0;
	while(top[u]!=top[v])
	{
		if(dep[top[u]]<dep[top[v]])swap(u,v);
		res+=query(1,1,n,dfn[top[u]],dfn[u]),u=fa[top[u]];
	}
	if(dep[u]>dep[v])swap(u,v);
	res+=query(1,1,n,dfn[u],dfn[v]);
	return res;
}
void ATRI()
{
	cin>>n;
	for(int i=1,u,v;i<n;++i)cin>>u>>v,g[u].push_back(v),g[v].push_back(u);
	gs(1,0),gt(1,0,1),build(1,1,n);
	int m;cin>>m;
	while(m--)
	{
		int x,y,p,q,r;cin>>x>>y>>p>>q>>r;
		if(p)modify(x,y,1);
		else modify(x,x,1);
		int res=q?query(x,y):query(y,y);
		if(p)modify(x,y,-1);
		else modify(x,x,-1);
		cout<<res<<"\n";
	}
}
}
namespace sub3
{
int n;
struct dat{vector<dat>v;}t[N];
int cmp(const dat &x,const dat &y)
{

	int lim=min(x.v.size(),y.v.size());
	for(int i=0;i<lim;++i)
	{
		int r=cmp(x.v[i],y.v[i]);
		if(r)return r;
	}
	return x.v.size()>y.v.size()?1:x.v.size()<y.v.size()?-1:0;
}
vector<int>g[N];
void dfs(int u,int f)
{
	t[u].v.clear();
	for(int v:g[u])if(v!=f)dfs(v,u),t[u].v.push_back(t[v]),t[u].v.insert(t[u].v.end(),t[v].v.begin(),t[v].v.end());
	sort(t[u].v.begin(),t[u].v.end(),[=](const dat &x,const dat &y){return cmp(x,y)==-1;});
}
int solve(int x,int y)
{
	dfs(x,0);
	int res=1;
	for(int i=1;i<=n;++i)if(i!=y)res+=cmp(t[i],t[y])==1;
	return res;
}
void ATRI()
{
	cin>>n;
	for(int i=1,u,v;i<n;++i)cin>>u>>v,g[u].push_back(v),g[v].push_back(u);
	int m;cin>>m;
	for(int i=1,x,y,p,q,r;i<=m;++i)cin>>x>>y>>p>>q>>r,cout<<(solve(x,y)<=r)<<"\n";
}
}
int main()
{
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;cin>>c;
	if(c==1)sub1::ATRI();
	else if(c==2)sub2::ATRI();
	else sub3::ATRI();
	return 0;
}