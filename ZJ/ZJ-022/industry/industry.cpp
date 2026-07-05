#include<bits/stdc++.h>
using namespace std;
#define eb emplace_back
#define rep(i,l,r) for(int i=(l); i<=(r); ++i)
#define rep_(i,l,r) for(int i=(l); i>=(r); --i)
typedef vector<int> vi;
constexpr int N=100100,M=N*68;
int cid,n,q,fa[N],coef,mxdep,dep[N],st[N][17]; vi v[N];
int res[N<<1],vis[N<<1],rnk,rk[N<<1]; vi w1[N<<1],w2[N<<1];
vi tr[M]; int pc=1,tot[M]; map<int,int> son[M];
void dfs(int u)
{
	st[u][0]=fa[u];
	rep(i,1,16) st[u][i]=st[st[u][i-1]][i-1];
	mxdep=max(mxdep,dep[u]);
	for(int to:v[u])
		if(to!=fa[u]) fa[to]=u,dep[to]=dep[u]+1,dfs(to);
}
int lca(int x,int y)
{
	if(dep[x]<dep[y]) swap(x,y);
	int d=dep[x]-dep[y];
	rep_(i,coef,0) if(d&1<<i) x=st[x][i];
	if(x==y) return x;
	rep_(i,coef,0) if(st[x][i]!=st[y][i]) x=st[x][i],y=st[y][i];
	return fa[x];
}
int fad(int x,int d)
{
	rep_(i,coef,0) if(d&1<<i) x=st[x][i];
	return x;
}
void Add(int x)
{
	reverse(w1[x].begin(),w1[x].end());
	int now=1;
	for(int i:w1[x])
	{
		if(!son[now].count(i)) son[now][i]=++pc;
		++tot[now],now=son[now][i];
	}
	++tot[now],tr[now].eb(x),vis[x]=1;
}
void Del(int x)
{
	int now=1;
	for(int i:w1[x])
	{
		if(tot[son[now][i]]==1) { --tot[now],son[now].erase(i); return; }
		--tot[now],now=son[now][i];
	}
	--tot[now];
}

struct BIT
{
	int n,tr[N<<1];
	void Clear(int _) { n=_; rep(i,1,n) tr[i]=0; }
	void Add(int x,int z) { while(x<=n) tr[x]+=z,x+=x&-x; }
	int Sum(int x) { int s=0; while(x) s+=tr[x],x^=x&-x; return s; }
};
struct que { int x,y,z,id,op; };
BIT bit; vector<que> vq[N]; int ans[N],nowrk[N<<1];
void Add2(int u,int z)
	{ nowrk[u]=z,bit.Add(rnk+1+1-z,1); }
void Del2(int u,int z)
	{ nowrk[u]=0,bit.Add(rnk+1+1-z,-1); }
int Que(int u)
	{ return 1+bit.Sum(rnk+1+1-nowrk[u]-1); }
