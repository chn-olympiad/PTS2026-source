#include <bits/stdc++.h>

using namespace std;

#define x first
#define y second
#define mp make_pair
#define pb emplace_back
#define upb upper_bound
#define lowb lower_bound
#define gmx(a,b) (a=max(a,b))
#define gmn(a,b) (a=min(a,b))
#define siz(x) ((int)x.size())
#define all(x) x.begin(),x.end()
#define fil(a,x) memset(a,x,sizeof(a))
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define per(i,a,b) for(int i=(a);i>=(b);i--)

/*
有一种方法是，我们先求出所有 2n 个子树
然后从 1 开始，如今获得所有向 1 的子树，然后要换根
u->v 的时候，只有 u,v 发生了变化
因此单次求解就可以完成, x=0 的所有点都获得了
11*4=44
4*14=56
晚了啊
然后另一边是重链剖分时，不知道怎么做
可以做，但是晚了，那没事，还来得及
只能做 B 性质 44，不是 b 性质 dag 之和报了
*/

typedef long long LL;
typedef unsigned long long ull;
typedef pair<int,int> PII;
typedef vector<int> VI;
typedef set<int>::iterator iter;
const int N=3e5+10;

int n,sid,Q;
VI G[N];

namespace sub1 {
	int R;
	int f(int x,int y) {
		if(x==y) return 1;
		if(y==R) return 2;
		if(x==R) return 2;
		return 3;
	}
	VI get(int x,int y) {
		if(x==y) return VI{x};
		if(x==R || y==R) return VI{x,y};
		return VI{x,y,R};
	}
	void solve() {
		R=1;
		rep(i,2,n) if(siz(G[i])>siz(G[R])) R=i;
		cin>>Q;
		while(Q--) {
			int s,t,ox,oy,r,res=0;
			cin>>s>>t>>ox>>oy>>r;
			VI X,Y;
			if(!ox) X.pb(s);
			else X=get(s,t);
			if(!oy) Y.pb(t);
			else Y=get(s,t);
			for(int x:X) for(int y:Y) res+=(f(x,y)<=r);
			cout<<res<<"\n";
		}
	}
}

VI f[N],D[N];
int out[N],rk[N],all;
int tot,idf[N],idg[N],idr[N],fa[N]; // 两个方向，一个是 fa->u sub(u), 一个是 u->fa sub(fa)
void adde(int u,int v) {out[u]++,f[u].pb(v),D[v].pb(u);}
void dfs(int u,int pa) {
	fa[u]=pa,idr[u]=++tot,idf[u]=++tot,idg[u]=++tot;
	for(int v:G[u]) if(v!=pa) dfs(v,u);
	for(int v:G[u]) if(v!=pa) adde(idf[u],idf[v]);
	for(int v:G[u]) if(v!=pa) {
		for(int x:G[u]) if(x!=v) 
			adde(idg[v],(x==pa?idg[u]:idf[x]));
	}
	for(int v:G[u]) adde(idr[u],(v==pa)?idg[u]:idf[v]);
}

struct Node {VI s; int id;};
bool operator==(Node &a,Node &b) {return a.s==b.s;}
bool cmp1(Node &a,Node &b) {return a.s==b.s?a.id<b.id:a.s<b.s;}
int ans[N],range[N];
vector<PII> q[N];
struct BIT {
	int tr[N];
	void add(int x,int v) {for(;x<=all;x+=(x&-x)) tr[x]+=v;}
	int qry(int x) {int res=0; for(;x;x-=(x&-x)) res+=tr[x]; return res;}
}T;
int id[N];
void mdf(int x,int v) {T.add(rk[x],v);}
void dfs2(int u,int pa) {
	for(PII t:q[u]) ans[t.y]=n-T.qry(rk[id[t.x]])+1<=range[t.y];
	for(int v:G[u]) if(v!=pa) {
		mdf(id[u],-1),mdf(id[v],-1);
		id[u]=idg[v],id[v]=idr[v];
		mdf(id[u],1),mdf(id[v],1);
		dfs2(v,u);
		mdf(id[u],-1),mdf(id[v],-1);
		id[u]=idr[u],id[v]=idf[v];
		mdf(id[u],1),mdf(id[v],1);
	}
}

int main()
{
	ios::sync_with_stdio(0),cin.tie(0);
//	freopen("industry13.in","r",stdin);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>sid>>n;
	for(int i=1,u,v;i<n;i++) cin>>u>>v,G[u].pb(v),G[v].pb(u);
	if(sid==1) return sub1::solve(),0;
	dfs(1,0);
	VI cur; all=0;
	rep(i,1,tot) if(!out[i]) cur.pb(i);
	while(siz(cur)) {
		vector<Node> p; p.resize(siz(cur));
		for(int i=0;i<siz(cur);i++) {
			p[i].id=cur[i];
			for(int v:f[cur[i]]) p[i].s.pb(rk[v]);
			sort(all(p[i].s)),reverse(all(p[i].s));
		}
		sort(all(p),cmp1);
		for(int i=0;i<siz(cur);i++) {
			if(!i || !(p[i]==p[i-1])) ++all;
			rk[p[i].id]=all;
		}
		VI tmp;
		for(int u:cur) for(int v:D[u]) if(!(--out[v])) tmp.pb(v);
		cur.swap(tmp);
	}

	cin>>Q;
	rep(o,1,Q) {
		int s,t,ox,oy;
		cin>>s>>t>>ox>>oy>>range[o];
		q[s].pb(mp(t,o));
	}
	rep(i,1,n) id[i]=(i==1?idr[i]:idf[i]);
	rep(i,1,n) mdf(id[i],1);
	dfs2(1,0);
	rep(i,1,Q) cout<<ans[i]<<"\n";
	
	cerr<<clock()*1.0/CLOCKS_PER_SEC<<"s\n";
	return 0;
}
