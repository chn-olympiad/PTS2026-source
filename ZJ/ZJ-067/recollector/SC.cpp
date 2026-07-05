//#define zjh "recollector"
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
constexpr int N(5e3+10);

struct Ecat {
#define DE(...) E(#__VA_ARGS__,__VA_ARGS__)
	template<class T>void operator ()(const char *fmt,T a) { cerr<<fmt<<':'<<a<<".\n"; }

	template<class T,class...Types>void operator ()(const char *fmt,T a,Types...args) {
		while(*fmt^',')cerr<<*fmt++;
		return cerr<<':'<<a<<", ",(*this)(++fmt,args...);
	}
} E;

namespace Modular {
#define Mod 998'244'353
	int fac[N],ifac[N],inv[N];

	int add(int a,int b) { return a+b>=Mod?a+b-Mod:a+b; }
	int sub(int a,int b) { return a-b<0?a-b+Mod:a-b; }
	int mul(int a,int b) { return (ll)a*b%Mod; }
	int &toadd(int &a,int b) { return a=add(a,b); }
	int &tosub(int &a,int b) { return a=sub(a,b); }
	int &tomul(int &a,int b) { return a=mul(a,b); }

	int Pow(int a,int b=Mod-2) {
		int res(1);
		for(a%=Mod; b; b>>=1,tomul(a,a))if(b&1)tomul(res,a);
		return res;
	}

	void Init(const int n=N-5) {
		fac[0]=1;
		FOR(i,1,n)fac[i]=mul(fac[i-1],i);
		ifac[n]=Pow(fac[n]);
		DOR(i,n,1)ifac[i-1]=mul(ifac[i],i);
		FOR(i,1,n)inv[i]=mul(fac[i-1],ifac[i]);
	}
} using namespace Modular;

int ID,Cas,n,ans;
int fa[N],siz[N],dep[N];
vector<int> g[N];

void DFS(int u) {
	siz[u]=1,dep[u]=dep[fa[u]]+1;
	for(int v:g[u])if(v^fa[u])fa[v]=u,DFS(v),siz[u]+=siz[v];
}

namespace Sub1 {
	constexpr int N(20+10);

	bool Check() { return n<=20; }

	int son[N],f[N];

	void DP(int u) {
		for(int v:g[u])if(v^fa[u])DP(v);
		f[u]=f[son[u]]+1;
	}

	void solve() {
		f[0]=0,DP(1);

		int res(1);
		FOR(u,1,n)if(son[u]) {
			int sum(0);
			for(int v:g[u])if(v^fa[u])toadd(sum,f[v]);
			tomul(res,mul(f[son[u]],Pow(sum)));
		}

		FOR(u,1,n)for(int v:g[u])if(v!=fa[u]&&v!=son[u])toadd(ans,mul(res,siz[v]));
	}

	void dfs(int u) {
		if(u>n)return solve();
		if(g[u].size()-(u!=1)<=0)return dfs(u+1);
		for(int v:g[u])if(v^fa[u])son[u]=v,dfs(u+1),son[u]=0;
	}

	int Main() {
		dfs(1);

		printf("%d\n",ans);
		return 0;
	}
}

namespace SubA {
	bool Check() {
		FOR(i,1,n)if((int)g[i].size()-(i>1)>1)return false;
		return true;
	}

	int Main() {
		puts("0");
		return 0;
	}
}

int len[N],F[N];
int f[N][N];

namespace Sub2_B {
	bool Check() {
		if(n<=500)return true;
		FOR(i,1,n)if(dep[i]>100)return false;
		return true;
	}

