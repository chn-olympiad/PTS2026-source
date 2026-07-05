#include <bits/stdc++.h>
#include "perm.h"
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
void init(int I, int T) {}
VI perm(int n) {
	VI ans(n, - 1);
	int L = 0, R = n - 1, pos = 0;
	while(L <= R) {
		int mid = L + R >> 1;
		if(query(0, mid)) pos = mid, R = mid - 1;
		else L = mid + 1;
	}
	int l = pos, r = pos;
	ans[l] = 0;
	int u = 1;
	while(u < n) {
		if(query(0, r) > u) {
			ROF(i, l, 0) {
				int x = query(i, r);
				if(x <= u) continue;
				ans[i] = u ++; l = i;
				FOR(i, l, r) if(u < x && ans[i] == - 1)
					ans[i] = u ++;
				break;
			}
		}
		else {
			FOR(i, r, n - 1) {
				int x = query(l, i);
				if(x <= u) continue;
				ans[i] = u ++; r = i;
				FOR(i, l, r) if(u < x && ans[i] == - 1)
					ans[i] = u ++;
				break;
			}
		}
	}
	return ans;
}