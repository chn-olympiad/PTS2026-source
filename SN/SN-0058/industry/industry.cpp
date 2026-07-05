#include<bits/stdc++.h>
using namespace std;
const int maxn=2e5+5;
int c, n, m, d[maxn], num[maxn], rt, dfn[maxn], idx, son[maxn], siz[maxn], top[maxn];
struct edge{
	int nxt, to;
}edge[maxn<<1];
int head[maxn], edgenum;
void add(int from,int to)
{
	edge[++edgenum].nxt=head[from];
	edge[edgenum].to=to;
	head[from]=edgenum;
}
int dep[maxn], f[maxn][20];
void dfs(int u,int fa)
{
	dep[u]=dep[fa]+1;
	siz[u]=1;
	f[u][0]=fa;
	for(int i=1;i<=18;i++)
	{
		f[u][i]=f[f[u][i-1]][i-1];
	}
	for(int i=head[u];i;i=edge[i].nxt)
	{
		int v=edge[i].to;
		if(v==fa) continue;
		dfs(v, u);
		siz[u]+=siz[v];
		if(siz[son[u]]<siz[v]) son[u]=v;
	}
}
void dfs2(int u,int t)
{
	top[u]=t;
	dfn[u]=++idx;
	if(!son[u]) return ;
	dfs2(son[u], t);
	for(int i=head[u];i;i=edge[i].nxt)
	{
		int v=edge[i].to;
		if(v==f[u][0]||v==son[u]) continue;
		dfs2(v, v);
	}
}
#define lid id<<1
#define rid id<<1|1
struct seg_tree{
	int l, r, sum0, sum1, sum2, lazy;
}tr[maxn<<2];
void pushup(int id)
{
	tr[id].sum0=tr[lid].sum0+tr[rid].sum0;
	tr[id].sum1=tr[lid].sum1+tr[rid].sum1;
	tr[id].sum2=tr[lid].sum2+tr[rid].sum2;
}
void build(int id,int l,int r)
{
	tr[id].l=l, tr[id].r=r;
	if(l==r) 
	{
		tr[id].sum0=1;
		tr[id].sum1=tr[id].sum2=0;
		return ;
	}
	int mid=(l+r)>>1;
	build(lid, l, mid);
	build(rid, mid+1, r);
	pushup(id);
}
void pushdown(int id)
{
	if(tr[id].lazy)
	{
		if(tr[id].lazy==1) tr[lid].sum2=tr[lid].sum1, tr[lid].sum1=tr[lid].sum0, tr[lid].sum0=0;
		else tr[lid].sum1=tr[lid].sum2=0, tr[lid].sum0=tr[lid].r-tr[lid].l+1;
		if(tr[id].lazy==1) tr[rid].sum2=tr[rid].sum1, tr[rid].sum1=tr[rid].sum0, tr[rid].sum0=0;
		else tr[rid].sum1=tr[rid].sum2=0, tr[rid].sum0=tr[rid].r-tr[rid].l+1;
		tr[lid].lazy=tr[rid].lazy=tr[id].lazy;
		tr[id].lazy=0;
	}
}
void modify(int id,int l,int r,int val)
{
	if(tr[id].l>=l&&tr[id].r<=r)
	{
		if(val==1) tr[id].sum2=tr[id].sum1, tr[id].sum1=tr[id].sum0, tr[id].sum0=0;
		else tr[id].sum1=tr[id].sum2=0, tr[id].sum0=tr[id].r-tr[id].l+1;
		tr[id].lazy=val;
		return ;
	}
	pushdown(id);
	int mid=(tr[id].l+tr[id].r)>>1;
	if(l>mid) modify(rid, l, r, val);
	else if(r<=mid) modify(lid, l, r, val);
	else modify(lid, l, mid, val), modify(rid, mid+1, r, val);
	pushup(id);
}
void update(int x,int y,int val)
{
	while(top[x]!=top[y])
	{
		if(dep[top[x]]<dep[top[y]]) swap(x, y);
		modify(1, dfn[top[x]], dfn[x], val);
		x=f[top[x]][0];
	}
	if(dep[x]<dep[y]) swap(x, y);
	modify(1, dfn[y], dfn[x], val);
}
int LCA(int x,int y)
{
	if(dep[x]<dep[y]) swap(x, y);
	for(int i=18;i>=0;i--)
	{
		if(dep[f[x][i]]>=dep[y]) x=f[x][i];
	}
	if(x==y) return x;
	for(int i=18;i>=0;i--)
	{
		if(f[x][i]!=f[y][i])
		{
			x=f[x][i], y=f[y][i];
		}
	}
	return f[x][0];
}
bool cmp(int a,int b)
{
	return a>b;
}
vector<int> vec[maxn];
void dfs1(int u,int fa)
{
	d[u]=d[fa]+1;
	vec[u].push_back(0);
	for(int i=head[u];i;i=edge[i].nxt)
	{
		int v=edge[i].to;
		if(v==fa) continue;
		dfs1(v, u);
		for(int j:vec[v])
		{
			vec[u].push_back(j+1);
		}
	}
	sort(vec[u].begin(), vec[u].end(), cmp);
}
int F(int x,int y)
{
	if(c==1)
	{
		if(x==y) return 1;
		if(x==rt||y==rt) return 2;
		return 3;
	}
	for(int i=0;i<=n;i++) d[i]=0, vec[i].clear();
	dfs1(x, 0);
	int rk=1;
	for(int i=1;i<=n;i++)
	{
		if(i==y) continue;
		bool fl=0;
		for(int j=0;j<min(vec[y].size(), vec[i].size());j++)
		{
			if(vec[y][j]<vec[i][j])
			{
				fl=1;
				rk++;
				break;
			}
			else if(vec[y][j]>vec[i][j])
			{
				fl=1;
				break;
			}
		}
		if(!fl)
		{
			rk+=(vec[i].size()>vec[y].size());
		}
	}
	return rk;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin>>c>>n;
	for(int i=1;i<n;i++)
	{
		int u, v;
		cin>>u>>v;
		add(u, v), add(v, u);
		num[u]++, num[v]++;
	}
	if(c==1)
	{
		for(int i=1;i<=n;i++)
		{
			if(num[i]==n-1) 
			{
				rt=i;
				break;
			}
		}		
	}
	dfs(1, 0);
//	dfs2(1, 1);
//	build(1, 1, n);
	cin>>m;
	while(m--)
	{
		int s, t, opx, opy, r;
		cin>>s>>t>>opx>>opy>>r;
//		if(r==1)
//		{
//			if(!opx) update(s, s, 1);
//			else update(s, t, 1);
//			if(!opy) update(t, t, 1);
//			else update(s, t, 1);
//			cout<<tr[1].sum2<<endl;
//			if(!opx) update(s, s, 2);
//			else update(s, t, 2);
//			if(!opy) update(t, t, 2);
//			else update(s, t, 2);
//			continue;
//		}
		vector<int> X, Y;
		if(!opx) X.push_back(s);
		else 
		{
			int lca=LCA(s, t);
			int x=s;
			while(x!=lca)
			{
				X.push_back(x);
				x=f[x][0];
			}
			X.push_back(lca);
			x=t;
			while(x!=lca)
			{
				X.push_back(x);
				x=f[x][0];
			}
		}
		if(!opy) Y.push_back(t);
		else 
		{
			int lca=LCA(s, t);
			int x=s;
			while(x!=lca)
			{
				Y.push_back(x);
				x=f[x][0];
			}
			Y.push_back(lca);
			x=t;
			while(x!=lca)
			{
				Y.push_back(x);
				x=f[x][0];
			}
		}
		int cnt=0;
		for(int x:X)
		{
			for(int y:Y)
			{
				if(r==1)
				{
					if(x==y) cnt++;
					continue;
				}
				if(F(x, y)<=r) 
				{
					cnt++;
				}
			}
		}
		cout<<cnt<<"\n";
	}
	return 0;
}
