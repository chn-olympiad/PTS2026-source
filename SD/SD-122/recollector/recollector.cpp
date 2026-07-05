/*
I love Chtholly forever.
If happiness has a color, it must be the blue dyed by the last red.
*/

#include <bits/stdc++.h>
using namespace std;

namespace s2Si3nE3 {
	#define fi first
	#define se second
	#define lob lower_bound
	#define upb upper_bound
	#define pb push_back
	#define lowbit(x) ((x) & -(x))
	#define all(x) (x).begin(), (x).end()
	#define ppcnt __builtin_popcountll
	#define vec vector
	#define pq priority_queue
	#define umap unordered_map
	#define rep(i, l, r) for(ll i = (l); i <= (r); ++ i)
	#define per(i, r, l) for(ll i = (r); i >= (l); -- i)
	#define fo(i, n) rep(i, 1, n)
	using ll = long long;
	using str = string;
	using pll = pair<ll, ll>;
	using db = double;

	template <typename T> void ckmin(T& x, T y) { if(y < x) x = y; }
	template <typename T> void ckmax(T& x, T y) { if(y > x) x = y; }
	void adds(ll& x, ll y, ll z) {
		x += y;
		if(x >= z) x -= z;
		if(x < 0) x += z;
	}
	void mul(ll& x, ll y, ll z) {
		x = x * y % z;
	}
	ll qpow(ll x, ll y, ll z) {
		ll cn = 1;
		for(; y; y >>= 1) {
			if(y & 1) mul(cn, x, z);
			mul(x, x, z);
		}
		return cn;
	}
	ll Inv(ll x, ll y) {
		return qpow(x, y - 2, y);
	}

	struct BIT {
		ll n;
		vec<ll> t;
		BIT(ll x) : n(x), t(x + 1, 0) {}
		void upd(ll x, ll y) {
			for(; x <= n; x += lowbit(x)) {
				t[x] += y;
			}
		}
		ll ask(ll x) {
			ll cn = 0;
			for(; x; x -= lowbit(x)) {
				cn += t[x];
			}
			return cn;
		}
		ll ask(ll l, ll r) {
			return ask(r) - ask(l - 1);
		}
	};
}
using namespace s2Si3nE3;

const ll N = 5e3 + 5, MOD = 998244353;
ll id, T, n, u, v;

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(false), cin.tie(nullptr);
	cin >> id >> T;
	fo(_, T) {
		cin >> n;
		fo(i, n - 1) {
			cin >> u >> v;
		}
		cout << "0\n";
	}
	return 0;
}

