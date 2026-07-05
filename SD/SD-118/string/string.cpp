#include <bits/stdc++.h>

using namespace std;

typedef long long LL;

const int N = 3010;

int n, k, C, T;
int p[N], f[N];
string s;
queue<pair<int, int> > q;

bool check(int m, int t) {
	int l = 0, r = s.size() - 1;
	for(; r < m; ++ l, ++ r) {
		bool flag = 1;
		for(int i = 0; i < s.size(); ++ i)
			if(((t >> (l + i)) & 1) != (s[i] - 48)) {
				flag = 0;
				break;
			}
		if(flag) return 1;
	}
	return 0;
}

int get(int m, int t) {
	int cnt = 0;
	for(int i = 0; i < m; ++ i) {
		string r = "";
		for(int j = i; j < m; ++ j) {
			int y = ((t >> j) & 1);
			if(y) r += "1";
			else r += "0";
			cnt += (r < s);
			if(cnt > k) return -1;
		}
	}
	return cnt;
}

void init(int m) {
	for(int i = 1; i <= k; ++ i)
		f[i] = p[i] = 0x3f3f3f3f;
	for(int i = 1; i < m; ++ i) {
		p[i] = i * (i + 1) / 2;
		f[p[i]] = i + 1;
		q.push({p[i], i + 1});
	}
	while(!q.empty()) {
		int u = q.front().first;
		int w = q.front().second;
		q.pop();
		if(w > f[u]) continue;
		for(int i = m - 1; i >= 1; -- i) {
			if(u + p[i] > 3000) continue;
			if(w + i + 1 < f[u + p[i]]) {
				f[u + p[i]] = w + i + 1;
				q.push({u + p[i], w + i + 1});
			} 
		}
	}
}

void solve() {
	cin >> n >> k >> s;
	if(C <= 3) {
		for(int i = n; i <= 15; ++ i) {
			for(int t = 0; t < (1 << i); ++ t) {
				if(!check(i, t)) continue;
				int y = get(i, t);
				if(y == k) {
					for(int j = 0; j < i; ++ j)
						cout << ((t >> j) & 1);
					cout << '\n';
					return ;
				}
			}
		}
		cout << "Impossible\n";
		return ;
	}
	if(C <= 6) {
		init(n - 1);
		int t = n * (n + 1) / 2 - 1;
		k -= t;
		if(k < 0) {
			cout << "Impossible\n";
			return ;
		}
		int len = 1e9, mn = 1e9;
		for(int i = 0; i * (n - 1) <= k; ++ i)
			if(f[k - i * (n - 1)] != 0x3f3f3f3f) {
				if(f[k - i * (n - 1)] + i < len) {
					len = f[k - i * (n - 1)] + i;
					mn = i;
				}
			}
		if(len == 1e9) {
			cout << "Impossible\n";
			return ;
		}
		cout << s;
		k -= mn * (n - 1);
		while(mn --) cout << '0';
		for(int i = n - 1; i >= 1; -- i)
			if(k >= p[i]) {
				k -= p[i];
				cout << '1';
				for(int j = 1; j <= i; ++ j) cout << '0';
			}
		cout << '\n';
		return ;
	}
	if(C <= 9) {
		int ai = 1e9, aj = 1e9;
		for(int i = 0; i <= k; ++ i)
			for(int j = 0; j <= k; ++ j) {
				int now = (n + i + j) * (n + i + j + 1) / 2 - j - 1;
				if(now == k) {
					if(i + j < ai + aj) {
						ai = i; aj = j;
					}
				}
				if(now > k) break;
			}
		if(ai == 1e9) cout << "Impossible\n";
		else {
			while(ai --) cout << '0';
			cout << s;
			while(aj --) cout << '0';
			cout << '\n';
		}
		return ;
	}
	if(C <= 12) {
		int cnt = 0;
		while(s[cnt] == 0) ++ cnt;
		int ai = 1e9, aj = 1e9;
		for(int i = 0; i <= k; ++ i)
			for(int j = 0; j <= k; ++ j) {
				int b = n - cnt + j - 1;
				int now = b * (i + cnt) + (i + cnt) * (i + cnt + 1) / 2 + j * (j + 1) / 2;
				if(now == k) {
					if(i + j < ai + aj) {
						ai = i; aj = j;
					}
				}
				if(now > k) break;
			}
		if(ai == 1e9) cout << "Impossible\n";
		else {
			while(ai --) cout << '0';
			cout << s;
			while(aj --) cout << '0';
			cout << '\n';
		}
		return ;
	}
	cout << "Impossible\n";
}
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> C >> T;
	while(T --) solve();
	return 0;
}

/*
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
