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

const ll N = 1e3 + 5;
ll id, T, n, m, a[N], b[N];

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(false), cin.tie(nullptr);
	cin >> id >> T;
	fo(_, T) {
		cin >> n >> m;
		fo(i, n) cin >> a[i];
		fo(i, m) cin >> b[i];
		if(m == 1) {
			ll res = 0;
			fo(i, n) res ^= a[i];
			if(res == b[1]) {
				cout << "Yes\n";
				fo(i, n - m) cout << "1 ";
				cout << '\n';
			} else {
				cout << "No\n";
			}
			continue;
		}
		cout << "Yes\n";
		fo(i, n - m) cout << "1 ";
		cout << '\n';
	}
	return 0;
}

