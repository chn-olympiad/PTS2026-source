#include <bits/stdc++.h>
using namespace std;
using uint = unsigned int;
using ll = long long;
using ull = unsigned long long;
#define FOR(i, n, m) for(int i = (n); i <= (m); i ++ )
#define ROF(i, n, m) for(int i = (n); i >= (m); i -- )
#define REP(i, n) for(int i = 0; i < (n); i ++)
using PII = pair<int, int>;
template < typename T >
using VC = vector<T>;
using VI = VC<int>;
template < typename T >
using pq_max = priority_queue<T>;
template < typename T >
using pq_min = priority_queue<T, VC<T>, greater<T>>;
#define pb push_back
#define eb emplace_back
#define FI(v) v.first
#define SE(v) v.second
#define SZ(v) int(v.size())
template < typename A , typename B >
inline bool chmax(A & x, B y) { return x < y ? (x = y, true) : false; }
template < typename A , typename B >
inline bool chmin(A & x, B y) { return x > y ? (x = y, true) : false; }
#define endl '\n'
template < typename T >
void rd_s(T & x) { cin >> x; }
void read() {}
template < typename H , typename ... T>
void read(H & h, T & ... t) { rd_s(h); read(t ...); }
template < typename T >
void pt_s(T x) { cout << x; }
void print() { pt_s(endl); }
template < typename H , typename ... T>
void print(H h, T ... t) { pt_s(h); if(sizeof ... (t)) pt_s(' '); print(t ...); }
#define INT(...) int __VA_ARGS__; read(__VA_ARGS__)
#define UINT(...) uint __VA_ARGS__; read(__VA_ARGS__)
#define LL(...) ll __VA_ARGS__; read(__VA_ARGS__)
#define ULL(...) ull __VA_ARGS__; read(__VA_ARGS__)
#define CHAR(...) char __VA_ARGS__; read(__VA_ARGS__)
#define STR(...) string __VA_ARGS__; read(__VA_ARGS__)
namespace S1 {
	int n, k;
	string s;
	int get(string L, string R) {
		REP(i, SZ(L)) {
			if(L[i] < R[i]) return 0;
			if(L[i] > R[i]) return 1;
		}
		if(SZ(L) < SZ(R)) return 0;
		if(SZ(L) > SZ(R)) return 1;
		return 2;
	}
	void solve() {
		read(n, k, s);
		FOR(len, n, 15) {
			REP(S, 1 << len) {
				string t = " ";
				REP(i, len) t += '0' + (S >> i & 1);
				int res = 0; bool ok = 0;
				FOR(l, 1, len) {
					string T;
					FOR(r, l, len) {
						T += t[r];
						int o = get(T, s);
						if(o == 0) res ++;
						if(o == 2) ok = 1;
					}
				}
				if(ok && res == k) {
					FOR(i, 1, len) cout << t[i]; cout << endl;
					return;
				}
			}
		}
		print("Impossible");
	}
}
namespace S2 {
	const int N1 = 100;
	const int N2 = 1000;
	int n, k, dp[N1 + 1][N2 + 1];
	int pre[N1 + 1][N2 + 1];
	string s;
	int get(int len) {
		if(len < n) return len * (len + 1) / 2;
		return n * (n - 1) / 2 + (len - n + 1) * (n - 1);
	}
	void solve() {
		read(n, k, s);
		if(n == 1) { print("Impossible"); return; }
		int ress = n * (n + 1) / 2 - 1;
		if(k < ress) { print("Impossible"); return; }
		FOR(i, n, k) if(get(i) == k) {
			REP(_, i) cout << 0;
			cout << endl;
			return;
		}
		memset(dp, 0, sizeof dp);
		memset(pre, 0, sizeof pre);
		FOR(i, 1, N1) {
			int k = get(i);
			if(k <= N2) {
				dp[i][k] = 1;
				pre[i][k] = i;
			}
		}
		FOR(i, 1, N1) FOR(L, 1, N2) if(dp[i][L]) FOR(j, 1, N1) if(i + j + 1 <= N1) {
			int R = get(j);
			if(L + R <= N2) {
				dp[i + j + 1][L + R] = 1;
				pre[i + j + 1][L + R] = j;
			}
		}
		int len = 0, res = 0, big = 0, alen = 1e9;
		FOR(i, 1, N1) FOR(L, 1, N2) if(dp[i][L]) {
			FOR(j, 1, k) {
				int sum = L + get(j);
				if(sum > k) break;
				if(sum == k && j >= n && j + i + 1 < alen) {
					alen = i + j + 1;
					len = i, res = L, big = j;
					break;
				}
			}
		}
		string ans;
		REP(_, big) ans += '0';
		while(len > 0) {
			ans += '1';
			int u = pre[len][res];
			REP(_, u) ans += '0';
			len -= u + 1;
			res -= get(u);
		}
		print(ans);
	}
}
namespace S3 {
	void solve() {
		print("Impossible");
	}
}
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios :: sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	INT(I, T);
	if(I == 1 || I == 2 || I == 3) {
		while(T --) S1 :: solve();
	}
	else if(I == 4 || I == 5 || I == 6) {
		while(T --) S2 :: solve();
	}
	else {
		while(T --) S3 :: solve();
	}
	return 0;
}