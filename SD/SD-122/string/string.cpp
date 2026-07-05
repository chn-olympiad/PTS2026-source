/*
I love Chtholly forever.
If happiness has a color, it must be the blue dyed by the last red.
==
0 3
1 1
1
1 1
0

0 1
3 9
101

4 17
1100
4 20
1100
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

const ll INF = 0x3f3f3f3f3f3f3f3f, K = 3e3 + 5;
ll id, T, n, k, ans = INF, dp[K][2];
struct qwq {
	ll x, y, z;	
} from[K][2];
str s;

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(false), cin.tie(nullptr);
	cin >> id >> T;
	fo(_, T) {
		cin >> n >> k >> s;
		s = ' ' + s;
		if(id <= 3) {
			ans = INF;
			ll res = 0, pa = 0;
			rep(i, 1, n) {
				res = res * 2 + (s[i] == '1');
			}
			rep(x, 0, (1 << 15) - 1) {
				bool flag = 0;
				ll cnt = 0;
				fo(i, 15) {
					if(i >= n && ((1 << n) - 1 & (x >> i - n)) == res) flag = 1;
					fo(j, i) {
						ll t = (x >> j - 1) & (1 << i - j + 1) - 1;
						if(i - j + 1 < n) t <<= n - (i - j + 1);
						else t >>= (i - j + 1) - n;
						if(t < res || t == res && i - j + 1 < n) cnt ++;
					}
					if(flag && cnt == k && i < ans) {
						ans = i;
						pa = x & (1 << i) - 1;								
					} 
				}
			}
			if(ans == INF) cout << "Impossible\n";
			else {
				per(i, ans - 1, 0) cout << (pa >> i & 1);
				cout << '\n';
			}
			continue;
		}
		if(id <= 6) {
			rep(i, 0, k) from[i][0] = from[i][1] = {0, 0, 0}, dp[i][0] = dp[i][1] = INF;
			dp[0][0] = 0;
			fo(__, n + sqrtl(k)) {
				per(i, k, 0) {
					fo(j, i) {
						ll b = (2 * j - n + 2) * (n - 1) / 2;
						if(j < n - 1) b = (j + 1) * j / 2;
						if(b > i) break;
						if(dp[i - b][0] + j + 1 < dp[i][0]) {
							dp[i][0] = dp[i - b][0] + j + 1;
							from[i][0] = {i - b, 0, j};
						}
						if(dp[i - b][1] + j + 1 < dp[i][1]) {
							dp[i][1] = dp[i - b][1] + j + 1;
							from[i][1] = {i - b, 1, j};
						}						
						if(j >= n) {
							if(dp[i - b][0] + j + 1 < dp[i][1]) {
								dp[i][1] = dp[i - b][0] + j + 1;
								from[i][1] = {i - b, 0, j};
							}							
						}
					}
				}
			}
			if(dp[k][1] == INF) cout << "Impossible\n";
			else {
				qwq c = {k, 1, 0};
				while(c.x) {
					c = from[c.x][c.y];
					fo(i, c.z) cout << '0';
					if(c.x) cout << '1';
				}
				cout << '\n';
			}
			continue;
		}
	}
	return 0;
}

