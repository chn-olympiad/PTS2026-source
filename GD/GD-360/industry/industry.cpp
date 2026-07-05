#include<bits/stdc++.h>
#define vi vector<int>
#define pb push_back
#define pii pair<int,int>
#define fir first
#define sec second
#define vpii vector<pii>
#define mst(a,x) memset(a,x,sizeof a)
using namespace std;
const int N=1e5+10,INF=0x3f3f3f3f;
int C;
int n,m,id,hd[N],d[N];
struct EDGE {int to,ne;} e[N*2];
void add(int u,int v) {e[++id]={v,hd[u]},hd[u]=id,d[u]++;}
namespace sol1 {
	int rt;
	int gt(int x,int y) {
		if(x==rt) {
			if(y!=rt) return 2;
			return 1;
		}
		if(x==y) return 1;
		if(y==rt) return 2;
		return 3;
	}
	void sol() {
		for(int i=1;i<=n;i++) if(d[i]==n-1) {
			rt=i; break;
		}
		for(int s,t,x,y,r;m--;) {
			scanf("%d%d%d%d%d",&s,&t,&x,&y,&r);
			vi X,Y;
			if(!x) X.pb(s);
			else {
				X.pb(s);
				if(s!=t) {
					if(s!=rt) X.pb(rt);
					if(t!=rt) X.pb(t);
				}
			}
			if(!y) Y.pb(t);
			else {
				Y.pb(t);
				if(s!=t) {
					if(t!=rt) Y.pb(rt);
					if(s!=rt) Y.pb(s);
				}
			}
			int as=0;
			for(int a:X) for(int b:Y) if(gt(a,b)<=r) as++;
			printf("%d\n",as);
		}
	}
}
namespace sol2 {
	int d[N],ac[N][20];
	void dfs(int u,int fa) {
		d[u]=d[fa]+1,ac[u][0]=fa;
		for(int i=1;i<20;i++) ac[u][i]=ac[ac[u][i-1]][i-1];
		for(int i=hd[u],v;i;i=e[i].ne) if((v=e[i].to)!=fa) dfs(v,u); 
	}
	int lca(int u,int v) {
		if(d[u]<d[v]) swap(u,v);
		for(int i=19;~i;i--) if(d[ac[u][i]]>=d[v]) u=ac[u][i];
		if(u==v) return u;
		for(int i=19;~i;i--) if(ac[u][i]!=ac[v][i]) u=ac[u][i],v=ac[v][i];
		return ac[u][0]; 
	}
	void sol() {
		dfs(1,0);
		for(int s,t,x,y,r;m--;) {
			scanf("%d%d%d%d%d",&s,&t,&x,&y,&r);
			if(!x&&!y) printf("%d\n",s==t);
			else if(x+y==1) printf("%d\n",1);
			else printf("%d\n",d[s]+d[t]-d[lca(s,t)]*2+1);
		}
	}
}
namespace sol3 {
	const int N=2010;
	int rt,fg,rk[N][N],f[N][N],sq[N];
	vpii vc;
	vi sn[N];
	int cmp(int u,int v,int d=0) {
//		for(int i=1;i<=n;i++) cerr<<sq[i]<<" "; cerr<<"\n";
//		if(fg) cerr<<u<<" "<<v<<" "<<d<<"\n";
		if(f[u][v]>=0) return f[u][v];
		if(f[v][u]>=0) return 2-f[v][u];
		vc.pb({u,v});
		for(int i=0;i<min(sn[u].size(),sn[v].size());i++) {
			int o=cmp(sn[u][i],sn[v][i],d+1);
			if(!o) return f[u][v]=0;
			if(o==2) return f[u][v]=2;
		}
		if(sn[u].size()>sn[v].size()) return f[u][v]=2;
		if(sn[u].size()<sn[v].size()) return f[u][v]=0;
		return f[u][v]=1;
	}
	int cp(int u,int v) {
		return cmp(u,v)>1;
	}
	void dfs(int u,int fa) {
		for(int i=hd[u],v;i;i=e[i].ne) if((v=e[i].to)!=fa) dfs(v,u),sn[u].pb(v);
		sort(sn[u].begin(),sn[u].end(),cp);
	}
	mt19937_64 rnd(time(0));
	void sol() {
		mst(f,-1);
		for(rt=1;rt<=n;rt++) {
			for(pii p:vc) f[p.fir][p.sec]=-1;
			for(int i=1;i<=n;i++) sn[i].clear();
			vc.clear();
			dfs(rt,0);
//			assert(0);
//			cerr<<rt<<" "<<"qwq\n";
			for(int i=1;i<=n;i++) sq[i]=i;
//			shuffle(sq+1,sq+1+n,rnd);
//			fg=1;
			sort(sq+1,sq+1+n,cp);
//			assert(0);
			int ps=0;
			for(int i=1;i<=n;i++) {
				if(i==1||cmp(sq[i],sq[i-1])!=1) ps=i;
				rk[rt][sq[i]]=ps;
			}
		}
		for(int s,t,x,y,r;m--;) {
			scanf("%d%d%d%d%d",&s,&t,&x,&y,&r);
			printf("%d\n",rk[s][t]<=r);
		}
	}
}
void qwq() {
	scanf("%d",&n);
	for(int i=1,u,v;i<n;i++) scanf("%d%d",&u,&v),add(u,v),add(v,u);
	scanf("%d",&m);
	if(C==1) return sol1::sol();
	if(C==2) return sol2::sol();
	if(5<=C&&C<=8) return sol3::sol();
}
int main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int t=1;
	scanf("%d",&C);
	while(t--) qwq();
}
/*
5
6
4 2
6 3
3 4
5 1
1 3
23
3 3 0 1 4
2 1 1 1 4
1 5 0 0 6
1 1 1 0 3
3 3 1 1 2
3 3 1 0 6
2 1 0 0 5
6 3 1 0 3
5 6 1 1 1
3 5 0 0 4
6 6 0 0 4
1 1 1 0 1
3 2 1 0 1
5 5 1 1 4
2 4 0 1 5
6 2 0 0 4
6 4 0 0 5
5 1 1 1 3
6 1 1 1 1
6 3 1 0 2
5 6 1 0 6
3 1 0 0 4
1 2 0 1 6
*/
