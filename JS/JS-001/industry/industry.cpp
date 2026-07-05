#include<bits/stdc++.h>
using namespace std;
#define mp make_pair
#define pb emplace_back
#define sz(v) (int)((v).size())
#define ALL(v) (v).begin(),(v).end()
#define rALL(v) (v).rbegin(),(v).rend()
#define srt(v) sort(ALL(v))
#define rsrt(v) sort(rALL(v))
#define uni(v) (v).resize(unique(ALL(v))-(v).begin())
#define lb(v,x) (int)(lower_bound(ALL(v),(x))-(v).begin())
#define ub(v,x) (int)(upper_bound(ALL(v),(x))-(v).begin())
#define inf 0x3f3f3f3f
using ll=long long;
using ull=unsigned long long;
using i128=__int128_t;
using pii=pair<int,int>;
using pll=pair<ll,ll>;
using ld=long double;
using db=double;
mt19937_64 rng(114514);
int c,n;
vector<int> G[100100];
int f[100100],g[100100];
int fh[100100],gh[100100];
int rt[100100];
int pool_rt[100100];
ull hv[200200];
namespace seg
{
	const int N=3e7;
	int ls[N],rs[N],seg[N],tot;
	ull Hash[N];
	int update(int x,int l,int r,int p,int v)
	{
		int ret=++tot;
		ls[ret]=ls[x];
		rs[ret]=rs[x];
		seg[ret]=seg[x]+v;
		Hash[ret]=Hash[x]+v*hv[p];
		if(l==r) return ret;
		int mid=(l+r)/2;
		if(p<=mid) ls[ret]=update(ls[x],l,mid,p,v);
		else rs[ret]=update(rs[x],mid+1,r,p,v);
		return ret;
	}
	int comp(int x,int y,int l,int r)
	{
		if(l==r)
		{
			if(seg[x]<seg[y]) return -1;
			if(seg[x]==seg[y]) return 0;
			if(seg[x]>seg[y]) return 1;
		}
		int mid=(l+r)/2;
		if(Hash[rs[x]]!=Hash[rs[y]]) return comp(rs[x],rs[y],mid+1,r);
		return comp(ls[x],ls[y],l,mid);
	}
	int query(int x,int l,int r,int ql,int qr)
	{
		if(ql>qr) return 0;
		if(!x) return 0;
		if(ql==l&&r==qr) return seg[x];
		int mid=(l+r)/2;
		if(qr<=mid) return query(ls[x],l,mid,ql,qr);
		if(ql>mid) return query(rs[x],mid+1,r,ql,qr);
		return query(ls[x],l,mid,ql,mid)+query(rs[x],mid+1,r,mid+1,qr);
	}
};
int fa[100100],dep[100100];
int in[100100],out[100100],dfn,dnd[100100];
int anc[18][100100];
int siz[100100],son[100100],tp[100100];
void dfs1(int u,int fa)
{
	siz[u]=1;
	::fa[u]=fa;
	anc[0][u]=fa;
	dep[u]=dep[fa]+1;
	fh[u]=1;
	for(auto v:G[u])
		if(v!=fa)
		{
			dfs1(v,u);
			siz[u]+=siz[v];
			if(siz[v]>siz[son[u]]) son[u]=v;
			fh[u]=max(fh[u],1+fh[v]);
		}
}
void dfs4(int u,int fa)
{
	in[u]=++dfn;
	dnd[dfn]=u;
	if(!tp[u]) tp[u]=u;
	if(son[u])
	{
		tp[son[u]]=tp[u];
		dfs4(son[u],u);
	}
	for(auto v:G[u])
		if(v!=fa&&v!=son[u])
			dfs4(v,u);
	out[u]=dfn;
}
void dfs2(int u,int fa)
{
	int v1=gh[u]+1,v2=1;
	for(auto v:G[u])
		if(v!=fa)
		{
			int tmp=fh[v]+1;
			if(tmp>v1) swap(tmp,v1);
			if(tmp>v2) swap(tmp,v2);
		}
	for(auto v:G[u])
		if(v!=fa)
		{
			gh[v]=(fh[v]+1==v1)?(v2):(v1);
			dfs2(v,u);
		}
}
void dfs3(int u,int fa)
{
	for(auto v:G[u])
		if(v!=fa)
		{
			pool_rt[v]=pool_rt[u];
			pool_rt[v]=seg::update(pool_rt[v],1,n*2,g[v],1);
			pool_rt[v]=seg::update(pool_rt[v],1,n*2,f[v],-1);
			dfs3(v,u);
		}
}
vector<pii> pool[100100];
inline int is_anc(int u,int v)
{
	if(in[u]<=in[v]&&in[v]<=out[u])
	{
		int del=dep[v]-dep[u]-1;
		for(int i=0;i<18;i++)
			if(del>>i&1)
				v=anc[i][v];
		return v;
	}
	return 0;
}
inline int query_rk(int u,int v)
{
	if(u==v) return 1;
	int val;
	int w=is_anc(v,u);
	if(w) val=g[w];
	else val=f[v];
	return 2+seg::query(pool_rt[u],1,n*2,val+1,n*2);
}
vector<int> get(int s,int t)
{
	vector<int> ans;
	while(s!=t)
	{
		if(dep[s]<dep[t]) swap(s,t);
		ans.pb(s);
		s=fa[s];
	}
	ans.pb(s);
	return ans;
}
inline int lca(int u,int v)
{
	for(int i=17;i>=0;i--)
	{
		if(dep[anc[i][u]]>=dep[v]) u=anc[i][u];
		if(dep[anc[i][v]]>=dep[u]) v=anc[i][v];
	}
	if(u==v) return u;
	for(int i=17;i>=0;i--)
		if(anc[i][u]!=anc[i][v])
		{
			u=anc[i][u];
			v=anc[i][v];
		}
	return fa[u];
}
inline int get_anc(int u,int d)
{
	for(int i=0;i<18;i++)
		if(d>>i&1)
			u=anc[i][u];
	return u;
}
namespace seg2
{
	const int N=1e7;
	int ls[N],rs[N],tag[N],tot;
	pii mn[N];
	int update(int x,int l,int r,int ql,int qr,int v)
	{
		int ret=++tot;
		ls[ret]=ls[x];
		rs[ret]=rs[x];
		tag[ret]=tag[x];
		mn[ret]=mn[x];
		if(!mn[ret].second) mn[ret].second=l;
		if(ql<=l&&r<=qr)
		{
			tag[ret]+=v;
			mn[ret].first+=v;
			return ret;
		}
		int mid=(l+r)/2;
		if(ql<=mid) ls[ret]=update(ls[x],l,mid,ql,qr,v);
		if(qr>mid) rs[ret]=update(rs[x],mid+1,r,ql,qr,v);
		mn[ret]=min(mn[ls[ret]],mn[rs[ret]]);
		mn[ret].first+=tag[ret];
		if(!mn[ret].second) mn[ret].second=(!ls[ret])?(l):(r);
		return ret;
	}
	int query(int x,int l,int r,int p)
	{
		if(!x) return 0;
		if(l==r) return tag[x];
		int mid=(l+r)/2;
		if(p<=mid) return tag[x]+query(ls[x],l,mid,p);
		return tag[x]+query(rs[x],mid+1,r,p);
	}
	pii query(int x,int l,int r,int ql,int qr)
	{
		if(!x) return pii(0,ql);
		if(ql==l&&r==qr) return mn[x];
		int mid=(l+r)/2;
		if(qr<=mid)
		{
			auto ret=query(ls[x],l,mid,ql,qr);
			ret.first+=tag[x];
			return ret;
		}
		if(ql>mid)
		{
			auto ret=query(rs[x],mid+1,r,ql,qr);
			ret.first+=tag[x];
			return ret;
		}
		pii ret=min(query(ls[x],l,mid,ql,mid),query(rs[x],mid+1,r,mid+1,qr));
		ret.first+=tag[x];
		return ret;
	}
}
int rt_val[200200];
vector<pii> pool_val[200200];
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		G[u].pb(v);
		G[v].pb(u);
	}
	for(int i=1;i<=n*2;i++)
		hv[i]=rng();
	dfs1(1,0);
	dfs4(1,0);
	dfs2(1,0);
	for(int i=1;i<18;i++)
		for(int j=1;j<=n;j++)
			anc[i][j]=anc[i-1][anc[i-1][j]];
	for(int i=1;i<=n;i++)
		pool[fh[i]].pb(i,0);
	for(int i=2;i<=n;i++)
		pool[gh[i]].pb(i,1);
	int id=0;
	for(int i=1;i<=n;i++)
	{
		vector<array<int,3>> vec;
		for(auto pr:pool[i])
		{
			int u=pr.first;
			int tp=pr.second;
			int nd;
			if(!tp)
			{
				nd=rt[u];
				if(g[u]) nd=seg::update(nd,1,n*2,g[u],-1);
			}
			else
			{
				nd=rt[fa[u]];
				if(f[u]) nd=seg::update(nd,1,n*2,f[u],-1);
			}
			vec.push_back({nd,u,tp});
		}
		sort(ALL(vec),[&](auto A,auto B)
		{
			return seg::comp(A[0],B[0],1,n*2)==-1;
		});
		for(int pi=0;pi<sz(vec);pi++)
		{
			int pj=pi;
			while(pj+1<sz(vec)&&seg::comp(vec[pi][0],vec[pj+1][0],1,n*2)==0) pj++;
			id++;
			for(int p=pi;p<=pj;p++)
			{
				int u=vec[p][1];
				int tp=vec[p][2];
				if(!tp)
				{
					f[u]=id;
					if(fa[u]) rt[fa[u]]=seg::update(rt[fa[u]],1,n*2,f[u],1);
				}
				else
				{
					g[u]=id;
					rt[u]=seg::update(rt[u],1,n*2,g[u],1);
				}
			}
			pi=pj;
		}
	}
	for(int i=2;i<=n;i++)
		pool_val[f[i]].pb(i,0);
	for(int i=2;i<=n;i++)
		pool_val[g[i]].pb(i,1);
	for(int i=id;i;i--)
	{
		rt_val[i]=rt_val[i+1];
		for(auto pr:pool_val[i])
		{
			int u=pr.first;
			int tp=pr.second;
			if(!tp)
			{
				rt_val[i]=seg2::update(rt_val[i],1,n,1,n,1);
				rt_val[i]=seg2::update(rt_val[i],1,n,in[u],out[u],-1);
			}
			else
			{
				rt_val[i]=seg2::update(rt_val[i],1,n,in[u],out[u],1);
			}
		}
	}
	for(int i=2;i<=n;i++)
		pool_rt[1]=seg::update(pool_rt[1],1,n*2,f[i],1);
	dfs3(1,0);
	int q;
	cin>>q;
	while(q--)
	{
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(ox)
		{
			if(r==1)
			{
				if(ox&&oy)
				{
					int u=lca(s,t);
					cout<<dep[s]+dep[t]-dep[u]*2+1<<'\n';
				}
				else
					cout<<"1\n";
			}
			else if(!oy)
			{
				if(s==t)
					cout<<"1\n";
				else
				{
					int u=lca(s,t);
					int ln=dep[s]+dep[t]-dep[u]*2;
					int w=is_anc(t,s);
					int vval;
					if(!w) vval=f[t];
					else vval=g[w];
					vector<pii> seq;
					while(tp[s]!=tp[u])
					{
						seq.pb(in[s],in[tp[s]]);
						s=fa[tp[s]];
					}
					if(u==t)
					{
						if(s!=u)
							seq.pb(in[s],in[u]+1);
					}
					else
						seq.pb(in[s],in[u]);
					if(t!=u)
					{
						vector<pii> seq2;
						int tmp=fa[t];
						while(tp[tmp]!=tp[u])
						{
							seq2.pb(in[tp[tmp]],in[tmp]);
							tmp=fa[tp[tmp]];
						}
						if(tmp!=u)
							seq2.pb(in[u]+1,in[tmp]);
						while(sz(seq2))
						{
							seq.pb(seq2.back());
							seq2.pop_back();
						}
					}
					pii idm(inf,inf);
					for(auto rg:seq)
					{
						int l=rg.first;
						int r=rg.second;
						if(l>r) swap(l,r);
						idm=min(idm,seg2::query(rt_val[vval+1],1,n,l,r));
					}
					if(idm.first>r-2)
						cout<<1<<'\n';
					else
					{
						auto get_pos=[&](int p)
						{
							for(auto rg:seq)
							{
								int l=rg.first;
								int r=rg.second;
								if(p>abs(r-l)+1)
								{
									p-=abs(r-l)+1;
									continue;
								}
								if(l<=r) return l+p-1;
								else return l-p+1;
							}
							assert(0);
							return -1;
						};
						int mnid=-1;
						int cur=0;
						for(auto rg:seq)
						{
							int l=rg.first;
							int r=rg.second;
							if(l<=r)
							{
								if(idm.second>=l&&idm.second<=r)
								{
									mnid=idm.second-l+cur+1;
									break;
								}
							}
							else
							{
								if(idm.second>=r&&idm.second<=l)
								{
									mnid=l-idm.second+cur+1;
									break;
								}
							}
							cur+=abs(r-l)+1;
						}
						assert(~mnid);
						int ans=2;
						int tmp=r;
						{
							int l=0,r=mnid-1;
							while(l<r)
							{
								int mid=(l+r+1)/2;
								if(seg2::query(rt_val[vval+1],1,n,get_pos(mid))<=tmp-2)
									r=mid-1;
								else
									l=mid;
							}
							ans+=mnid-1-l;
						}
						{
							int l=mnid+1,r=ln+1;
							while(l<r)
							{
								int mid=(l+r)/2;
								if(seg2::query(rt_val[vval+1],1,n,get_pos(mid))<=tmp-2)
									l=mid+1;
								else
									r=mid;
							}
							ans+=l-mnid-1;
						}
						cout<<ans<<'\n';
					}
				}
			}
			else
			{
				vector<int> path=get(s,t);
				vector<int> sx={s},sy={t};
				if(ox) sx=path;
				if(oy) sy=path;
				int ans=0;
				for(auto x:sx) for(auto y:sy)
					ans+=(query_rk(x,y)<=r);
				cout<<ans<<'\n';
			}
		}
		else if(!oy)
			cout<<(query_rk(s,t)<=r)<<'\n';
		else
		{
			int tmp=r;
			int u=lca(s,t);
			int ln=dep[s]+dep[t]-dep[u]*2+1;
			int l=0,r=ln;
			while(l<r)
			{
				int mid=(l+r+1)/2;
				int v;
				if(mid<=dep[s]-dep[u]+1) v=get_anc(s,mid-1);
				else v=get_anc(t,ln-mid);
				if(query_rk(s,v)<=tmp)
					l=mid;
				else
					r=mid-1;
			}
			cout<<l<<'\n';
		}
	}
	return 0;
}