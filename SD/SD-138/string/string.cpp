#include <iostream>
#include <cstdio>
#include <cstring>
#include <vector>
#include <cmath>
#include <algorithm>
#include <set>
#define ll long long
using namespace std;
const int MAXN = 1e6 + 5;
const int INF = 1e9 + 5;
const double MOD = 998244353;

int S[MAXN];
int n, k;
bool flag;
int t[MAXN], Ans[MAXN];
string s = "";
int Min = 0;
int Val[MAXN];

void Init() {
	for(int i = 1; i <= 100; i ++) Val[i] = i * (i + 1) / 2;
	return ;
}

void Solve_2() {
	cin >> n >> k;
	for(int i = 1; i <= n; i ++) {
		char x; cin >> x; S[i] = x - '0';
	}
	int sum = n * (n + 1) / 2 - 1;
	if(sum > k) return cout << "Impossible" << "\n", void();
	k -= sum;
	int low = INF, ans = 0, cnt = k / (n - 1);
	for(int use = cnt; use >= 0; use --) {
		int now = n + use;
		int least = k - (use * (n - 1));
		for(int i = n; i; i --) {
			if(least >= Val[i]) {
				now = now + (least / Val[i]) * (i + 1);
				least %= Val[i];
			}
		}
		if(now < low) low = now, ans = use;
	}
	k -= (ans * (n - 1));
	string ret = "";
	for(int i = 1; i <= n + ans; i ++) ret += '0';
	for(int i = n; i; i --) {
		if(k >= Val[i]) {
			ret += '1';
			for(int j = 1; j <= i; j ++) ret += '0';
			k -= Val[i];
			i ++;
		}
	}
	cout << ret << "\n";
	return ;
}

void Dfs(int pos, int m) {
	if(flag) return ;
	if(pos > m) {
		int sum = 0; bool appear = false;
		for(int l = 1; l + n - 1 <= m; l ++) {
			int r = l + n - 1; bool bj = true;
			for(int i = l; i <= r; i ++) {
				if(t[i] != S[i - l + 1]) bj = false;
			}
			if(bj) appear = true;
		}
		if(!appear) return ;
		for(int len = 1; len <= m; len ++) {
			for(int l = 1; l + len - 1 <= m; l ++) {
				int r = l + len - 1;
				string now = "";
				for(int i = l; i <= r; i ++) now += (t[i] ? '1' : '0');
				sum += (now < s);
			}
		}
		Min = min(Min, sum);
		if(sum == k) {
			for(int i = 1; i <= m; i ++) Ans[i] = t[i];
			flag = true;
		}
		return ;
	}
	for(int i = 0; i <= 1; i ++) t[pos] = i, Dfs(pos + 1, m);
	return ;
}

void Solve_1() {
	cin >> n >> k;
	s = "";
	for(int i = 1; i <= n; i ++) {
		char x; cin >> x; s += x;
		S[i] = x - '0';
	}
	if(n == 1 && S[1] == 0 && k == 1) return cout << "Impossible" << "\n", void();
	for(int len = n; len <= 15; len ++) {
		if(len * (len + 1) / 2 < k) continue ;
		flag = false; Min = INF;
		Dfs(1, len);
		if(flag) {
			for(int i = 1; i <= len; i ++) cout << Ans[i];
			return cout << "\n", void();
		}
		if(Min > k) return cout << "Impossible" << "\n", void(); 
	}
	cout << "Impossible" << "\n";
	return ;
}

void Solve_3() {
	cin >> n >> k;
	for(int i = 1; i <= n; i ++) {
		char x; cin >> x;
		S[i] = x - '0';
	}
	int sumzero = 0, sum = 0;
	for(int i = 1; i <= n; i ++) if(S[i] == 0) sumzero++;
	for(int i = 1; i <= sumzero; i ++) sum += (n - sumzero + i);
	if(sum > k) return cout << "Impossible" << "\n", void();
	k -= sum; int len = 0;
	for(int p = 0; p <= 100000; p ++) {
		int now = 2 * p * n + p * (p + 1);
		if(now > 2 * k) {
			len = p - 1; break ;
		}
	}
	int l = INF, r = 0, nn = n;
	for(int add = 0; add <= 2000; add ++) {
		n = nn; n += add;
		for(int p = 0; p <= len; p ++) {
			int now = p * (2 * n + p + 1);
			if(now == 2 * k) {
				if(p + add < l + r) l = p, r = add;
				break ;
			}
			if(now > 2 * k) break ;
		}
	}
	n = nn;
	if(l == INF) return cout << "Impossible" << "\n", void();
	else {
		for(int i = 1; i <= l; i ++) cout << '0';
		for(int i = 1; i <= n; i ++) cout << S[i];
		for(int i = 1; i <= r; i ++) cout << '1';
		cout << "\n";
	}
	return ;
}

int main() {
	
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	Init();
	int id, T;
	cin >> id >> T;
	while(T --) {
		if(id <= 3) Solve_1();
		else if(id <= 6) Solve_2();
		else if(10 <= id) Solve_3();
	}
	
	return 0;
	
}

