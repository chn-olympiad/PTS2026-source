#include<bits/stdc++.h>
using namespace std;
typedef unsigned long long ULL;
typedef long long LL;
const int N=2e3+10,M=131,P=1e5+10,Q=20;
int c,n,m,d[P],f[N][N],S,T,ox,oy,r,st[P],rt,p[P][25],dep[P];
ULL s[P];
vector<int> g[P],xx,yy;
priority_queue<ULL> q;
map<ULL,int> mp;
void dfs1(int u,int l)
{
	for(int v: g[u])
	{
		if(v==l) continue;
		d[u]++;
		dfs1(v,u);
	}
	return;
}
void dfs2(int u,int l)
{
	for(int v: g[u])
	{
		if(v==l) continue;
		dfs2(v,u);
		s[u]+=s[v];
	}
	s[u]*=M;
	q.push(s[u]);
	return;
}
void init()
{
	for(int i=1;i<=n;i++)
	{
		memset(s,0,sizeof(s));
		mp.clear();
		memset(d,0,sizeof(d));
		dfs1(i,0);
		for(int j=1;j<=n;j++)
		{
			if(!d[j]) s[j]=1;
		}
		dfs2(i,0);
		int cnt=1;
		while(q.size())
		{
			ULL t=q.top();
			mp[t]=cnt;
			while(q.size()&&q.top()==t)
			{
				q.pop();
				cnt++;
			} 
		}
		for(int j=1;j<=n;j++) f[i][j]=mp[s[j]];
	}
	return;
}
LL check()
{
	LL ans=0;
	int lx=S,rx=S,ly=T,ry=T;
	if(ox) rx=T;
	if(oy) ly=S;
	for(int i=lx;i<=rx;i++)
	{
		for(int j=ly;j<=ry;j++)
		{
			if(f[i][j]<=r) ans++;
		}
	}
	return ans;
}
int ff(int x,int y)
{
	if(x==rt)
	{
		if(y==rt) return 1;
		return 2;
	}
	if(x==y) return 1;
	if(rt==y) return 2;
	return 3;
}
void solve()
{
	for(int i=1;i<n;i++)
	{
		int u,v;
		scanf("%d%d",&u,&v);
		if(rt==0&&st[u]) rt=u;
		else if(rt==0&&st[v]) rt=v;
		else{
			st[u]=1;
			st[v]=1;
		}
	}
	scanf("%d",&m);
	while(m--)
	{
		scanf("%d%d%d%d%d",&S,&T,&ox,&oy,&r);
		xx.clear();
		yy.clear();
		xx.push_back(S);
		yy.push_back(T);
		if(S!=T)
		{
			if(ox)
			{
				if(rt!=S) xx.push_back(rt);
				if(rt!=T) xx.push_back(T);
			}
			if(oy)
			{
				if(rt!=T) yy.push_back(rt);
				if(rt!=S) yy.push_back(S);
			}
		}
		int ans=0;
		for(int x: xx)
		{
			for(int y: yy)
			{
				if(ff(x,y)<=r) ans++;
			}
		}
		printf("%d\n",ans);
	}
	return;
}
void ddfs(int u,int l)
{
	for(int v: g[u])
	{
		if(v==l) continue;
		p[v][0]=u;
		for(int k=1;k<Q;k++) p[v][k]=p[p[v][k-1]][k-1];
		dep[v]=dep[u]+1;
		ddfs(v,u);
	}
	return;
}
int lca(int u,int v)
{
	if(dep[u]<dep[v]) swap(u,v);
	for(int k=Q-1;k>=0;k--)
	{
		if(dep[p[u][k]]>=dep[v]) u=p[u][k];
	}
	if(u==v) return u;
	for(int k=Q-1;k>=0;k--)
	{
		if(p[u][k]!=p[v][k])
		{
			u=p[u][k];
			v=p[v][k];
		}
	}
	return u;
}
LL find()
{
	if(S==T) return 1;
	int op=ox+oy;
	if(!op) return 0;
	if(op==1) return 1;
	int fa=lca(S,T);
	if(dep[S]>dep[T]) swap(S,T);
	if(fa==S) return dep[T]-dep[S]+1;
	return dep[S]+dep[T]-2*dep[fa]+3;
}
void solve2()
{
	for(int i=1;i<n;i++)
	{
		int u,v;
		scanf("%d%d",&u,&v);
		g[u].push_back(v);
		g[v].push_back(u);
	}
	ddfs(1,0);
	scanf("%d",&m);
	while(m--)
	{
		scanf("%d%d%d%d%d",&S,&T,&ox,&oy,&r);
		printf("%lld\n",find());
	}
	return;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&c,&n);
	if(c>2)
	{
		for(int i=1;i<n;i++)
		{
			int u,v;
			scanf("%d%d",&u,&v);
			g[u].push_back(v);
			g[v].push_back(u);
		}
		init();
		scanf("%d",&m);
		while(m--)
		{
			scanf("%d%d%d%d%d",&S,&T,&ox,&oy,&r);
			printf("%lld\n",check());
		}
	}
	else
	{
		if(c==1) solve();
		else solve2();
	}
	return 0;
}
