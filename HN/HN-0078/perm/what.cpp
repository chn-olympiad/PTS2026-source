#include <bits/stdc++.h>
using namespace std; 
#define fer(i, a, b, args...) for(int i = (a), ##args; i <= (b); i++)
#define fel(i, a, b, args...) for(int i = (a), ##args; i >= (b); i--)
#define fcr(i, a, b, args...) for(int i = (a), ##args; i < (b); i++)
#define fcl(i, a, b, args...) for(int i = int(a) - 1, ##args; i >= (b); i--)
template <typename T> void chmax(T &x, T y) { if(y > x) x = y; }
template <typename T> void chmin(T &x, T y) { if(y < x) x = y; }
using LL = long long; 
constexpr int N = 2e5 + 10; 
#define fi first
#define se second
#define epbk push_back
signed main() {
	// freopen(".in", "r", stdin); 
	freopen("perm.out", "w", stdout); 
	ios::sync_with_stdio(0); 
	cin.tie(0); cout.tie(0); 
	cout << 0 << " " << 1 << endl; 
	int n = 300; 
	cout << n << endl; 
	deque <int> a; 
	fcr(i, 0, n) {
		if(i & 1) 
			a.push_back(i); 
		else 
			a.push_front(i); 
	}
	fcr(i, 0, n) cout << a[i] << " \n"[i + 1 == n]; 
	return 0; 
}