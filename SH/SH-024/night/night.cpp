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
#define SZ(v) int(size(v))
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
	const int N = 1000;
	int n, m, a[N], b[N];
	int A[N << 1], ok; VI ans;
	void dfs(int l, int r, int len, int S) {
		if(ok) return;
		if(len == m) {
			bool fl = 1;
			FOR(i, l, r) fl &= A[i] == b[i - l + 1];
			if(! fl) return;
			ok = 1;
			ans.clear();
			REP(i, n - m) ans.pb((S >> i & 1) + 1);
			reverse(begin(ans), end(ans));
			return;
		}
		int l1 = A[l], l2 = A[l + 1];
		A[r + 1] = l1 ^ l2;
		dfs(l + 2, r + 1, len - 1, S << 1);
		A[l] = l1; A[l + 1] = l2;
		int r1 = A[r], r2 = A[r - 1];
		A[l - 1] = r1 ^ r2;
		dfs(l - 1, r - 2, len - 1, S << 1 | 1);
		A[r] = r1, A[r - 1] = r2;
	}
	void solve() {
		read(n, m);
		FOR(i, 1, n) read(a[i]);
		FOR(i, 1, m) read(b[i]);
		FOR(i, 1, n) A[N + i] = a[i];
		ok = 0;
		dfs(N + 1, N + n, n, 0);
		if(ok) {
			print("Yes");
			for(int x : ans) cout << x << ' ';
			cout << endl;
		}
		else {
			print("No");
		}
	}
}
namespace S2 {
	const int N = 255;
	int n, m, a[N], b[N];
	void solve() {
		read(n, m);
		FOR(i, 1, n) read(a[i]);
		FOR(i, 1, m) read(b[1]);
		int res = 0;
		FOR(i, 1, n) res ^= a[i];
		if(b[1] != res) {
			print("No");
		}
		else {
			print("Yes");
			REP(_, n - 1) cout << 1 << ' ';
			cout << endl;
		}
	}
}
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios :: sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	INT(I, T);
	if(I == 1 || I == 2) {
		while(T --) S1 :: solve();
	}
	if(I == 3) {
		while(T --) S2 :: solve();
	}
	return 0;
}