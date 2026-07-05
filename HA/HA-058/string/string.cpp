#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
using namespace std;
#define ll long long
#define MAXN 5005

ll c, T, n, k, ls, p[MAXN], minn;
vector<ll> v, g;
string s, t;
bool fA;

void dfs(ll x, ll lt) {
	if(fA) return;
	if(x >= lt) {
		bool inc = 0;
		for(int i = 0; i + ls <= lt; i ++)
			if(s == t.substr(i, ls)) { inc = 1; break; }
		if(!inc) return;
		ll res = 0;
		for(int len = 1; len <= lt; len ++) for(int l = 0; l + len <= lt; l ++) {
			if(t.substr(l, len) < s) res ++;
			if(res > k) break;
		}
		if(res == k) fA = 1;
		return;
	}
	t[x] = '0', dfs(x + 1, lt);
	if(fA) return;
	t[x] = '1', dfs(x + 1, lt);
	return;
}

void solveA() {
	fA = 0, t = "000000000000000";
	for(int i = ls; i <= 15; i ++) {
		dfs(0, i);
		if(fA) { t = t.substr(0, i); break; }
	}
	if(fA) cout << t << "\n";
	else cout << "Impossible\n";
	return;
}

ll f(ll x) {
	if(x > n) return (x + x - n + 2) * (n - 1) / 2;
	return (x + 1) * x / 2;
}

void dfs1(ll x, ll k, ll kp) {
	if(kp >= minn || (g.size() && v.size() > g.size())) return;
	if(!k) {
		if(kp >= minn) return;
		g = v, minn = kp;
		return;
	}
	ll l = 1, r = x, res = 0;
	while(l <= r) {
		ll mid = (l + r) >> 1;
		if(p[mid] <= k) l = mid + 1, res = mid;
		else r = mid - 1;
	}
	for(int i = res; i >= 1; i --) {
		v.push_back(i);
		dfs1(i, k - p[i], kp + i + (kp != 0));
		v.pop_back();
	}
	return;
}

void solveB() {
	if(n == 1) { cout << "Impossible\n"; return; }
	if((n + 2) * (n - 1) / 2 > k) { cout << "Impossible\n"; return; }
	for(int i = 1; i <= 5000; i ++) p[i] = f(i);
	minn = 0x3f3f3f3f, dfs1(5000, k, 0); 
	for(int i = 0; i < g.size(); i ++) {
		if(i) cout << "1";
		for(int j = 1; j <= g[i]; j ++) cout << "0";
	}
	cout << "\n";
	return;
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);

	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> c >> T;
	while(T --) {
		cin >> n >> k; cin >> s; ls = s.size();
		if(c <= 3) { solveA(); continue; }
		if(c == 4 || c == 5 || c == 6) { solveB(); continue; }
		cout << "Impossible\n";
	}
	return 0;
}

/*
09:59 打一下 T2 的暴力和部分分
10:13 拿到了 1~3 目前得分 8+15+0=23pts 
11:05 拿到了 4~6 目前得分 8+30+0=38pts 
*/