	void DP(int u) {
		len[u]=1;
		for(int v:g[u])if(v^fa[u])DP(v),tomax(len[u],len[v]+1);

		if(len[u]==1) {
			f[u][0]=0,f[u][1]=1;
			return;
		}

		FOR(i,0,len[u])f[u][i]=0;

		for(int v:g[u])if(v^fa[u]) {
			int siz(0);
			static int h[N];
			h[0]=1;

			for(int v0:g[u])if(v0!=fa[u]&&v0!=v) {
				static int _h[N];
				FOR(i,0,siz+len[v0])_h[i]=0;
				FOR(i,0,siz)FOR(j,1,len[v0])toadd(_h[i+j],mul(h[i],f[v0][j]));
				FOR(i,0,siz+len[v0])h[i]=_h[i];
				siz+=len[v0];
			}

			F[v]=0;
			FOR(i,1,len[v])FOR(j,0,siz) {
				int val(mul(f[v][i],mul(mul(i,inv[i+j]),h[j])));
				toadd(f[u][i+1],val),toadd(F[v],val);
			}
		}

		for(int v:g[u])if(v^fa[u])toadd(ans,mul(sub(1,F[v]),siz[v]));
	}

	int Main() {
		DP(1),printf("%d\n",ans);
		return 0;
	}
}

namespace Sub {
	void DP(int u) {
		len[u]=1;
		for(int v:g[u])if(v^fa[u])DP(v),tomax(len[u],len[v]+1);

		if(len[u]==1) {
			f[u][0]=0,f[u][1]=1;
			return;
		}

		FOR(i,0,len[u])f[u][i]=0;

		int Siz(0);
		static int h[N];
		h[0]=1;
		for(int v:g[u])if(v!=fa[u]) {
			static int _h[N];
			FOR(i,0,Siz+len[v])_h[i]=0;
			FOR(i,0,Siz)FOR(j,1,len[v])toadd(_h[i+j],mul(h[i],f[v][j]));
			FOR(i,0,Siz+len[v])h[i]=_h[i];
			Siz+=len[v];
		}

//		DE(u);
//		FOR(i,0,Siz)cerr<<h[i]<<' ';
//		cerr<<endl;

		for(int v:g[u])if(v^fa[u]) {
			static int _h[N];
			FOR(i,0,Siz-len[v])_h[i]=0;

			int j0(1);
			FOR(j,1,len[v])if(f[v][j]) {
				j0=j;
				break;
			}
			int val(Pow(f[v][j0]));
			FOR(i,0,Siz-len[v]) {
				_h[i]=h[i+j0];
				DOR(k,i-1,max(1,i+j0-len[v]))tosub(_h[i],mul(_h[k],f[v][i+j0-k]));
				tomul(_h[i],val);
			}

//			DE(v,j0,f[v][j0]);
//			FOR(i,0,Siz-len[v])cerr<<_h[i]<<' ';
//			cerr<<endl;

			F[v]=0;
			FOR(i,1,len[v])FOR(j,0,Siz-len[v]) {
				int val(mul(f[v][i],mul(mul(i,inv[i+j]),_h[j])));
				toadd(f[u][i+1],val),toadd(F[v],val);
			}
		}

		for(int v:g[u])if(v^fa[u])toadd(ans,mul(sub(1,F[v]),siz[v]));
	}

	int Main() {
		DP(1),printf("%d\n",ans);
		return 0;
	}
}

int Main() {
	scanf("%d",&n);
	FOR(i,2,n) {
		int u,v;
		scanf("%d%d",&u,&v),g[u].push_back(v),g[v].push_back(u);
	}
	DFS(1);

//	if(Sub1::Check())return Sub1::Main();
//	if(SubA::Check())return SubA::Main();
//	if(Sub2_B::Check())return Sub2_B::Main();
	return Sub::Main();
}

signed main() {
//	freopen("recollector1.in","r",stdin);
#ifdef zjh
	freopen(zjh ".in","r",stdin),freopen(zjh ".out","w",stdout);
#endif // zjh
	int B(clock());

	scanf("%d%d",&ID,&Cas),Init();
	while(Cas--) {
		Main();

		ans=0;
		FOR(i,1,n)g[i].clear();
	}

	int E(clock());
	cerr<<"TIME:"<<fabs(B-E)/1000<<endl;
    return 0;
}