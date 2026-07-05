#include<iostream>
#include<vector>
#include<queue>
#include<algorithm>
using namespace std;
#define N 100010
int c,n,m,ans[N];
int d[N],fa[N],cnt,rk[N],tot,nrk[N];
int rt[N],bel[N],dep[N],jmp[N][21];
vector<int> g0[N],g1[N];
vector<int> p,pp;
struct node
{
	int x;
	vector<int> w;
	friend bool operator<(node a,node b)
	{
		return a.w<b.w;
	}
};
vector<node> h;
struct nodeq0
{
	int x,r,id;
};
vector<nodeq0> gq0[N];
struct nodeq1
{
	int x,lca,r,id;
};
vector<nodeq1> gq1[N];
class BIT
{
	public:
		int n,a[2*N];
		void init(int _n)
		{
			n=_n;
			for(int i=1;i<=n;i++)
			 a[i]=0;
		}
		void add(int x,int k)
		{
			while(x<=n)
			{
				a[x]+=k;
				x+=x&-x;
			}
		}
		int ask(int x)
		{
			int res=0;
			while(x>0)
			{
				res+=a[x];
				x&=x-1;
			}
			return res;
		}
		int queryge(int x)
		{
			return ask(n)-ask(x);
		}
}bt;
class segtree
{
	public:
		#define sN 40000010
		int cnt,a[sN],ls[sN],rs[sN];
		int update(int p,int l,int r,int x,int k)
		{
			if(l>x||r<x)
			 return p;
			int o=++cnt;
			if(l==r)
			{
				a[o]=a[p]+k;
				return o;
			}
			int mid=l+r>>1;
			ls[o]=update(ls[p],l,mid,x,k);
			rs[o]=update(rs[p],mid+1,r,x,k);
			a[o]=a[ls[o]]+a[rs[o]];
			return o;
		}
		int query(int o,int l,int r,int x,int y)
		{
			if(l>y||r<x||!o)
			 return 0;
			if(l>=x&&r<=y)
			 return a[o];
			int mid=l+r>>1;
			int q1=query(ls[o],l,mid,x,y);
			int q2=query(rs[o],mid+1,r,x,y);
			return q1+q2;
		}
}tr;
void dfs0(int u,int _fa,int c)
{
	rt[u]=tr.update(rt[_fa],1,cnt,rk[u],1);
	dep[u]=dep[_fa]+1;
	bel[u]=c;
	jmp[u][0]=_fa;
	for(int v:g1[u])
	{
		dfs0(v,u,c);
	}
}
int getlca(int x,int y)
{
	if(bel[x]!=bel[y])
	 return 0;
	if(dep[x]<dep[y])
	 swap(x,y);
	for(int i=20;i>=0;i--)
	if(dep[jmp[x][i]]>=dep[y])
	 x=jmp[x][i];
	if(x==y)
	 return x;
	for(int i=20;i>=0;i--)
	if(jmp[x][i]!=jmp[y][i])
	{
		x=jmp[x][i];
		y=jmp[y][i];
	}
	return jmp[x][0];
}
int getkk(int qwq)
{
	int l=1,r=cnt+tot,ans=cnt+tot+1;
	while(l<=r)
	{
//		cerr<<"::"<<l<<" "<<r<<endl;
		int mid=l+r>>1;
		if(bt.queryge(mid)+1<=qwq)
		{
			ans=mid;
			r=mid-1;
		}
		else
		{
			l=mid+1;
		}
	}
	return ans;
}
void dfs1(int u,int _fa)
{
//	cerr<<"now #"<<u<<endl;
	bt.add(rk[u],-1);
	tot++;
	nrk[u]=cnt+tot;
	bt.add(nrk[u],1);
	for(nodeq0 w:gq0[u])
	{
		int x=w.x;
		if(!nrk[x])
		{
			int res=bt.queryge(rk[x])+1;
			if(res<=w.r)
			 ans[w.id]++;
		}
		else
		{
			int res=bt.queryge(nrk[x])+1;
			if(res<=w.r)
			 ans[w.id]++;
		}
	}
	for(nodeq1 w:gq1[u])
	{
		int v=w.x,lca=w.lca;
//		cerr<<u<<" --> "<<v<<" lca="<<lca<<endl;
		int k=getkk(w.r);
//		cerr<<"k="<<k<<endl;
		if(lca==0)
		{
			if(k<=cnt+tot)
			{
				ans[w.id]+=min(tot,cnt+tot-k+1);
			}
			if(k<=cnt)
			{
				ans[w.id]+=tr.query(rt[v],1,cnt,k,cnt);
			}
		}
		else
		{
			if(k<=cnt+tot)
			{
//				cerr<<"AA "<<min(nrk[u]-nrk[lca]+1,cnt+tot-k+1)<<" | "<<nrk[u]<<" "<<nrk[lca]<<endl;
				ans[w.id]+=min(nrk[u]-nrk[lca]+1,cnt+tot-k+1);
			}
			if(k<=cnt)
			{
//				cerr<<"BB "<<tr.query(rt[v],1,cnt,k,cnt)<<" - "<<tr.query(rt[lca],1,cnt,k,cnt)<<endl;
				ans[w.id]+=tr.query(rt[v],1,cnt,k,cnt)-tr.query(rt[lca],1,cnt,k,cnt);
			}
		}
	}
	for(int v:g1[u])
	{
		dfs1(v,u);
	}
	bt.add(nrk[u],-1);
	nrk[u]=0;
	tot--;
	bt.add(rk[u],1);	
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>c;
	cin>>n;
	for(int i=1;i<=n-1;i++)
	{
		int u,v;
		cin>>u>>v;
		g0[u].push_back(v);
		g0[v].push_back(u);
	}
	for(int i=1;i<=n;i++)
	{
		d[i]=g0[i].size();
		if(d[i]<=1)
		{
			p.push_back(i);
		}
	}
	while(!p.empty())
	{
		h.clear();
		pp.clear();
		for(int u:p)
		{
			node val;
			val.x=u;
			for(int v:g0[u])
			if(rk[v]!=0)
			 val.w.push_back(rk[v]);
			sort(val.w.begin(),val.w.end());
			reverse(val.w.begin(),val.w.end());
			h.push_back(val);
		}
		sort(h.begin(),h.end());
		for(int i=0;i<h.size();i++)
		{
			int u=h[i].x;
			if(i==0||h[i].w!=h[i-1].w)
			 cnt++;
			rk[u]=cnt;
		}
		for(int u:p)
		{
			for(int v:g0[u])
			if(!rk[v])
			{
				fa[u]=v;
				d[fa[u]]--;
				if(d[fa[u]]<=1)
				{
					pp.push_back(fa[u]);
				}
			}
		}
		swap(p,pp);
	}
	int rt1=0,rt2=0;
	for(int i=1;i<=n;i++)
	{
		if(fa[i])
		{
			g1[fa[i]].push_back(i);
		}
		else
		{
			if(!rt1)
			 rt1=i;
			else if(!rt2)
			 rt2=i;
//			else
//			{
//				cerr<<"??? >2 root!"<<endl;
//				exit(114);
//			}
		}
	}
//	if(!rt1&&!rt2)
//	{
//		cerr<<"??? no root"<<endl;
//		exit(115);
//	}
	if(rt1)
	 dfs0(rt1,0,1);
	if(rt2)
	 dfs0(rt2,0,2);
	for(int j=1;j<=20;j++)
	for(int i=1;i<=n;i++)
	 jmp[i][j]=jmp[jmp[i][j-1]][j-1];
	cin>>m;
	for(int i=1;i<=m;i++)
	{
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(ox==0&&oy==0)
		{
			gq0[s].push_back(nodeq0{t,r,i});
			continue;
		}
		if(ox==0&&oy==1)
		{
			int lca=getlca(s,t);
			gq1[s].push_back(nodeq1{t,lca,r,i});
			continue;
		}
		if(c==2)
		{
			if(ox==1&&oy==0)
			{
				ans[i]=1;
			}
			if(ox==1&&oy==1)
			{
				if(bel[s]!=bel[t])
				{
					ans[i]=dep[s]+dep[t];
				}
				else
				{
					int lca=getlca(s,t);
					ans[i]=dep[s]+dep[t]-2*dep[lca]+1;
				}
			}
			continue;
		}
		if(bel[s]!=bel[t])
		{
			int tmp=s;
			while(tmp>0)
			{
				if(!oy)
				{
					gq0[tmp].push_back(nodeq0{t,r,i});
				}
				else
				{
					int lca1=getlca(tmp,t);
					gq1[tmp].push_back(nodeq1{t,lca1,r,i});
					int lca2=getlca(tmp,s);
					gq1[tmp].push_back(nodeq1{s,lca2,r,i});
				}
				tmp=jmp[tmp][0];
			}
			tmp=t;
			while(tmp>0)
			{
				if(!oy)
				{
					gq0[tmp].push_back(nodeq0{t,r,i});
				}
				else
				{
					int lca1=getlca(tmp,t);
					gq1[tmp].push_back(nodeq1{t,lca1,r,i});
					int lca2=getlca(tmp,s);
					gq1[tmp].push_back(nodeq1{s,lca2,r,i});
				}
				tmp=jmp[tmp][0];
			}
			if(oy)
			{
				ans[i]-=dep[s]+dep[t];
			}
		}
		else
		{
			int lca0=getlca(s,t);
			int tmp=s;
			while(dep[tmp]>=dep[lca0])
			{
				if(!oy)
				{
					gq0[tmp].push_back(nodeq0{t,r,i});
				}
				else
				{
					int lca1=getlca(tmp,t);
					gq1[tmp].push_back(nodeq1{t,lca1,r,i});
					int lca2=getlca(tmp,s);
					gq1[tmp].push_back(nodeq1{s,lca2,r,i});
				}
				tmp=jmp[tmp][0];
			}
			tmp=t;
			while(dep[tmp]>dep[lca0])
			{
				if(!oy)
				{
					gq0[tmp].push_back(nodeq0{t,r,i});
				}
				else
				{
					int lca1=getlca(tmp,t);
					gq1[tmp].push_back(nodeq1{t,lca1,r,i});
					int lca2=getlca(tmp,s);
					gq1[tmp].push_back(nodeq1{s,lca2,r,i});
				}
				tmp=jmp[tmp][0];
			}
			if(oy)
			{
				ans[i]-=dep[s]+dep[t]-2*dep[lca0]+1;
			}
		}
	}
	bt.init(2*n+1);
	for(int i=1;i<=n;i++)
	 bt.add(rk[i],1);
	if(rt1)
	 dfs1(rt1,0);
	if(rt2)
	 dfs1(rt2,0);
	for(int i=1;i<=m;i++)
	 cout<<ans[i]<<"\n";
}
