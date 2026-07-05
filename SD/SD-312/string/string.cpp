#include <bits/stdc++.h>

typedef long long ll;
const ll MAXN = 2e5 + 5;

ll read() {
	ll x = 0, f = 1; char c = getchar();
	while(c < '0' || c > '9') {if(c == '-') f = -1; c = getchar();}
	while(c >= '0' && c <= '9') {x = (x << 1) + (x << 3) + c - '0'; c = getchar();}
	return x * f;
}

ll c, T;
ll n, k;
std::string s, t, ans;
int len;
bool f;

void dfs(ll now) {
//	std::cout << t.size() << ' ' << now << '\n';
	if(f == true)
		return ;
	if(now >= len) {
		ll sum = 0;
		bool yes = 0;
		for (int i = 0; i < len - s.size() + 1; i++) {
			std::string p = t.substr(i, s.size());
//			std::cout << p << '\n';
			if(p == s)
				yes = 1;
		} 
		for (int i = 0; i < len; i++) {
			for (int j = 1; j + i - 1 < len; j++) {
				std::string p = t.substr(i, j);
				if(p < s)
					++sum;
			}
		}
		if(sum == k && yes) {
			f = true;
			ans = t;
			return ;
		}
		return ;
	}
	std::string tt = t;
	t += "1";
	dfs(now + 1);
	t = tt;
	t += "0";
	dfs(now + 1);
	t = tt;
}

void solve() {
	t = "";
	f = false;
	std::cin >> n >> k >> s;
	for (len = s.size(); len <= 15; len++) {
		dfs(0);
		if(f) {
			std::cout << ans;
			std::cout << '\n';
			return ;
		}
	}
	std::cout << "Impossible\n";
	return ;
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	c = read(), T = read();
	while(T--)
		solve();
	return 0;
}

