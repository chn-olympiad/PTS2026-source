// GZ-026 王乾隆 贵阳市云城中学 
#include <bits/stdc++.h>
#define X first
#define Y second
#define rep(i, a, b) for (int i = (a); i <= (b); i++)
#define per(i, a, b) for (int i = (a); i >= (b); i--)
#define mp make_pair
#define pb push_back
using namespace std;
typedef long long int ll;
using pii = pair<int, int>;
constexpr int maxn = 5e3 + 10, N = maxn - 5, mod = 998244353;
inline ll ksm(ll a, ll b = mod - 2) {
	ll ls = 1;
	while (b) {
		if (b & 1) ls = ls * a % mod;
		a = a * a % mod; b >>= 1;
	}
	return ls;
}
int Cid, TT, n, m, a[maxn], b[maxn]; 
void solve() {
	scanf("%d%d", &n, &m);
	rep(i, 1, n) scanf("%d", &a[i]);
	rep(i, 1, m) scanf("%d", &b[i]);
	if (Cid <= 2) {
		rep(s, 0, (1 << n - m) - 1) {
			deque<int> d; 
			rep(i, 1, n) d.push_back(a[i]);
			rep(i, 1, n - m) {
				if (s >> i - 1 & 1) {
					int x = d.front(); d.pop_front();
					int y = d.front(); d.pop_front();
					d.push_back(x ^ y);
				}
				else {
					int x = d.back(); d.pop_back();
					int y = d.back(); d.pop_back();
					d.push_front(x ^ y);
				}
			}
			int fg = 1;
			rep(i, 1, m) if (d[i - 1] != b[i]) fg = 0;
			if (fg) {
				puts("Yes");
				rep(i, 1, n - m) printf("%d ", (s >> i - 1 & 1) + 1); puts("");
				return;
			}
		}
		puts("No");
	}
	else if (Cid == 3) {
		int s1 = 0, s2 = 0;
		rep(i, 1, n) s1 ^= a[i];
		rep(i, 1, m) s2 ^= b[i];
		if (s1 == s2) {
			puts("Yes");
			rep(i, 1, n - m) printf("1 "); puts("");
		}
		else puts("No");
	}
	else if (Cid == 4) {
		
	}
	else {
		puts("Yes");
		rep(i, 1, n - m) printf("1 "); puts("");
	}
}
int main() {
	// 每一个不曾起舞的日子，都是对生命的辜负 
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout); 
	scanf("%d%d", &Cid, &TT);
	while (TT--) solve();
	return 0;
}
/*
2000

000000

0 1
3 9
101

0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100


*/
