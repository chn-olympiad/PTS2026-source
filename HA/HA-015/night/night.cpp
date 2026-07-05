#include <bits/stdc++.h>
//#define int long long
#define fi first
#define se second
#define pii pair<int, int>
#define il inline
#define rep(i, a, b) for(int i = (a); i <= (b); ++ i)
#define qep(i, a, b) for(int i = (a); i >= (b); -- i)
using namespace std;

const int N = 305;
//const int INF = 1e9;
int n, m, a[N], b[N];

il int rd() {
	int w = 1, x = 0;
	char c = getchar();
	while(c < 48 || c > 57) {
		if(c == 45) w = -1;
		c = getchar();
	}
	while(c >= 48 && c <= 57) {
		x = (x << 1) + (x << 3) + (c ^ 48);
		c = getchar();
	}
	return x * w;
}

int q[N]; bool ansout = 0;
il bool check() {
	deque <int> Q;
	rep(i, 1, n) Q.push_back(a[i]);
	rep(i, 1, n - m) {
		if(q[i] == 1) {
			int a = Q.front(); Q.pop_front();
			int b = Q.front(); Q.pop_front();
			Q.push_back(a ^ b);
		}
		else {
			int a = Q.back(); Q.pop_back();
			int b = Q.back(); Q.pop_back();
			Q.push_front(a ^ b);
		}
	}
	rep(i, 1, m) {
		if(b[i] == Q.front()) Q.pop_front();
		else return 0;
	}
	return 1;
}
void dfs(int step) {
	if(ansout) return;
	if(step > n - m) {
		if(check()) {
			cout << "Yes\n"; ansout = 1;
			rep(i, 1, n - m) cout << q[i] << ' ';
		}
		return;
	}
	q[step] = 1;
	dfs(step + 1);
	if(ansout) return;
	q[step] = 2;
	dfs(step + 1);
	if(ansout) return;
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios :: sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int C, T; cin >> C >> T;
	while(T --) {
		cin >> n >> m;
		int tmp = 0; ansout = 0;
		rep(i, 1, n) {
			cin >> a[i];
			tmp ^= a[i];
		}
		rep(i, 1, m) cin >> b[i];	
		if(m == 1) {
			if(tmp == b[1]) {
				cout << "Yes\n";
				rep(i, 2, n) cout << "1 "; 
			}
			else cout << "No\n";
			cout << '\n'; continue;
		}
		dfs(1);
		if(!ansout) cout << "No\n";
		cout << '\n';
	}
	return 0;
}
