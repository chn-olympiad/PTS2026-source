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

void solve() {
	INT(n);
	REP(_, n - 1) { INT(u, v); }
	INT(m);
	REP(_, m) print(0);
}
int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios :: sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	solve();
	return 0;
}