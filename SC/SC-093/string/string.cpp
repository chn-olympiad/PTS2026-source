#include <bits/stdc++.h>
#define int long long
#define inf 1e18
#define mod 1000000007
using namespace std;
const int maxn = 1e5 + 100;
inline int read() {
	int x = 0 , f = 1;
	char ch = getchar();
	while(ch > '9' || ch < '0') {
		if(ch == '-') f = -1;
		ch = getchar();
	}
	while(ch >= '0' && ch <= '9') {
		x = x * 10 + ch - 48;
		ch = getchar();
	}
	return x * f;
}
inline void write(int x) {
	if(x < 0) putchar('-') , x = -x;
	if(x >= 10) write(x / 10);
	putchar(x % 10 + '0');
}
inline void writeh(int x) {
	write(x);
	putchar('\n');
}
inline void writek(int x) {
	write(x);
	putchar(' ');
}
int c , t , n , k;
string s;
inline int dfs(string x , int len) {
	int ans = 0;
	for(int i = 0; i < len; ++i) {
		string now;
		now += x[i];
		if(now < s) ans++;
		for(int j = i + 1; j < len; ++j) {
			now += x[j];
			if(now < s) ans++;
		}
	}
	return ans;
}
inline int judge(int l , int r) {
	int now = n + l + r;
	now = now * (now + 1) / 2;
	now -= 1 + r;
	return now;
}
signed main() {
	freopen("string.in" , "r" , stdin);
	freopen("string.out" , "w" , stdout);
	cin.tie(0);
	cout.tie(0);
	cin >> c >> t;
	if(c >= 4 && c <= 6) {
		while(t--) {
			cin >> n >> k;
			cin >> s;
			s = '*' + s;
			int limit = n * (n + 1) / 2 - 1;
			if(k == limit) for(int i = 1; i <= n; ++i) cout << 0;
			else cout << "Impossible";
			cout << '\n';
		}
	}else if(c >= 7 && c <= 9) {
		while(t--) {
			cin >> n >> k;
			cin >> s;
			s = '*' + s;
			int limit = n * (n + 1) / 2 - 1;
			if(k < limit) {
				cout << "Impossible" << '\n';
				continue;
			}else if(k == limit) {
				for(int i = 1; i <= n; ++i) cout << s[i];
				cout << '\n';
				continue;
			}
			int ans = inf , ansl = 0 , ansr = 0;
			for(int l = 1; judge(l , 0) <= k; ++l) {
				int ll = 0 , rr = k , res = 0;
				while(ll <= rr) {
					int mid = (ll + rr) >> 1;
					if(judge(l , mid) <= k) ll = mid + 1 , res = mid;
					else rr = mid - 1;
				}
				if(judge(l , res) == k && l + res <= ans) ans = l + res , ansl = l , ansr = res;
			}
			if(ans == inf) cout << "Impossible" << '\n';
			else {
				for(int i = 1; i <= ansl; ++i) cout << 0;
				for(int i = 1; i <= n; ++i) cout << 1;
				for(int i = 1; i <= ansr; ++i) cout << 0;
				cout << '\n';
			}
		}
	}else {
		while(t--) {
			cin >> n >> k;
			cin >> s;
			bool tmp = 0;
			for(int len = n; len <= 15; ++len) {
				for(int i = 0; i < (1 << len); ++i) {
					string x;
					for(int j = len - 1; j >= 0; --j) x += ((i >> j) & 1) + '0';
					bool ttt = 0;
					for(int l = 0; l < len; ++l) {
						if(s[0] == x[l]) {
							bool march7 = 1;
							for(int j = 1; j < n; ++j) {
								if(s[j] != x[l + j]) {
									march7 = 0;
									break;
								}
							}
							ttt = march7;
							if(march7) break;
						}
					}
					if(!ttt) continue;
					if(dfs(x , len) == k) {
						cout << x;
						cout << '\n';
						tmp = 1;
						break;
					}
				}
				if(tmp) break;
			}
			if(!tmp) cout << "Impossible" << '\n';
		}
	}
	return 0;
}