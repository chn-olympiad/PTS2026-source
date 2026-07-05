//#define zjh ""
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

namespace Random {
	mt19937_64 rng(random_device {}());

	ll rnd(ll l,ll r) {
		ll len(r-l+1);
		return (((ll)rng()*rng()*rng()+rng()*rng()+rng())%len+len)%len+l;
	}
} using namespace Random;

signed main() {
#ifdef zjh
	freopen(zjh ".in","r",stdin),freopen(zjh ".out","w",stdout);
#endif // zjh

    return 0;
}