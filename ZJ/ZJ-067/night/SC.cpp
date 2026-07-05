//#define zjh "night"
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
constexpr int N(250+10);

struct Ecat {
#define DE(...) E(#__VA_ARGS__,__VA_ARGS__)
	template<class T>void operator ()(const char *fmt,T a) { cerr<<fmt<<':'<<a<<".\n"; }

	template<class T,class...Types>void operator ()(const char *fmt,T a,Types...args) {
		while(*fmt^',')cerr<<*fmt++;
		return cerr<<':'<<a<<", ",(*this)(++fmt,args...);
	}
} E;

int ID,Cas,n,m;
int a[N],b[N];

namespace Sub1 {
	bool Ans;
	int ans[N];

	bool Check() {
		if(1<=ID&&ID<=2)return true;
		return n<=16&&m<=16;
	}

	int h,t;
	int dq[N];

	void dfs(int u) {
		if(u>n-m) {
			FOR(i,1,m)if(dq[h+i-1]!=b[i])return;
			Ans=true;
			return;
		}
		int a(0),b(0);

		ans[u]=1;
		a=dq[h++],b=dq[h++],dq[++t]=a^b;
		dfs(u+1);
		--t,dq[--h]=b,dq[--h]=a;

		if(Ans)return;

		ans[u]=2;
		a=dq[t--],b=dq[t--],dq[--h]=a^b;
		dfs(u+1);
		++h,dq[++t]=b,dq[++t]=a;
	}

	int Main() {
		Ans=false;

		h=n+1,t=n<<1;
		FOR(i,1,n)dq[n+i]=a[i];
		dfs(1);

		if(!Ans)return puts("No"),0;
		puts("Yes");
		FOR(i,1,n-m)printf("%d ",ans[i]);
		puts("");
		return 0;
	}
}

namespace Sub2 {
	bool Check() { return m==1; }

	int Main() {
		FOR(i,1,n)b[1]^=a[i];
		if(b[1])return puts("No"),0;
		puts("Yes");
		FOR(i,1,n-1)printf("1 ");
		puts("");
		return 0;
	}
}

int Main() {
	scanf("%d%d",&n,&m);
	FOR(i,1,n)scanf("%d",&a[i]);
	FOR(i,1,m)scanf("%d",&b[i]);

	if(Sub2::Check())return Sub2::Main();
	if(Sub1::Check())return Sub1::Main();
	return 0;
}

signed main() {
//	freopen("night0.in","r",stdin);
#ifdef zjh
	freopen(zjh ".in","r",stdin),freopen(zjh ".out","w",stdout);
#endif // zjh
	scanf("%d%d",&ID,&Cas);
	while(Cas--)Main();
    return 0;
}