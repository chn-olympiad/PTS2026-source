#include<bits/stdc++.h>
#define ull unsigned long long
using namespace std;
const int MAXN=1e5+5,MAXS=2e7+5;
mt19937_64 rnd(time(0));
ull hw[MAXN*2];
int _,n,m;
struct Segt1 {
	int ls[MAXS],rs[MAXS],sz[MAXS],tot; ull hs[MAXS];
	void ins(int x,int c,int l,int r,int q,int &p) {
		sz[p=++tot]=sz[q]+c,hs[p]=hs[q]+c*hw[x];
		if(l==r) return ;
		int mid=(l+r)>>1;
		if(x<=mid) ins(x,c,l,mid,ls[q],ls[p]),rs[p]=rs[q];
		else ins(x,c,mid+1,r,rs[q],rs[p]),ls[p]=ls[q];
	}
	int cmp(int q,int p) {
		if(hs[q]==hs[p]) return 0;
		for(int l=1,r=2*n;l!=r;) {
			int mid=(l+r)>>1;
			if(hs[rs[p]]==hs[rs[q]]) p=ls[p],q=ls[q],r=mid;
			else l=mid+1,p=rs[p],q=rs[q];
		}
		return sz[p]-sz[q];
	}
}	S;
struct Segt2 {
	int ls[MAXS],rs[MAXS],sz[MAXS],tot;
	void ins(int x,int c,int l,int r,int q,int &p) {
		sz[p=++tot]=sz[q]+c;
		if(l==r) return ;
		int mid=(l+r)>>1;
		if(x<=mid) ins(x,c,l,mid,ls[q],ls[p]),rs[p]=rs[q];
		else ins(x,c,mid+1,r,rs[q],rs[p]),ls[p]=ls[q];
	}
	int qry(int h,int p) {
		int s=0;
		for(int l=1,r=m;l!=r;) {
			int mid=(l+r)>>1;
			if(h<=mid) s+=sz[rs[p]],r=mid,p=ls[p];
			else l=mid+1,p=rs[p];
		}
		return s;
	}
}	T;
int f[MAXN],g[MAXN],fa[MAXN],dep[MAXN],deg[MAXN],vf[MAXN],vg[MAXN],sum[MAXN];
int siz[MAXN],hson[MAXN],top[MAXN],dfn[MAXN],efn[MAXN],rk[MAXN],dcnt=0;
vector <int> G[MAXN];
void dfs1(int u,int fz) {
	deg[u]=G[u].size(),dep[u]=dep[fz]+1,fa[u]=fz,siz[u]=1;
	if(fz) G[u].erase(find(G[u].begin(),G[u].end(),fz));
	for(int v:G[u]) {
		dfs1(v,u),siz[u]+=siz[v];
		if(siz[v]>siz[hson[u]]) hson[u]=v;
	}
}
void dfs2(int u,int up) {
	top[u]=up,dfn[u]=++dcnt,rk[dcnt]=u;
	if(hson[u]) dfs2(hson[u],up);
	for(int v:G[u]) if(v^hson[u]) dfs2(v,v);
	efn[u]=dcnt;
}
struct info { int x,o,u; };
inline bool operator<(const info&x,const info&y) {
	int o=S.cmp(x.u,y.u);
	return o?o<0:(x.o!=y.o?x.o<y.o:x.u<y.u);
}
priority_queue <info> Q;
void chk(int x) {
	if(deg[x]==1) {
		for(int y:G[x]) if(!f[y]) return Q.push({y,1,vg[y]=sum[x]});
		Q.push({x,0,vf[x]=sum[x]});
	} else if(!deg[x]) {
		for(int y:G[x]) if(vg[y]<0) {
			S.ins(f[y],-1,1,2*n,sum[x],vg[y]);
			Q.push({y,1,vg[y]});
		}
		if(vf[x]<0) {
			if(fa[x]) S.ins(g[x],-1,1,2*n,sum[x],vf[x]);
			else vf[x]=sum[x];
			Q.push({x,0,vf[x]});
		}
	}
}
int rt[MAXN];
int in(int x,int y) {
	while(dep[fa[top[x]]]>dep[y]) x=fa[top[x]];
	if(fa[top[x]]==y) return top[x];
	return hson[y];
}
int LCA(int x,int y) {
	while(top[x]!=top[y]) {
		if(dep[top[x]]<dep[top[y]]) swap(x,y);
		x=fa[top[x]];
	}
	return dep[x]<dep[y]?x:y;
}
int dis(int x,int y) {
	return dep[x]+dep[y]-2*dep[LCA(x,y)]+1;
}
int qry(int x,int y,int r) {
	if(x==y) return 1;
	int z=dfn[y]<=dfn[x]&&dfn[x]<=efn[y]?g[in(x,y)]:f[y];
	return T.qry(z,rt[x])<=r-2;
}
signed main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
	cin>>_>>n;
	for(int i=1;i<=2*n;++i) hw[i]=rnd();
	for(int i=1,u,v;i<n;++i) cin>>u>>v,G[u].push_back(v),G[v].push_back(u);
	dfs1(1,0),dfs2(1,1);
	for(int i=1;i<=n;++i) vf[i]=vg[i]=-1;
	for(int i=1;i<=n;++i) chk(i);
	for(int ls=-1;Q.size();) {
		int x=Q.top().x,o=Q.top().o,nw=Q.top().u; Q.pop();
		if(!m||S.cmp(ls,nw)) ++m,ls=nw;
		if(o) {
			g[x]=m,S.ins(g[x],1,1,2*n,sum[x],sum[x]),--deg[x],chk(x);
		} else {
			f[x]=m;
			if(x!=1) --deg[fa[x]],S.ins(f[x],1,1,2*n,sum[fa[x]],sum[fa[x]]),chk(fa[x]);
		}
	}
	for(int i=2;i<=n;++i) T.ins(f[i],1,1,m,rt[1],rt[1]);
	for(int i=2,u;i<=n;++i) {
		u=rk[i],rt[u]=rt[fa[u]];
		T.ins(f[u],-1,1,m,rt[u],rt[u]);
		T.ins(g[u],1,1,m,rt[u],rt[u]);
	}
	int q; cin>>q;
	for(int s,t,ox,oy,r;q--;) {
		cin>>s>>t>>ox>>oy>>r;
		if(r==1) {
			if(s==t) cout<<"1\n";
			else if(ox&&oy) cout<<dis(s,t)<<"\n";
			else cout<<(ox||oy?1:0)<<"\n";
			continue;
		}
		vector <int> X{s},Y{t},P;
		if(ox==0&&oy==1) {
			int w=LCA(s,t);
			if(qry(s,t,r)) cout<<dis(s,t)<<"\n";
			else if(qry(s,w,r)) {
				int x=t;
				while(top[x]!=top[w]&&!qry(s,fa[top[x]],r)) x=fa[top[x]];
				int up=max(dep[w],dep[top[x]]);
				for(int k=1<<17;k;k>>=1) if(dep[x]-k>=up&&!qry(s,rk[dfn[x]-k],r)) x=rk[dfn[x]-k];
				cout<<dep[s]+dep[x]-2*dep[w]<<"\n";
			} else {
				int x=s;
				while(top[x]!=top[w]&&qry(s,fa[top[x]],r)) x=fa[top[x]];
				int up=max(dep[w],dep[top[x]]);
				for(int k=1<<17;k;k>>=1) if(dep[x]-k>=up&&qry(s,rk[dfn[x]-k],r)) x=rk[dfn[x]-k];
				cout<<dep[s]-dep[x]+1<<"\n";
			}
		} else {
			if(ox||oy) {
				for(int x=s,y=t;;x=fa[x]) {
					if(dep[x]<dep[y]) swap(x,y);
					P.push_back(x); if(x==y) break;
				}
				if(ox) X=P;
				if(oy) Y=P;
			}
			int z=0;
			for(int x:X) for(int y:Y) z+=qry(x,y,r);
			cout<<z<<"\n";
		}
	}
	return 0;
}
