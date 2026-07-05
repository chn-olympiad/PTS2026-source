//#define zjh "industry"
#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
#define ll long long
#define RCL(a,b,c,d) memset(a,b,sizeof(c)*(d))
#define tomin(a,...) ((a)=min({(a),__VA_ARGS__}))
#define tomax(a,...) ((a)=max({(a),__VA_ARGS__}))
#define FOR(i,a,b) for(int i(a); i<=(int)(b); ++i)
#define DOR(i,a,b) for(int i(a); i>=(int)(b); --i)
#define EDGE(g,i,x,y) for(int i(g.h[x]),y(g[i].v); ~i; y=g[i=g[i].nxt].v)
using namespace std;
constexpr int N(1e5+10);

struct Ecat {
#define DE(...) E(#__VA_ARGS__,__VA_ARGS__)
	template<class T>void operator ()(const char *fmt,T a) { cerr<<fmt<<':'<<a<<endl; }

	template<class T,class...Types>void operator ()(const char *fmt,T a,Types...args) {
		while(*fmt^',')cerr<<*fmt++;
		return cerr<<':'<<a<<", ",(*this)(++fmt,args...);
	}
} E;

int ID,n,Q;
vector<int> g[N];

namespace Sub1 {
	bool Check() {
		if(ID==1)return true;
		return (int)g[1].size()==n-1||(int)g[g[1].front()].size()==n-1;
	}

	int rt,ano;

	bool cal(int x,int y,int lim) {
		if(x==y)return 1<=lim;
		if(x==rt)return 2<=lim;
		return (y==rt?2:3)<=lim;
	}

	int Main() {
		rt=((int)g[1].size()==n-1?1:g[1].front());
		ano=(rt==1?g[1].front():1);

		while(Q--) {
			int s,t,ox,oy,lim;
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&lim);

			vector<int> S,T;
			auto calc=[&](int s,int t,int o,vector<int> &S) {
				if(!o||s==t) {
					S.push_back(s);
					return;
				}
				S.push_back(s),S.push_back(t);
				if(s!=rt&&t!=rt)S.push_back(rt);
			};
			calc(s,t,ox,S),calc(t,s,oy,T);

			int ans(0);
			for(int x:S)for(int y:T)ans+=cal(x,y,lim);

			printf("%d\n",ans);
		}
		return 0;
	}
}

struct Query {
	int s,t,ox,oy,lim;

	void Input() { scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&lim); }
} Que[N];

int fa[N],dep[N];

void DFS(int u) {
	dep[u]=dep[fa[u]]+1;
	for(int v:g[u])if(v^fa[u])fa[v]=u,DFS(v);
}

int _lca(int u,int v) {
	if(dep[v]>dep[u])swap(u,v);
	while(dep[u]>dep[v])u=fa[u];
	while(u^v)u=fa[u],v=fa[v];
	return u;
}

int _dis(int u,int v) { return dep[u]+dep[v]-2*dep[_lca(u,v)]; }

namespace Sub2 {
	bool Check() {
		if(ID==2)return true;
		FOR(i,1,Q)if(Que[i].lim!=1)return false;
		return true;
	}

	int Main() {
		FOR(i,1,Q) {
			int s(Que[i].s),t(Que[i].t),ox(Que[i].ox),oy(Que[i].oy);

			if(!ox&&!oy)puts(s==t?"1":"0");
			else if(!ox||!oy)puts("1");
			else printf("%d\n",_dis(s,t)+1);
		}
		return 0;
	}
}

namespace Sub3 {
	bool Check() {
		if(3<=ID&&ID<=4)return true;
		if(ID)return false;
		FOR(i,1,Q)if(Que[i].ox!=0)return false;
		FOR(i,1,Q)if(Que[i].oy!=0)return false;
		FOR(i,1,Q)if(Que[i].lim!=2)return false;
		return true;
	}

	int Main() {
		FOR(i,1,Q) {
			int s(Que[i].s),t(Que[i].t);
			if(_dis(s,t)!=1) {
				puts("0");
				continue;
			}
			puts("1");
		}
		return 0;
	}
}

signed main() {
//	freopen("industry9.in","r",stdin);
#ifdef zjh
	freopen(zjh ".in","r",stdin),freopen(zjh ".out","w",stdout);
#endif // zjh
	scanf("%d%d",&ID,&n);
	FOR(i,2,n) {
		int u,v;
		scanf("%d%d",&u,&v),g[u].push_back(v),g[v].push_back(u);
	}
	scanf("%d",&Q);

	if(Sub1::Check())return Sub1::Main();

	DFS(1);
	FOR(i,1,Q)Que[i].Input();

	if(Sub2::Check())return Sub2::Main();
	if(Sub3::Check())return Sub3::Main();
	return 0;
}