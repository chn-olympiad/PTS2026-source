#include<bits/stdc++.h>
using namespace std;

#define int long long
#define siz(x) ((int)(x).size())
#define me(x,v) memset(x,v,sizeof(x))
#define L(i,l,r) for(int i=(l);i<=(r);i++)
#define R(i,r,l) for(int i=(r);i>=(l);i--)
#define p(a,b) pair<a,b>
#define ve(x) vector<x>
#define wr(...) printf(__VA_ARGS__)
#ifdef DGR
#define dwr(...) printf(__VA_ARGS__)
#else
#define dwr
#endif

using sint = signed;
using ll = long long;

char gc() {
	return getchar();
}
int rd() {
	int ret=0,sgn=0,c=gc();
	while(c<'0'||c>'9') {
		sgn|=(c=='-');
		c=gc();
	}
	while(c>='0'&&c<='9') {
		ret=ret*10+c-'0';
		c=gc();
	}
	return sgn?-ret:ret;
}

constexpr int mod = 998244353;

struct modint {
	int v;
	modint() {
		v=0;
	}
	modint(int x) {
		v=(x%mod+mod)%mod;
	}
	modint& operator+=(modint b) {
		v+=b.v;
		if(v>=mod) {
			v-=mod;
		}
		return *this;
	}
	modint& operator-=(modint b) {
		v-=b.v;
		if(v<0) {
			v+=mod;
		}
		return *this;
	}
	modint& operator*=(modint b) {
		v=v*b.v%mod;
		return *this;
	}
	modint operator+(modint b ) const {
		modint a=*this;
		a+=b;
		return a;
	}
	modint operator-(modint b ) const {
		modint a=*this;
		a-=b;
		return a;
	}
	modint operator*(modint b ) const {
		modint a=*this;
		a*=b;
		return a;
	}
	modint qpow(int b) const {
		modint ret(1),a=*this;
		for(; b; b>>=1,a=a*a) {
			if(b&1) {
				ret*=a;
			}
		}
		return ret;
	}
};
using mint =modint;

constexpr int N=5e3+7;

mint fc[N],fcv[N];

ve(int) g[N];
int n,fa[N];
int dfn[N],tim;
bool leaf[N];

mint le[N];
void dfs(int u) {
	dfn[++tim]=u;
	mint s1(0),s2(0);
	leaf[u]=1;
	for(int v:g[u]) {
		if(v==fa[u]) {
			continue;
		}
		leaf[u]=0;
		fa[v]=u;
		dfs(v);
		s1+=le[v],s2+=le[v]*le[v];
	}
	if(leaf[u]) {
		le[u]=mint(1);
	} else {
		le[u]=s2*(s1.qpow(mod-2));
	}
}

mint ans[N];

mint fle[N];
int fl[N],chs[N];
void enm(int i,mint p) {
	if(i==0) {
//		dwr("collect ans\n");
		L(x,1,n) {
			int u=x;
			int sum=0;
			while(fa[u]) {
				if(chs[fa[u]]!=u) {
					sum++;
				}
				u=fa[u];
			}
			ans[x]+=p*mint(sum);
			fle[x]+=p*mint(fl[x]);
//			dwr("%lld\n",fl[x]);
		}
		return;
	}
	int u=dfn[i];
//	dwr("enm %lld %lld\n",u,p.v);
	if(leaf[u]) {
		fl[u]=1,chs[u]=0;
		enm(i-1,p);
		return;
	}
	mint sum(0);
	for(int v:g[u]) {
		if(v==fa[u]) {
			continue;
		}
		sum+=fl[v];
	}
	sum=sum.qpow(mod-2);
//	dwr("sum %lld\n",sum.v);
	for(int v:g[u]) {
		if(v==fa[u]) {
			continue;
		}
		fl[u]=fl[v]+1,chs[u]=v;
		enm(i-1,p*mint(fl[v])*sum);
	}
}

void task() {
	tim=0;

	n=rd();
	L(i,0,n) {
		g[i].clear();
		fa[i]=0;
		ans[i]=fle[i]=mint(0);
	}
	L(i,2,n) {
		int u=rd(),v=rd();
		g[u].push_back(v);
		g[v].push_back(u);
	}
	
	if(n>20){
		wr("0\n");
		return;
	} 

	dfs(1);

	enm(n,mint(1));

//	L(i,1,n) {
//		dwr("%lld %lld\n",le[i].v,fle[i].v);
//	}

	mint out(0);
	L(u,1,n) {
		out+=ans[u];
	}
	wr("%lld\n",out.v);
}

sint main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);

	fc[0]=1;
	L(i,1,N-1) {
		fc[i]=fc[i-1]*mint(i);
	}
	fcv[N-1]=fc[N-1].qpow(mod-2);
	R(i,N-2,0) {
		fcv[i]=fcv[i+1]*mint(i+1);
	}
//	L(i,1,10){
//		dwr("%lld %lld\n",fc[i].v,fcv[i].v);
//	}

	rd();
	int t=rd();
	while(t--) {
		task();
	}
//	L(i,0,N-1){
//		dwr("%lld %lld %lld\n",fc[i].v,fcv[i].v,(fc[i]*fcv[i]).v);
//	}
}