void dfs2(int u)
{
	Add2(u,rnk+1);
	for(que Q:vq[u])
	{
		if(!Q.op) { ans[Q.id]+=Que(Q.y)<=Q.z; continue; }
		int X=Q.x,Y=Q.y,Z=lca(X,Y),s=0;
		if(Que(Z)<=Q.z)
		{
			s=dep[X]-dep[Z]+1; int d=dep[Y]-dep[Z];
			int L=0,R=d-1,mid,ss=-1;
			while(L<=R) mid=L+R>>1,Que(fad(Y,d-1-mid))<=Q.z? (ss=mid,L=mid+1):R=mid-1;
			s+=ss+1;
		}
		else
		{
			int d=dep[X]-dep[Z];
			int L=0,R=d-1,mid,ss=-1;
			while(L<=R) mid=L+R>>1,Que(fad(X,mid))<=Q.z? (ss=mid,L=mid+1):R=mid-1;
			s+=ss+1;
		}
		ans[Q.id]+=s;
	}
	Del2(u,rnk+1);
	for(int to:v[u])
		if(to!=fa[u])
		{
			Del2(to,rk[to]),Add2(u,rk[to+n]);
			dfs2(to);
			Del2(u,rk[to+n]),Add2(to,rk[to]);
		}
}
void Solve()
{
	cin>>cid>>n;
	rep(i,1,n-1)
	{
		int x,y; cin>>x>>y;
		v[x].eb(y),v[y].eb(x);
	}
	dfs(1),coef=31^__builtin_clz(mxdep+1);
	if(cid==1)
	{
		int rt=0;
		rep(i,1,n) if((int)v[i].size()==n-1) { rt=i; break; }
		rep(i,2,n) rk[i]=(i==rt? 2:1);
		rep(i,2,n) rk[i+n]=(fa[i]==rt? 2:1);
		rnk=2;
	}
	else
	{
		rep(i,2,n)
			res[i]=(int)v[i].size()-1,res[i+n]=(int)v[fa[i]].size()-1;
		rep(i,2,n)
			for(int j:v[i]) if(j!=fa[i]) w2[j].eb(i);
		rep(i,1,n)
			for(int j:v[i]) if(j!=fa[i])
				for(int k:v[i]) if(k!=fa[i]&&k!=j) w2[j].eb(k+n);
		rep(i,2,n)
			for(int j:v[i]) if(j!=fa[i]) w2[i+n].eb(j+n);
		rep(i,2,n)
		{
			if(!res[i]) Add(i);
			if(!res[i+n]) Add(i+n);
		}
		while(tot[1])
		{
			++rnk; int now=1;
			while(!son[now].empty())
			{
				if(!tr[now].empty()) break;
				now=son[now].begin()->second;
			}
			for(int i:tr[now])
			{
				rk[i]=rnk,Del(i);
				for(int j:w2[i])
				{
					if(vis[j]) continue;
					w1[j].eb(rk[i]);
					if(!--res[j]) Add(j);
				}
			}
			tr[now].clear();
		}		
	}
	bit.Clear(rnk+1);
	rep(i,2,n) Add2(i,rk[i]);
	cin>>q;
	rep(i,1,q)
	{
		int x,y,X,Y,z; cin>>x>>y>>X>>Y>>z;
		if(z==1)
		{
			if(!X&&!Y) ans[i]=(x==y);
			if(X&&Y) ans[i]=dep[x]+dep[y]-dep[lca(x,y)]*2+1;
			if(X^Y) ans[i]=1;
			continue;
		}
		int xs=x,xt=X? y:x;
		if(dep[xs]<dep[xt]) swap(xs,xt);
		if(!Y)
		{
			while(dep[xs]>dep[xt])
				vq[xs].eb((que){y,y,z,i,0}),xs=fa[xs];
			while(xs!=xt)
				vq[xs].eb((que){y,y,z,i,0}),xs=fa[xs],
				vq[xt].eb((que){y,y,z,i,0}),xt=fa[xt];
			vq[xs].eb((que){y,y,z,i,0}),xs=fa[xs];
		}
		else
		{
			int ys=x,yt=y;
			while(dep[xs]>dep[xt])
				vq[xs].eb((que){xs,ys,z,i,1}),vq[xs].eb((que){xs,yt,z,i,1}),--ans[i],xs=fa[xs];
			while(xs!=xt)
				vq[xs].eb((que){xs,ys,z,i,1}),vq[xs].eb((que){xs,yt,z,i,1}),--ans[i],xs=fa[xs],
				vq[xt].eb((que){xt,ys,z,i,1}),vq[xt].eb((que){xt,yt,z,i,1}),--ans[i],xt=fa[xt];
			vq[xs].eb((que){xs,ys,z,i,1}),vq[xs].eb((que){xs,yt,z,i,1}),--ans[i],xs=fa[xs];
		}
	}
	dfs2(1);
	rep(i,1,q) cout<<ans[i]<<'\n';
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	int T=1;
	while(T--) Solve();
	return 0;
}