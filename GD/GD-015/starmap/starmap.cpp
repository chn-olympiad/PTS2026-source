#include "starmap.h"
#include <bits/stdc++.h>

#define fo(i,l,r) for(int i(l); i<=(r); ++i)
#define fu(i,l,r) for(int i(l); i<(r); ++i)
#define fd(i,l,r) for(int i(l); i>=(r); --i)

namespace MYSOLU {
	int tid;
}
void init(int c, int t) {
	MYSOLU::tid=c;
	return;
}

namespace MYSOLU {
	using namespace std;
	const int N=505,S=1<<24|7;
	int n,m,k,p,e[N][N],d[N],id[N][N];
	int fa[N],c[N];
	int find(int u) {
		return fa[u]<0?u:fa[u]=find(fa[u]);
	}
	void mer(int u,int v) {
		u=find(u),v=find(v);
		if(u==v) return ;
		fa[u]=v;
	}
	using bs=bitset<160>;
	using u64=unsigned long long;
	vector<bs> op;
	vector<vector<int>> op2;
	map<u64,int> f;
	bs g[S];
	int tot,pre[S],pren[S];
	void dfs(int u) {
		if(pre[u]==-1) return ;
		dfs(pren[u]);
		invert(op2[pre[u]]);
	}
	u64 hs(const bs &x) {
		u64 y=0;
		fd(i,(n*(n-1)>>1)-1,0) y=y*131+x[i];
		return y;
	}
	void bfs() {
		bs s;
		fo(i,1,n) fo(j,i+1,n) s.set(id[i][j],e[i][j]);
		f[hs(s)]=++tot;
		g[tot]=s;
		pre[tot]=-1;
		queue<int> Q;
		Q.emplace(tot);
		int maxn=-1,ansu=0;
		for(; Q.size()&&tot<S-5; Q.pop()) {
			int u=Q.front();
			if(int(g[u].count())>maxn) {
				maxn=g[u].count(),ansu=u;
			}
			fu(j,0,op.size()) {
				auto v=op[j]^g[u];
				if(f.count(hs(v))) continue;
				f[hs(v)]=++tot;
				g[tot]=v;
				pre[tot]=j;
				pren[tot]=u;
			}
		}
		report(maxn);
		dfs(ansu);
	}
	bool bz[N*N];
	void dfs2(int u) {
		if(bz[u]) return ;
		// assert(0<=u&&u<=(n*(n-1))/2);
		bz[u]=1;
		int mk=k*(k-1)>>1;
		fo(i,0,min(mk,u)) {
			int j=mk-i;
			if(j>n*(n-1)/2-u) continue;
			dfs2(u-i+j);
		}
	}
	void solve(int n_,int m_,int k_,int p_) {
		n=n_,m=m_,k=k_,p=p_;
		if(k==3) {
			fo(i,1,n) {
				d[i]=n-1;
				fo(j,1,n) d[i]-=e[i][j];
			}
			vector<tuple<int,int,int>> ans;
			const auto flip=[&](int x,int y) {
				// assert(x!=y);
				if(e[x][y]) ++d[x],++d[y];
				else --d[x],--d[y];
				e[x][y]^=1,e[y][x]^=1;
			};
			while(1) {
				int u=max_element(d+1,d+n+1)-d;
				if(d[u]<=1) break;
				int v=-1,w=-1;
				fo(i,1,n) if(i!=u&&!e[u][i]) {
					if(v==-1) v=i;
					else if(w==-1) w=i;
				}
				// assert(w!=-1);
				ans.emplace_back(u,v,w);
				flip(u,v);
				flip(u,w);
				flip(v,w);
			}
			int cur=n*(n-1);
			fo(i,1,n) cur-=d[i];
			report(cur/2);
			for(auto [i,j,k] : ans) invert({i,j,k});
			return ;
		}
		if(k==2) {
			report(n*(n-1)>>1);
			fo(i,1,n) fo(j,i+1,n) if(!e[i][j]) invert({i,j});
			return ;
		}
		if(1<=tid&&tid<=2) {
			int mm=0;
			fo(i,1,n) fo(j,i+1,n) id[i][j]=mm++;
			fu(s,0,1<<n) {
				if(__builtin_popcount(s)!=k) continue;
				bs x;
				fu(i,0,n) if(s>>i&1) fu(j,i+1,n) if(s>>j&1) x.set(id[i+1][j+1]);
				op.emplace_back(x);
				vector<int> y;
				fu(i,0,n) if(s>>i&1) y.push_back(i+1);
				op2.emplace_back(y);
			}
			bfs();
			return ;
		}
		fo(i,0,n-1) fa[i]=-1;
		fo(i,0,n-1) {
			fo(j,0,min(i,k-1)) {
				int y=k-1-j;
				if(y>n-1-i) continue;
				mer(i,i-j+y);
			}
		}
		fo(i,0,n-1) c[i]=n;
		fo(i,0,n-1) c[find(i)]=min(c[find(i)],i);
		int ans1=n*(n-1);
		fo(i,1,n) {
			d[i]=n-1;
			fo(j,1,n) d[i]-=e[i][j];
			ans1-=c[find(d[i])];
		}
		memset(bz,0,sizeof(bz));
		int cur=0,ans2=0;
		fo(i,1,n) fo(j,i+1,n) cur+=e[i][j];
		dfs2(cur);
		fo(i,0,n*(n-1)>>1) if(bz[i]) ans2=i;
		report(min(ans1>>1,ans2));
	}
	void clear() {
		memset(e,0,sizeof(e));
		op.clear();
		op2.clear();
		tot=0;
		f.clear();
	}
}

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	using MYSOLU::e;
	fu(i,0,m) e[u[i]][v[i]]=e[v[i]][u[i]]=1;
	MYSOLU::solve(n,m,k,p);
	MYSOLU::clear();
}

#undef fo
#undef fu
#undef fd