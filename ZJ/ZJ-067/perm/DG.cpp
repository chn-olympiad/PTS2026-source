//#define zjh "perm3"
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
constexpr int N(1000);

namespace Random {
	mt19937_64 rng(random_device {}());

	ll rnd(ll l,ll r) {
		ll len(r-l+1);
		return (((ll)rng()*rng()*rng()+rng()*rng()+rng())%len+len)%len+l;
	}
} using namespace Random;

int n;

namespace Sub3 {
	int a[N+10];

	int MAIN() {
		n=rnd(2,N);
		cout<<n<<endl;
		cout<<0<<' ';
		FOR(i,1,n-1)a[i]=i;
		shuffle(a+1,a+n,rng);
		FOR(i,1,n-1)cout<<a[i]<<' ';
		cout<<endl;
		return 0;
	}

	int Main() {
		cout<<9<<' '<<2<<endl;
		MAIN();
		MAIN();
		return 0;
	}
}

namespace Sub {
	int a[N+10];

	int MAIN() {
		n=rnd(2,N);
		cout<<n<<endl;
		FOR(i,0,n-1)a[i]=i;
		shuffle(a,a+n,rng);
		FOR(i,0,n-1)cout<<a[i]<<' ';
		cout<<endl;
		return 0;
	}

	int Main() {
		cout<<114514<<' '<<2<<endl;
		MAIN();
		MAIN();
		return 0;
	}
}

signed main() {
#ifdef zjh
	freopen(zjh ".in","w",stdout);
#endif // zjh
	return Sub::Main();
}