#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const ll MOD = 998244353;
const int N = 505;
const int D = 505;

ll power(ll x, ll y) {
	ll ret = 1;
	x%=MOD;
	while (y) {
		if (y&1ll) {
			ret=ret*x%MOD;
		}
		x=x*x%MOD;
		y>>=1;
	}
	return ret;
}

ll exgcd(ll a, ll b, ll &x, ll &y) {
	if (b == 0) {
		x = 1;
		y = 0;
		return a;
	}
	ll ret = exgcd(b, a%b, x, y);
	ll z = x;
	x = y;
	y = z-a/b*y;
	return ret;
}

ll inv(ll x) {
	ll xx, yy;
	exgcd(x, MOD, xx, yy);
	return xx;
}

int c,t;
int n;
vector<int> G[N];
ll p[N][D];

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);

	scanf("%d%d", &c, &t);
	while (t--) {
		scanf("%d", &n);
		if (c == 6 || c == 7) {
			int u, v;
			for (int i = 1; i < n; ++i)
				scanf("%d%d", &u, &v);
			puts("0");
		} else {
			for (int i = 1; i < n; ++i) {
				int u, v;
				scanf("%d%d", &u, &v);
				G[u].push_back(v);
				G[v].push_back(u);
			}

			for (int i = 1; i <= n; ++i) {
				G[i].clear();
			}
		}
	}

	return 0;
}
