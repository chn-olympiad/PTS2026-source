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
int Cid, TT, n, k; char S[maxn], T[maxn], d[maxn];
void solve() {
	memset(d, 0, sizeof(d));
	memset(T, 0, sizeof(T));
	scanf("%d%d%s", &n, &k, S + 1);
	if (Cid <= 3) {
		rep(w, n, 15) {
			rep(s, 0, (1 << w) - 1) {
				rep(i, 1, w) T[i] = (s >> i - 1 & 1) ? '1' : '0';
				int fg = 0;
				rep(i, 1, w) {
					int p = 0, q = i - 1;
					while (p < n && q < w && S[p + 1] == T[q + 1]) ++p, ++q;
					if (p == n) fg = 1;
				}
				// cout << "now:" << T + 1 << " " << fg << "\n";
				if (!fg) continue;
				// cout << "wtf:fg" << "\n";
				int ct = 0;
				rep(i, 1, w) {
					rep(j, 0, w + 1) d[j] = '\0';
					int p = 0; 
					rep(j, i, w) {
						d[++p] = T[j];
						if (strcmp(d + 1, S + 1) < 0) ++ct; //, cout << i << " " << j << "\n";	
					}
				}
				// if (T[1] == '1' && T[2] == '0') cout << "QWQ : " << ct << "\n", exit(0);
				if (ct == k) {
					// cout << "wtf:" << " " << ct << "\n";
					printf("%s\n", T + 1);
					return;
				}
			}
		}
		puts("Impossible");
	}
	else if (Cid >= 4 && Cid <= 6) {
		if (n == 1) { puts("Impossible"); return; } 
		// s[i] 均为 0
		// t 中所有长度小于 s[i] 的人均有贡献，于是我们先填足够多的 0
		// 每次末尾加入 0，也就是有 min(s[i] - 1, ) 个人加入贡献 
		int W = n * (n + 1) / 2 - 1; // 00
		if (W > k) { puts("Impossible"); return; }
		int lst = 0; 
		rep(i, 1, n) T[i] = S[i];
		for (int p = n + 1; ; p++) {
			 // lst 上一个 1 在 lst 位置
			 // 贡献是 min(p - lst, n - 1)
			int D = min(p - lst, n - 1);
			if (W + D <= k) W += D, T[p] = '0';
			else T[p] = '1', lst = p;
			if (W == k) {
				printf("%s\n", T + 1);
				/*
				int w = strlen(T + 1), ct = 0;
				rep(i, 1, w) rep(j, i, w) {
					if (j - i + 1 >= n || T[j] == '1') break;
					if (j - i + 1 < n) ++ct;
				}
				*/ 
				// cout << "len:" << strlen(T + 1) << " " << ct << " " << k << "\n"; 
				return;
			}
		}
	} 
	else if (Cid >= 7 && Cid <= 9) {
		// p * (p + 1) / 2 排除掉 >=n 的连续 1111111 数量
		// 我们直接枚举长度
		// 我干脆这样子做，前面 
	}
	// else if (Cid )
}
int main() {
	// 每一个不曾起舞的日子，都是对生命的辜负 
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout); 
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
